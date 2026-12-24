/********************************************************************************
 * Copyright (c) 2026 Contributors to the Eclipse Foundation
 *
 * See the NOTICE file(s) distributed with this work for additional
 * information regarding copyright ownership.
 *
 * This program and the accompanying materials are made available under the
 * terms of the Apache License 2.0 which is available at
 * http://www.apache.org/licenses/LICENSE-2.0
 *
 * SPDX-License-Identifier: Apache-2.0
 ********************************************************************************/

#include <cmath>
#include <cstdlib>
#include <iostream>
#include <memory>
#include <mutex>
#include <string>

#define CHECK(expr) \
    do { \
        if (!(expr)) { \
            std::cerr << "CHECK failed at " << __FILE__ << ":" << __LINE__ << ": " << #expr << "\n"; \
            std::exit(1); \
        } \
    } while (0)

#include <grpcpp/grpcpp.h>

#include "kuksa/val/v2/types.pb.h"
#include "kuksa/val/v2/val.grpc.pb.h"
#include "kuksa/val/v2/val.pb.h"
#include "kuksa_val_v2_c.h"

extern "C" int run_c_grpc_tests(const char *target);

namespace {

namespace v2 = ::kuksa::val::v2;

bool check_auth(const grpc::ServerContext *ctx) {
    const auto &md = ctx->client_metadata();
    const auto it = md.find("authorization");
    return it != md.end() && it->second == "Bearer test-token";
}

class MockValService final : public v2::VAL::Service {
public:
    grpc::Status GetServerInfo(
        grpc::ServerContext *ctx,
        const v2::GetServerInfoRequest *,
        v2::GetServerInfoResponse *resp) override {
        if (!check_auth(ctx)) {
            return grpc::Status(grpc::StatusCode::UNAUTHENTICATED, "missing token");
        }
        resp->set_name("mock-kuksa");
        resp->set_version("2.0.0");
        resp->set_commit_hash("abc123");
        return grpc::Status::OK;
    }

    grpc::Status PublishValue(
        grpc::ServerContext *ctx,
        const v2::PublishValueRequest *req,
        v2::PublishValueResponse *) override {
        if (!check_auth(ctx)) {
            return grpc::Status(grpc::StatusCode::UNAUTHENTICATED, "missing token");
        }
        std::lock_guard<std::mutex> lock(mu_);
        latest_ = req->data_point();
        return grpc::Status::OK;
    }

    grpc::Status GetValue(
        grpc::ServerContext *ctx,
        const v2::GetValueRequest *req,
        v2::GetValueResponse *resp) override {
        if (!check_auth(ctx)) {
            return grpc::Status(grpc::StatusCode::UNAUTHENTICATED, "missing token");
        }
        if (req->signal_id().path() != "Vehicle.Speed") {
            return grpc::Status(grpc::StatusCode::NOT_FOUND, "signal not found");
        }
        std::lock_guard<std::mutex> lock(mu_);
        *resp->mutable_data_point() = latest_;
        return grpc::Status::OK;
    }

    grpc::Status GetValues(
        grpc::ServerContext *ctx,
        const v2::GetValuesRequest *req,
        v2::GetValuesResponse *resp) override {
        if (!check_auth(ctx)) {
            return grpc::Status(grpc::StatusCode::UNAUTHENTICATED, "missing token");
        }
        std::lock_guard<std::mutex> lock(mu_);
        for (int i = 0; i < req->signal_ids_size(); ++i) {
            *resp->add_data_points() = latest_;
        }
        return grpc::Status::OK;
    }

    grpc::Status Actuate(
        grpc::ServerContext *ctx,
        const v2::ActuateRequest *,
        v2::ActuateResponse *) override {
        return check_auth(ctx) ? grpc::Status::OK
                               : grpc::Status(grpc::StatusCode::UNAUTHENTICATED, "missing token");
    }

    grpc::Status BatchActuate(
        grpc::ServerContext *ctx,
        const v2::BatchActuateRequest *,
        v2::BatchActuateResponse *) override {
        return check_auth(ctx) ? grpc::Status::OK
                               : grpc::Status(grpc::StatusCode::UNAUTHENTICATED, "missing token");
    }

    grpc::Status ListMetadata(
        grpc::ServerContext *ctx,
        const v2::ListMetadataRequest *,
        v2::ListMetadataResponse *resp) override {
        if (!check_auth(ctx)) {
            return grpc::Status(grpc::StatusCode::UNAUTHENTICATED, "missing token");
        }
        auto *m = resp->add_metadata();
        m->set_path("Vehicle.Speed");
        m->set_id(7);
        m->set_data_type(v2::DATA_TYPE_FLOAT);
        m->set_entry_type(v2::ENTRY_TYPE_SENSOR);
        return grpc::Status::OK;
    }

    grpc::Status Subscribe(
        grpc::ServerContext *ctx,
        const v2::SubscribeRequest *req,
        grpc::ServerWriter<v2::SubscribeResponse> *writer) override {
        if (!check_auth(ctx)) {
            return grpc::Status(grpc::StatusCode::UNAUTHENTICATED, "missing token");
        }
        v2::SubscribeResponse msg;
        {
            std::lock_guard<std::mutex> lock(mu_);
            for (const auto &path : req->signal_paths()) {
                (*msg.mutable_entries())[path] = latest_;
            }
        }
        writer->Write(msg);
        return grpc::Status::OK;
    }

    grpc::Status SubscribeById(
        grpc::ServerContext *ctx,
        const v2::SubscribeByIdRequest *req,
        grpc::ServerWriter<v2::SubscribeByIdResponse> *writer) override {
        if (!check_auth(ctx)) {
            return grpc::Status(grpc::StatusCode::UNAUTHENTICATED, "missing token");
        }
        v2::SubscribeByIdResponse msg;
        {
            std::lock_guard<std::mutex> lock(mu_);
            for (int32_t id : req->signal_ids()) {
                (*msg.mutable_entries())[id] = latest_;
            }
        }
        writer->Write(msg);
        return grpc::Status::OK;
    }

    grpc::Status ActuateStream(
        grpc::ServerContext *ctx,
        grpc::ServerReader<v2::ActuateRequest> *reader,
        v2::ActuateResponse *) override {
        if (!check_auth(ctx)) {
            return grpc::Status(grpc::StatusCode::UNAUTHENTICATED, "missing token");
        }
        v2::ActuateRequest req;
        int count = 0;
        while (reader->Read(&req)) {
            ++count;
        }
        return count > 0 ? grpc::Status::OK
                         : grpc::Status(grpc::StatusCode::INVALID_ARGUMENT, "empty stream");
    }

    grpc::Status OpenProviderStream(
        grpc::ServerContext *ctx,
        grpc::ServerReaderWriter<v2::OpenProviderStreamResponse, v2::OpenProviderStreamRequest> *stream) override {
        if (!check_auth(ctx)) {
            return grpc::Status(grpc::StatusCode::UNAUTHENTICATED, "missing token");
        }
        v2::OpenProviderStreamRequest req;
        while (stream->Read(&req)) {
            if (req.action_case() == v2::OpenProviderStreamRequest::kProvideActuationRequest) {
                v2::OpenProviderStreamResponse resp;
                resp.mutable_provide_actuation_response();
                stream->Write(resp);
            }
        }
        return grpc::Status::OK;
    }

private:
    std::mutex mu_;
    v2::Datapoint latest_;
};

void test_wire_interop() {
    v2::Datapoint cpp_dp;
    cpp_dp.mutable_timestamp()->set_seconds(1700000000);
    cpp_dp.mutable_timestamp()->set_nanos(42);
    cpp_dp.mutable_value()->set_float_(101.25f);

    std::string wire;
    CHECK(cpp_dp.SerializeToString(&wire));

    kuksa_v2_datapoint_t *c_dp = kuksa_v2_datapoint_create();
    CHECK(kuksa_v2_datapoint_deserialize(c_dp, reinterpret_cast<const uint8_t *>(wire.data()), wire.size()));
    CHECK(kuksa_v2_datapoint_get_timestamp(c_dp).seconds == 1700000000);
    CHECK(kuksa_v2_datapoint_get_timestamp(c_dp).nanos == 42);
    CHECK(std::fabs(kuksa_v2_value_get_float(kuksa_v2_datapoint_get_value(c_dp)) - 101.25f) < 1e-6f);

    kuksa_v2_buffer_t c_buf = {nullptr, 0};
    CHECK(kuksa_v2_datapoint_serialize(c_dp, &c_buf));

    v2::Datapoint cpp_dp2;
    CHECK(cpp_dp2.ParseFromArray(c_buf.data, static_cast<int>(c_buf.size)));
    CHECK(cpp_dp2.timestamp().seconds() == 1700000000);
    CHECK(std::fabs(cpp_dp2.value().float_() - 101.25f) < 1e-6f);

    kuksa_v2_buffer_free(&c_buf);
    kuksa_v2_datapoint_destroy(c_dp);
    std::cout << "test_wire_interop: C/C++ protobuf wire compatibility passed\n";
}

}  // namespace

int main() {
    test_wire_interop();

    MockValService service;
    int selected_port = 0;
    grpc::ServerBuilder builder;
    builder.AddListeningPort("127.0.0.1:0", grpc::InsecureServerCredentials(), &selected_port);
    builder.RegisterService(&service);
    std::unique_ptr<grpc::Server> server(builder.BuildAndStart());
    CHECK(server != nullptr && selected_port > 0);

    const std::string target = "127.0.0.1:" + std::to_string(selected_port);
    const int rc = run_c_grpc_tests(target.c_str());

    server->Shutdown();
    return rc;
}
