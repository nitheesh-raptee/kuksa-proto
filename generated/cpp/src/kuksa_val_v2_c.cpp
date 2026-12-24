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

#include "kuksa_val_v2_c.h"

#include <chrono>
#include <cstdlib>
#include <cstring>
#include <exception>
#include <limits>
#include <memory>
#include <string>

#include <grpcpp/grpcpp.h>

#include "kuksa/val/v2/types.pb.h"
#include "kuksa/val/v2/val.grpc.pb.h"
#include "kuksa/val/v2/val.pb.h"

namespace {

namespace v2 = ::kuksa::val::v2;

/* Verify enum parity with generated protobuf and gRPC headers. */
static_assert(KUKSA_V2_GRPC_OK == static_cast<int>(grpc::StatusCode::OK), "OK mismatch");
static_assert(KUKSA_V2_GRPC_CANCELLED == static_cast<int>(grpc::StatusCode::CANCELLED), "CANCELLED mismatch");
static_assert(KUKSA_V2_GRPC_UNKNOWN == static_cast<int>(grpc::StatusCode::UNKNOWN), "UNKNOWN mismatch");
static_assert(KUKSA_V2_GRPC_INVALID_ARGUMENT == static_cast<int>(grpc::StatusCode::INVALID_ARGUMENT), "INVALID_ARGUMENT mismatch");
static_assert(KUKSA_V2_GRPC_DEADLINE_EXCEEDED == static_cast<int>(grpc::StatusCode::DEADLINE_EXCEEDED), "DEADLINE_EXCEEDED mismatch");
static_assert(KUKSA_V2_GRPC_NOT_FOUND == static_cast<int>(grpc::StatusCode::NOT_FOUND), "NOT_FOUND mismatch");
static_assert(KUKSA_V2_GRPC_ALREADY_EXISTS == static_cast<int>(grpc::StatusCode::ALREADY_EXISTS), "ALREADY_EXISTS mismatch");
static_assert(KUKSA_V2_GRPC_PERMISSION_DENIED == static_cast<int>(grpc::StatusCode::PERMISSION_DENIED), "PERMISSION_DENIED mismatch");
static_assert(KUKSA_V2_GRPC_RESOURCE_EXHAUSTED == static_cast<int>(grpc::StatusCode::RESOURCE_EXHAUSTED), "RESOURCE_EXHAUSTED mismatch");
static_assert(KUKSA_V2_GRPC_FAILED_PRECONDITION == static_cast<int>(grpc::StatusCode::FAILED_PRECONDITION), "FAILED_PRECONDITION mismatch");
static_assert(KUKSA_V2_GRPC_ABORTED == static_cast<int>(grpc::StatusCode::ABORTED), "ABORTED mismatch");
static_assert(KUKSA_V2_GRPC_OUT_OF_RANGE == static_cast<int>(grpc::StatusCode::OUT_OF_RANGE), "OUT_OF_RANGE mismatch");
static_assert(KUKSA_V2_GRPC_UNIMPLEMENTED == static_cast<int>(grpc::StatusCode::UNIMPLEMENTED), "UNIMPLEMENTED mismatch");
static_assert(KUKSA_V2_GRPC_INTERNAL == static_cast<int>(grpc::StatusCode::INTERNAL), "INTERNAL mismatch");
static_assert(KUKSA_V2_GRPC_UNAVAILABLE == static_cast<int>(grpc::StatusCode::UNAVAILABLE), "UNAVAILABLE mismatch");
static_assert(KUKSA_V2_GRPC_DATA_LOSS == static_cast<int>(grpc::StatusCode::DATA_LOSS), "DATA_LOSS mismatch");
static_assert(KUKSA_V2_GRPC_UNAUTHENTICATED == static_cast<int>(grpc::StatusCode::UNAUTHENTICATED), "UNAUTHENTICATED mismatch");

static_assert(KUKSA_V2_FILTER_ERROR_CODE_UNSPECIFIED == static_cast<int>(v2::FILTER_ERROR_CODE_UNSPECIFIED), "FilterError mismatch");
static_assert(KUKSA_V2_FILTER_ERROR_CODE_UNKNOWN_SINGAL_ID == static_cast<int>(v2::FILTER_ERROR_CODE_UNKNOWN_SINGAL_ID), "FilterError mismatch");

static_assert(KUKSA_V2_PROVIDER_ERROR_CODE_UNSPECIFIED == static_cast<int>(v2::CODE_UNSPECIFIED), "ProviderError mismatch");
static_assert(KUKSA_V2_PROVIDER_ERROR_CODE_NETWORK_ERROR == static_cast<int>(v2::CODE_NETWORK_ERROR), "ProviderError mismatch");
static_assert(KUKSA_V2_PROVIDER_ERROR_CODE_OVERLOAD == static_cast<int>(v2::CODE_OVERLOAD), "ProviderError mismatch");

static_assert(KUKSA_V2_ERROR_CODE_UNSPECIFIED == static_cast<int>(v2::ERROR_CODE_UNSPECIFIED), "ErrorCode mismatch");
static_assert(KUKSA_V2_ERROR_CODE_OK == static_cast<int>(v2::ERROR_CODE_OK), "ErrorCode mismatch");
static_assert(KUKSA_V2_ERROR_CODE_INVALID_ARGUMENT == static_cast<int>(v2::ERROR_CODE_INVALID_ARGUMENT), "ErrorCode mismatch");
static_assert(KUKSA_V2_ERROR_CODE_NOT_FOUND == static_cast<int>(v2::ERROR_CODE_NOT_FOUND), "ErrorCode mismatch");
static_assert(KUKSA_V2_ERROR_CODE_PERMISSION_DENIED == static_cast<int>(v2::ERROR_CODE_PERMISSION_DENIED), "ErrorCode mismatch");

static_assert(KUKSA_V2_DATA_TYPE_UNSPECIFIED == static_cast<int>(v2::DATA_TYPE_UNSPECIFIED), "DataType mismatch");
static_assert(KUKSA_V2_DATA_TYPE_TIMESTAMP_ARRAY == static_cast<int>(v2::DATA_TYPE_TIMESTAMP_ARRAY), "DataType mismatch");

static_assert(KUKSA_V2_ENTRY_TYPE_UNSPECIFIED == static_cast<int>(v2::ENTRY_TYPE_UNSPECIFIED), "EntryType mismatch");
static_assert(KUKSA_V2_ENTRY_TYPE_ATTRIBUTE == static_cast<int>(v2::ENTRY_TYPE_ATTRIBUTE), "EntryType mismatch");
static_assert(KUKSA_V2_ENTRY_TYPE_SENSOR == static_cast<int>(v2::ENTRY_TYPE_SENSOR), "EntryType mismatch");
static_assert(KUKSA_V2_ENTRY_TYPE_ACTUATOR == static_cast<int>(v2::ENTRY_TYPE_ACTUATOR), "EntryType mismatch");

static_assert(KUKSA_V2_VALUE_NOT_SET == static_cast<int>(v2::Value::TYPED_VALUE_NOT_SET), "Value oneof mismatch");
static_assert(KUKSA_V2_VALUE_DOUBLE_ARRAY == static_cast<int>(v2::Value::kDoubleArray), "Value oneof mismatch");
static_assert(KUKSA_V2_SIGNAL_ID_NOT_SET == static_cast<int>(v2::SignalID::SIGNAL_NOT_SET), "SignalID oneof mismatch");
static_assert(KUKSA_V2_SIGNAL_ID_ID == static_cast<int>(v2::SignalID::kId), "SignalID oneof mismatch");
static_assert(KUKSA_V2_SIGNAL_ID_PATH == static_cast<int>(v2::SignalID::kPath), "SignalID oneof mismatch");
static_assert(KUKSA_V2_PROVIDER_REQ_NOT_SET == static_cast<int>(v2::OpenProviderStreamRequest::ACTION_NOT_SET), "OpenProviderStreamRequest oneof mismatch");
static_assert(KUKSA_V2_PROVIDER_REQ_PROVIDER_ERROR_INDICATION == static_cast<int>(v2::OpenProviderStreamRequest::kProviderErrorIndication), "OpenProviderStreamRequest oneof mismatch");
static_assert(KUKSA_V2_PROVIDER_RESP_NOT_SET == static_cast<int>(v2::OpenProviderStreamResponse::ACTION_NOT_SET), "OpenProviderStreamResponse oneof mismatch");
static_assert(KUKSA_V2_PROVIDER_RESP_GET_PROVIDER_VALUE_REQUEST == static_cast<int>(v2::OpenProviderStreamResponse::kGetProviderValueRequest), "OpenProviderStreamResponse oneof mismatch");

char *dup_cstr(const std::string &s) {
    if (s.empty()) {
        return nullptr;
    }
    char *copy = static_cast<char *>(std::malloc(s.size() + 1));
    if (copy == nullptr) {
        return nullptr;
    }
    std::memcpy(copy, s.data(), s.size());
    copy[s.size()] = '\0';
    return copy;
}

void set_status(kuksa_v2_status_t *out, kuksa_v2_grpc_status_code_t code, const std::string &msg) {
    if (out == nullptr) {
        return;
    }
    std::free(out->message);
    out->code = code;
    out->message = dup_cstr(msg);
}

void set_status_from_grpc(kuksa_v2_status_t *out, const grpc::Status &st) {
    if (out == nullptr) {
        return;
    }
    set_status(
        out,
        static_cast<kuksa_v2_grpc_status_code_t>(st.error_code()),
        st.ok() ? std::string() : st.error_message());
}

void apply_call_options(grpc::ClientContext *ctx, const kuksa_v2_call_options_t *opts) {
    if (opts == nullptr) {
        return;
    }
    if (opts->timeout_ms > 0) {
        ctx->set_deadline(std::chrono::system_clock::now() + std::chrono::milliseconds(opts->timeout_ms));
    }
    if (opts->metadata != nullptr) {
        for (size_t i = 0; i < opts->metadata_count; ++i) {
            if (opts->metadata[i].key != nullptr && opts->metadata[i].value != nullptr) {
                ctx->AddMetadata(opts->metadata[i].key, opts->metadata[i].value);
            }
        }
    }
}

template <typename CType, typename CppType>
inline CppType *unwrap(CType *p) {
    return reinterpret_cast<CppType *>(p);
}

template <typename CType, typename CppType>
inline const CppType *unwrap(const CType *p) {
    return reinterpret_cast<const CppType *>(p);
}

template <typename CType, typename CppType>
inline CType *wrap(CppType *p) {
    return reinterpret_cast<CType *>(p);
}

template <typename CType, typename CppType>
inline const CType *wrap(const CppType *p) {
    return reinterpret_cast<const CType *>(p);
}

template <typename CppType>
bool serialize_msg(const CppType *msg, kuksa_v2_buffer_t *out) {
    if (out == nullptr) {
        return false;
    }
    out->data = nullptr;
    out->size = 0;
    if (msg == nullptr) {
        return false;
    }
    try {
        std::string encoded;
        if (!msg->SerializeToString(&encoded)) {
            return false;
        }
        if (encoded.empty()) {
            return true;
        }
        uint8_t *buf = static_cast<uint8_t *>(std::malloc(encoded.size()));
        if (buf == nullptr) {
            return false;
        }
        std::memcpy(buf, encoded.data(), encoded.size());
        out->data = buf;
        out->size = encoded.size();
        return true;
    } catch (...) {
        out->data = nullptr;
        out->size = 0;
        return false;
    }
}

template <typename CppType>
bool deserialize_msg(CppType *msg, const uint8_t *data, size_t size) {
    if (msg == nullptr) {
        return false;
    }
    if (data == nullptr && size > 0) {
        return false;
    }
    if (size > static_cast<size_t>(std::numeric_limits<int>::max())) {
        return false;
    }
    try {
        const void *ptr = (data == nullptr) ? static_cast<const void *>("") : static_cast<const void *>(data);
        return msg->ParseFromArray(ptr, static_cast<int>(size));
    } catch (...) {
        return false;
    }
}

} /* namespace */

/* Internal client and stream wrapper definitions */
struct kuksa_v2_client {
    std::shared_ptr<grpc::Channel> channel;
    std::unique_ptr<v2::VAL::Stub> stub;
};

struct kuksa_v2_subscribe_stream {
    std::unique_ptr<grpc::ClientContext> context;
    std::unique_ptr<grpc::ClientReader<v2::SubscribeResponse>> reader;
};

struct kuksa_v2_subscribe_by_id_stream {
    std::unique_ptr<grpc::ClientContext> context;
    std::unique_ptr<grpc::ClientReader<v2::SubscribeByIdResponse>> reader;
};

struct kuksa_v2_actuate_stream {
    std::unique_ptr<grpc::ClientContext> context;
    v2::ActuateResponse response;
    std::unique_ptr<grpc::ClientWriter<v2::ActuateRequest>> writer;
};

struct kuksa_v2_provider_stream {
    std::unique_ptr<grpc::ClientContext> context;
    std::unique_ptr<grpc::ClientReaderWriter<v2::OpenProviderStreamRequest, v2::OpenProviderStreamResponse>> stream;
};

namespace {

template <typename ReqT, typename RespT, typename StubFn>
bool call_unary_rpc(
    kuksa_v2_client_t *client,
    const ReqT *request,
    RespT *response,
    const kuksa_v2_call_options_t *call_options,
    kuksa_v2_status_t *status,
    StubFn fn) {
    if (client == nullptr || client->stub == nullptr || request == nullptr || response == nullptr) {
        set_status(status, KUKSA_V2_GRPC_INVALID_ARGUMENT, "client, request, and response must be non-NULL");
        return false;
    }
    try {
        grpc::ClientContext ctx;
        apply_call_options(&ctx, call_options);
        const grpc::Status st = fn(client->stub.get(), &ctx, *request, response);
        set_status_from_grpc(status, st);
        return st.ok();
    } catch (const std::exception &e) {
        set_status(status, KUKSA_V2_GRPC_INTERNAL, e.what());
        return false;
    } catch (...) {
        set_status(status, KUKSA_V2_GRPC_INTERNAL, "unknown C++ exception");
        return false;
    }
}

} /* namespace */

extern "C" {

/* ============================================================================
 * Memory and status helpers
 * ============================================================================ */

void kuksa_v2_buffer_free(kuksa_v2_buffer_t *buf) {
    if (buf == nullptr) {
        return;
    }
    std::free(buf->data);
    buf->data = nullptr;
    buf->size = 0;
}

void kuksa_v2_status_clear(kuksa_v2_status_t *status) {
    if (status == nullptr) {
        return;
    }
    std::free(status->message);
    status->code = KUKSA_V2_GRPC_OK;
    status->message = nullptr;
}

const char *kuksa_v2_grpc_status_code_name(kuksa_v2_grpc_status_code_t code) {
    switch (code) {
        case KUKSA_V2_GRPC_OK: return "OK";
        case KUKSA_V2_GRPC_CANCELLED: return "CANCELLED";
        case KUKSA_V2_GRPC_UNKNOWN: return "UNKNOWN";
        case KUKSA_V2_GRPC_INVALID_ARGUMENT: return "INVALID_ARGUMENT";
        case KUKSA_V2_GRPC_DEADLINE_EXCEEDED: return "DEADLINE_EXCEEDED";
        case KUKSA_V2_GRPC_NOT_FOUND: return "NOT_FOUND";
        case KUKSA_V2_GRPC_ALREADY_EXISTS: return "ALREADY_EXISTS";
        case KUKSA_V2_GRPC_PERMISSION_DENIED: return "PERMISSION_DENIED";
        case KUKSA_V2_GRPC_RESOURCE_EXHAUSTED: return "RESOURCE_EXHAUSTED";
        case KUKSA_V2_GRPC_FAILED_PRECONDITION: return "FAILED_PRECONDITION";
        case KUKSA_V2_GRPC_ABORTED: return "ABORTED";
        case KUKSA_V2_GRPC_OUT_OF_RANGE: return "OUT_OF_RANGE";
        case KUKSA_V2_GRPC_UNIMPLEMENTED: return "UNIMPLEMENTED";
        case KUKSA_V2_GRPC_INTERNAL: return "INTERNAL";
        case KUKSA_V2_GRPC_UNAVAILABLE: return "UNAVAILABLE";
        case KUKSA_V2_GRPC_DATA_LOSS: return "DATA_LOSS";
        case KUKSA_V2_GRPC_UNAUTHENTICATED: return "UNAUTHENTICATED";
        default: return "UNKNOWN_STATUS_CODE";
    }
}

/* ============================================================================
 * Common lifecycle and serialization definitions
 * ============================================================================ */

#define KUKSA_V2_DEFINE_MSG_COMMON(cname, cppname) \
    cname##_t *cname##_create(void) { \
        try { \
            return wrap<cname##_t>(new v2::cppname()); \
        } catch (...) { \
            return nullptr; \
        } \
    } \
    void cname##_destroy(cname##_t *msg) { \
        delete unwrap<cname##_t, v2::cppname>(msg); \
    } \
    void cname##_clear(cname##_t *msg) { \
        if (msg != nullptr) { \
            unwrap<cname##_t, v2::cppname>(msg)->Clear(); \
        } \
    } \
    bool cname##_serialize(const cname##_t *msg, kuksa_v2_buffer_t *out) { \
        return serialize_msg(unwrap<cname##_t, v2::cppname>(msg), out); \
    } \
    bool cname##_deserialize(cname##_t *msg, const uint8_t *data, size_t size) { \
        return deserialize_msg(unwrap<cname##_t, v2::cppname>(msg), data, size); \
    }

KUKSA_V2_DEFINE_MSG_COMMON(kuksa_v2_datapoint, Datapoint)
KUKSA_V2_DEFINE_MSG_COMMON(kuksa_v2_value, Value)
KUKSA_V2_DEFINE_MSG_COMMON(kuksa_v2_sample_interval, SampleInterval)
KUKSA_V2_DEFINE_MSG_COMMON(kuksa_v2_filter, Filter)
KUKSA_V2_DEFINE_MSG_COMMON(kuksa_v2_signal_id, SignalID)
KUKSA_V2_DEFINE_MSG_COMMON(kuksa_v2_error, Error)
KUKSA_V2_DEFINE_MSG_COMMON(kuksa_v2_metadata, Metadata)

KUKSA_V2_DEFINE_MSG_COMMON(kuksa_v2_get_value_request, GetValueRequest)
KUKSA_V2_DEFINE_MSG_COMMON(kuksa_v2_get_value_response, GetValueResponse)
KUKSA_V2_DEFINE_MSG_COMMON(kuksa_v2_get_values_request, GetValuesRequest)
KUKSA_V2_DEFINE_MSG_COMMON(kuksa_v2_get_values_response, GetValuesResponse)
KUKSA_V2_DEFINE_MSG_COMMON(kuksa_v2_subscribe_request, SubscribeRequest)
KUKSA_V2_DEFINE_MSG_COMMON(kuksa_v2_subscribe_response, SubscribeResponse)
KUKSA_V2_DEFINE_MSG_COMMON(kuksa_v2_subscribe_by_id_request, SubscribeByIdRequest)
KUKSA_V2_DEFINE_MSG_COMMON(kuksa_v2_subscribe_by_id_response, SubscribeByIdResponse)
KUKSA_V2_DEFINE_MSG_COMMON(kuksa_v2_actuate_request, ActuateRequest)
KUKSA_V2_DEFINE_MSG_COMMON(kuksa_v2_actuate_response, ActuateResponse)
KUKSA_V2_DEFINE_MSG_COMMON(kuksa_v2_batch_actuate_request, BatchActuateRequest)
KUKSA_V2_DEFINE_MSG_COMMON(kuksa_v2_batch_actuate_response, BatchActuateResponse)
KUKSA_V2_DEFINE_MSG_COMMON(kuksa_v2_list_metadata_request, ListMetadataRequest)
KUKSA_V2_DEFINE_MSG_COMMON(kuksa_v2_list_metadata_response, ListMetadataResponse)
KUKSA_V2_DEFINE_MSG_COMMON(kuksa_v2_publish_value_request, PublishValueRequest)
KUKSA_V2_DEFINE_MSG_COMMON(kuksa_v2_publish_value_response, PublishValueResponse)
KUKSA_V2_DEFINE_MSG_COMMON(kuksa_v2_publish_values_request, PublishValuesRequest)
KUKSA_V2_DEFINE_MSG_COMMON(kuksa_v2_publish_values_response, PublishValuesResponse)
KUKSA_V2_DEFINE_MSG_COMMON(kuksa_v2_provide_actuation_request, ProvideActuationRequest)
KUKSA_V2_DEFINE_MSG_COMMON(kuksa_v2_provide_actuation_response, ProvideActuationResponse)
KUKSA_V2_DEFINE_MSG_COMMON(kuksa_v2_provide_signal_request, ProvideSignalRequest)
KUKSA_V2_DEFINE_MSG_COMMON(kuksa_v2_provide_signal_response, ProvideSignalResponse)
KUKSA_V2_DEFINE_MSG_COMMON(kuksa_v2_batch_actuate_stream_request, BatchActuateStreamRequest)
KUKSA_V2_DEFINE_MSG_COMMON(kuksa_v2_batch_actuate_stream_response, BatchActuateStreamResponse)
KUKSA_V2_DEFINE_MSG_COMMON(kuksa_v2_update_filter_request, UpdateFilterRequest)
KUKSA_V2_DEFINE_MSG_COMMON(kuksa_v2_update_filter_response, UpdateFilterResponse)
KUKSA_V2_DEFINE_MSG_COMMON(kuksa_v2_provider_error_indication, ProviderErrorIndication)
KUKSA_V2_DEFINE_MSG_COMMON(kuksa_v2_get_provider_value_request, GetProviderValueRequest)
KUKSA_V2_DEFINE_MSG_COMMON(kuksa_v2_get_provider_value_response, GetProviderValueResponse)
KUKSA_V2_DEFINE_MSG_COMMON(kuksa_v2_open_provider_stream_request, OpenProviderStreamRequest)
KUKSA_V2_DEFINE_MSG_COMMON(kuksa_v2_open_provider_stream_response, OpenProviderStreamResponse)
KUKSA_V2_DEFINE_MSG_COMMON(kuksa_v2_get_server_info_request, GetServerInfoRequest)
KUKSA_V2_DEFINE_MSG_COMMON(kuksa_v2_get_server_info_response, GetServerInfoResponse)

#undef KUKSA_V2_DEFINE_MSG_COMMON

/* ============================================================================
 * types.proto accessors
 * ============================================================================ */

/* Datapoint */
bool kuksa_v2_datapoint_has_timestamp(const kuksa_v2_datapoint_t *msg) {
    return msg != nullptr && unwrap<kuksa_v2_datapoint_t, v2::Datapoint>(msg)->has_timestamp();
}

kuksa_v2_timestamp_t kuksa_v2_datapoint_get_timestamp(const kuksa_v2_datapoint_t *msg) {
    kuksa_v2_timestamp_t ts = {0, 0};
    if (msg != nullptr && unwrap<kuksa_v2_datapoint_t, v2::Datapoint>(msg)->has_timestamp()) {
        const auto &p = unwrap<kuksa_v2_datapoint_t, v2::Datapoint>(msg)->timestamp();
        ts.seconds = p.seconds();
        ts.nanos = p.nanos();
    }
    return ts;
}

void kuksa_v2_datapoint_set_timestamp(kuksa_v2_datapoint_t *msg, kuksa_v2_timestamp_t ts) {
    if (msg == nullptr) {
        return;
    }
    auto *p = unwrap<kuksa_v2_datapoint_t, v2::Datapoint>(msg)->mutable_timestamp();
    p->set_seconds(ts.seconds);
    p->set_nanos(ts.nanos);
}

void kuksa_v2_datapoint_clear_timestamp(kuksa_v2_datapoint_t *msg) {
    if (msg != nullptr) {
        unwrap<kuksa_v2_datapoint_t, v2::Datapoint>(msg)->clear_timestamp();
    }
}

bool kuksa_v2_datapoint_has_value(const kuksa_v2_datapoint_t *msg) {
    return msg != nullptr && unwrap<kuksa_v2_datapoint_t, v2::Datapoint>(msg)->has_value();
}

const kuksa_v2_value_t *kuksa_v2_datapoint_get_value(const kuksa_v2_datapoint_t *msg) {
    if (msg == nullptr || !unwrap<kuksa_v2_datapoint_t, v2::Datapoint>(msg)->has_value()) {
        return nullptr;
    }
    return wrap<kuksa_v2_value_t>(&unwrap<kuksa_v2_datapoint_t, v2::Datapoint>(msg)->value());
}

void kuksa_v2_datapoint_set_value(kuksa_v2_datapoint_t *msg, const kuksa_v2_value_t *value) {
    if (msg == nullptr) {
        return;
    }
    if (value == nullptr) {
        unwrap<kuksa_v2_datapoint_t, v2::Datapoint>(msg)->clear_value();
        return;
    }
    *unwrap<kuksa_v2_datapoint_t, v2::Datapoint>(msg)->mutable_value() =
        *unwrap<kuksa_v2_value_t, v2::Value>(value);
}

void kuksa_v2_datapoint_clear_value(kuksa_v2_datapoint_t *msg) {
    if (msg != nullptr) {
        unwrap<kuksa_v2_datapoint_t, v2::Datapoint>(msg)->clear_value();
    }
}

/* Value */
kuksa_v2_value_case_t kuksa_v2_value_get_case(const kuksa_v2_value_t *msg) {
    if (msg == nullptr) {
        return KUKSA_V2_VALUE_NOT_SET;
    }
    return static_cast<kuksa_v2_value_case_t>(
        unwrap<kuksa_v2_value_t, v2::Value>(msg)->typed_value_case());
}

void kuksa_v2_value_set_string(kuksa_v2_value_t *msg, const char *value) {
    if (msg != nullptr) {
        unwrap<kuksa_v2_value_t, v2::Value>(msg)->set_string(value != nullptr ? value : "");
    }
}

const char *kuksa_v2_value_get_string(const kuksa_v2_value_t *msg) {
    if (msg == nullptr || !unwrap<kuksa_v2_value_t, v2::Value>(msg)->has_string()) {
        return nullptr;
    }
    return unwrap<kuksa_v2_value_t, v2::Value>(msg)->string().c_str();
}

void kuksa_v2_value_set_bool(kuksa_v2_value_t *msg, bool value) {
    if (msg != nullptr) {
        unwrap<kuksa_v2_value_t, v2::Value>(msg)->set_bool_(value);
    }
}

bool kuksa_v2_value_get_bool(const kuksa_v2_value_t *msg) {
    if (msg == nullptr || !unwrap<kuksa_v2_value_t, v2::Value>(msg)->has_bool_()) {
        return false;
    }
    return unwrap<kuksa_v2_value_t, v2::Value>(msg)->bool_();
}

void kuksa_v2_value_set_int32(kuksa_v2_value_t *msg, int32_t value) {
    if (msg != nullptr) {
        unwrap<kuksa_v2_value_t, v2::Value>(msg)->set_int32(value);
    }
}

int32_t kuksa_v2_value_get_int32(const kuksa_v2_value_t *msg) {
    if (msg == nullptr || !unwrap<kuksa_v2_value_t, v2::Value>(msg)->has_int32()) {
        return 0;
    }
    return unwrap<kuksa_v2_value_t, v2::Value>(msg)->int32();
}

void kuksa_v2_value_set_int64(kuksa_v2_value_t *msg, int64_t value) {
    if (msg != nullptr) {
        unwrap<kuksa_v2_value_t, v2::Value>(msg)->set_int64(value);
    }
}

int64_t kuksa_v2_value_get_int64(const kuksa_v2_value_t *msg) {
    if (msg == nullptr || !unwrap<kuksa_v2_value_t, v2::Value>(msg)->has_int64()) {
        return 0;
    }
    return unwrap<kuksa_v2_value_t, v2::Value>(msg)->int64();
}

void kuksa_v2_value_set_uint32(kuksa_v2_value_t *msg, uint32_t value) {
    if (msg != nullptr) {
        unwrap<kuksa_v2_value_t, v2::Value>(msg)->set_uint32(value);
    }
}

uint32_t kuksa_v2_value_get_uint32(const kuksa_v2_value_t *msg) {
    if (msg == nullptr || !unwrap<kuksa_v2_value_t, v2::Value>(msg)->has_uint32()) {
        return 0;
    }
    return unwrap<kuksa_v2_value_t, v2::Value>(msg)->uint32();
}

void kuksa_v2_value_set_uint64(kuksa_v2_value_t *msg, uint64_t value) {
    if (msg != nullptr) {
        unwrap<kuksa_v2_value_t, v2::Value>(msg)->set_uint64(value);
    }
}

uint64_t kuksa_v2_value_get_uint64(const kuksa_v2_value_t *msg) {
    if (msg == nullptr || !unwrap<kuksa_v2_value_t, v2::Value>(msg)->has_uint64()) {
        return 0;
    }
    return unwrap<kuksa_v2_value_t, v2::Value>(msg)->uint64();
}

void kuksa_v2_value_set_float(kuksa_v2_value_t *msg, float value) {
    if (msg != nullptr) {
        unwrap<kuksa_v2_value_t, v2::Value>(msg)->set_float_(value);
    }
}

float kuksa_v2_value_get_float(const kuksa_v2_value_t *msg) {
    if (msg == nullptr || !unwrap<kuksa_v2_value_t, v2::Value>(msg)->has_float_()) {
        return 0.0f;
    }
    return unwrap<kuksa_v2_value_t, v2::Value>(msg)->float_();
}

void kuksa_v2_value_set_double(kuksa_v2_value_t *msg, double value) {
    if (msg != nullptr) {
        unwrap<kuksa_v2_value_t, v2::Value>(msg)->set_double_(value);
    }
}

double kuksa_v2_value_get_double(const kuksa_v2_value_t *msg) {
    if (msg == nullptr || !unwrap<kuksa_v2_value_t, v2::Value>(msg)->has_double_()) {
        return 0.0;
    }
    return unwrap<kuksa_v2_value_t, v2::Value>(msg)->double_();
}

void kuksa_v2_value_set_string_array(kuksa_v2_value_t *msg, const char *const *values, size_t count) {
    if (msg == nullptr) {
        return;
    }
    auto *arr = unwrap<kuksa_v2_value_t, v2::Value>(msg)->mutable_string_array();
    arr->clear_values();
    if (values == nullptr) {
        return;
    }
    for (size_t i = 0; i < count; ++i) {
        arr->add_values(values[i] != nullptr ? values[i] : "");
    }
}

size_t kuksa_v2_value_get_string_array_size(const kuksa_v2_value_t *msg) {
    if (msg == nullptr || !unwrap<kuksa_v2_value_t, v2::Value>(msg)->has_string_array()) {
        return 0;
    }
    return static_cast<size_t>(unwrap<kuksa_v2_value_t, v2::Value>(msg)->string_array().values_size());
}

const char *kuksa_v2_value_get_string_array_at(const kuksa_v2_value_t *msg, size_t index) {
    if (msg == nullptr || !unwrap<kuksa_v2_value_t, v2::Value>(msg)->has_string_array()) {
        return nullptr;
    }
    const auto &arr = unwrap<kuksa_v2_value_t, v2::Value>(msg)->string_array();
    if (index >= static_cast<size_t>(arr.values_size())) {
        return nullptr;
    }
    return arr.values(static_cast<int>(index)).c_str();
}

void kuksa_v2_value_set_bool_array(kuksa_v2_value_t *msg, const bool *values, size_t count) {
    if (msg == nullptr) {
        return;
    }
    auto *arr = unwrap<kuksa_v2_value_t, v2::Value>(msg)->mutable_bool_array();
    arr->clear_values();
    if (values == nullptr) {
        return;
    }
    for (size_t i = 0; i < count; ++i) {
        arr->add_values(values[i]);
    }
}

size_t kuksa_v2_value_get_bool_array_size(const kuksa_v2_value_t *msg) {
    if (msg == nullptr || !unwrap<kuksa_v2_value_t, v2::Value>(msg)->has_bool_array()) {
        return 0;
    }
    return static_cast<size_t>(unwrap<kuksa_v2_value_t, v2::Value>(msg)->bool_array().values_size());
}

bool kuksa_v2_value_get_bool_array_at(const kuksa_v2_value_t *msg, size_t index) {
    if (msg == nullptr || !unwrap<kuksa_v2_value_t, v2::Value>(msg)->has_bool_array()) {
        return false;
    }
    const auto &arr = unwrap<kuksa_v2_value_t, v2::Value>(msg)->bool_array();
    if (index >= static_cast<size_t>(arr.values_size())) {
        return false;
    }
    return arr.values(static_cast<int>(index));
}

#define KUKSA_V2_DEFINE_VALUE_NUM_ARRAY(name, ctype, field) \
    void kuksa_v2_value_set_##name##_array(kuksa_v2_value_t *msg, const ctype *values, size_t count) { \
        if (msg == nullptr) { \
            return; \
        } \
        auto *arr = unwrap<kuksa_v2_value_t, v2::Value>(msg)->mutable_##field##_array(); \
        arr->clear_values(); \
        if (values != nullptr && count > 0) { \
            arr->mutable_values()->Add(values, values + count); \
        } \
    } \
    const ctype *kuksa_v2_value_get_##name##_array(const kuksa_v2_value_t *msg, size_t *out_count) { \
        if (out_count != nullptr) { \
            *out_count = 0; \
        } \
        if (msg == nullptr || !unwrap<kuksa_v2_value_t, v2::Value>(msg)->has_##field##_array()) { \
            return nullptr; \
        } \
        const auto &vals = unwrap<kuksa_v2_value_t, v2::Value>(msg)->field##_array().values(); \
        if (out_count != nullptr) { \
            *out_count = static_cast<size_t>(vals.size()); \
        } \
        return vals.empty() ? nullptr : vals.data(); \
    }

KUKSA_V2_DEFINE_VALUE_NUM_ARRAY(int32, int32_t, int32)
KUKSA_V2_DEFINE_VALUE_NUM_ARRAY(int64, int64_t, int64)
KUKSA_V2_DEFINE_VALUE_NUM_ARRAY(uint32, uint32_t, uint32)
KUKSA_V2_DEFINE_VALUE_NUM_ARRAY(uint64, uint64_t, uint64)
KUKSA_V2_DEFINE_VALUE_NUM_ARRAY(float, float, float)
KUKSA_V2_DEFINE_VALUE_NUM_ARRAY(double, double, double)

#undef KUKSA_V2_DEFINE_VALUE_NUM_ARRAY

/* SampleInterval */
uint32_t kuksa_v2_sample_interval_get_interval_ms(const kuksa_v2_sample_interval_t *msg) {
    return msg != nullptr ? unwrap<kuksa_v2_sample_interval_t, v2::SampleInterval>(msg)->interval_ms() : 0;
}

void kuksa_v2_sample_interval_set_interval_ms(kuksa_v2_sample_interval_t *msg, uint32_t interval_ms) {
    if (msg != nullptr) {
        unwrap<kuksa_v2_sample_interval_t, v2::SampleInterval>(msg)->set_interval_ms(interval_ms);
    }
}

/* Filter */
uint32_t kuksa_v2_filter_get_duration_ms(const kuksa_v2_filter_t *msg) {
    return msg != nullptr ? unwrap<kuksa_v2_filter_t, v2::Filter>(msg)->duration_ms() : 0;
}

void kuksa_v2_filter_set_duration_ms(kuksa_v2_filter_t *msg, uint32_t duration_ms) {
    if (msg != nullptr) {
        unwrap<kuksa_v2_filter_t, v2::Filter>(msg)->set_duration_ms(duration_ms);
    }
}

bool kuksa_v2_filter_has_min_sample_interval(const kuksa_v2_filter_t *msg) {
    return msg != nullptr && unwrap<kuksa_v2_filter_t, v2::Filter>(msg)->has_min_sample_interval();
}

const kuksa_v2_sample_interval_t *kuksa_v2_filter_get_min_sample_interval(const kuksa_v2_filter_t *msg) {
    if (msg == nullptr || !unwrap<kuksa_v2_filter_t, v2::Filter>(msg)->has_min_sample_interval()) {
        return nullptr;
    }
    return wrap<kuksa_v2_sample_interval_t>(&unwrap<kuksa_v2_filter_t, v2::Filter>(msg)->min_sample_interval());
}

void kuksa_v2_filter_set_min_sample_interval(kuksa_v2_filter_t *msg, const kuksa_v2_sample_interval_t *interval) {
    if (msg == nullptr) {
        return;
    }
    if (interval == nullptr) {
        unwrap<kuksa_v2_filter_t, v2::Filter>(msg)->clear_min_sample_interval();
        return;
    }
    *unwrap<kuksa_v2_filter_t, v2::Filter>(msg)->mutable_min_sample_interval() =
        *unwrap<kuksa_v2_sample_interval_t, v2::SampleInterval>(interval);
}

/* SignalID */
kuksa_v2_signal_id_case_t kuksa_v2_signal_id_get_case(const kuksa_v2_signal_id_t *msg) {
    if (msg == nullptr) {
        return KUKSA_V2_SIGNAL_ID_NOT_SET;
    }
    return static_cast<kuksa_v2_signal_id_case_t>(
        unwrap<kuksa_v2_signal_id_t, v2::SignalID>(msg)->signal_case());
}

int32_t kuksa_v2_signal_id_get_id(const kuksa_v2_signal_id_t *msg) {
    if (msg == nullptr || !unwrap<kuksa_v2_signal_id_t, v2::SignalID>(msg)->has_id()) {
        return 0;
    }
    return unwrap<kuksa_v2_signal_id_t, v2::SignalID>(msg)->id();
}

void kuksa_v2_signal_id_set_id(kuksa_v2_signal_id_t *msg, int32_t id) {
    if (msg != nullptr) {
        unwrap<kuksa_v2_signal_id_t, v2::SignalID>(msg)->set_id(id);
    }
}

const char *kuksa_v2_signal_id_get_path(const kuksa_v2_signal_id_t *msg) {
    if (msg == nullptr || !unwrap<kuksa_v2_signal_id_t, v2::SignalID>(msg)->has_path()) {
        return nullptr;
    }
    return unwrap<kuksa_v2_signal_id_t, v2::SignalID>(msg)->path().c_str();
}

void kuksa_v2_signal_id_set_path(kuksa_v2_signal_id_t *msg, const char *path) {
    if (msg != nullptr) {
        unwrap<kuksa_v2_signal_id_t, v2::SignalID>(msg)->set_path(path != nullptr ? path : "");
    }
}

/* Error */
kuksa_v2_error_code_t kuksa_v2_error_get_code(const kuksa_v2_error_t *msg) {
    if (msg == nullptr) {
        return KUKSA_V2_ERROR_CODE_UNSPECIFIED;
    }
    return static_cast<kuksa_v2_error_code_t>(unwrap<kuksa_v2_error_t, v2::Error>(msg)->code());
}

void kuksa_v2_error_set_code(kuksa_v2_error_t *msg, kuksa_v2_error_code_t code) {
    if (msg != nullptr) {
        unwrap<kuksa_v2_error_t, v2::Error>(msg)->set_code(static_cast<v2::ErrorCode>(code));
    }
}

const char *kuksa_v2_error_get_message(const kuksa_v2_error_t *msg) {
    return msg != nullptr ? unwrap<kuksa_v2_error_t, v2::Error>(msg)->message().c_str() : "";
}

void kuksa_v2_error_set_message(kuksa_v2_error_t *msg, const char *message) {
    if (msg != nullptr) {
        unwrap<kuksa_v2_error_t, v2::Error>(msg)->set_message(message != nullptr ? message : "");
    }
}

/* Metadata */
const char *kuksa_v2_metadata_get_path(const kuksa_v2_metadata_t *msg) {
    return msg != nullptr ? unwrap<kuksa_v2_metadata_t, v2::Metadata>(msg)->path().c_str() : "";
}
void kuksa_v2_metadata_set_path(kuksa_v2_metadata_t *msg, const char *path) {
    if (msg != nullptr) {
        unwrap<kuksa_v2_metadata_t, v2::Metadata>(msg)->set_path(path != nullptr ? path : "");
    }
}
int32_t kuksa_v2_metadata_get_id(const kuksa_v2_metadata_t *msg) {
    return msg != nullptr ? unwrap<kuksa_v2_metadata_t, v2::Metadata>(msg)->id() : 0;
}
void kuksa_v2_metadata_set_id(kuksa_v2_metadata_t *msg, int32_t id) {
    if (msg != nullptr) {
        unwrap<kuksa_v2_metadata_t, v2::Metadata>(msg)->set_id(id);
    }
}
kuksa_v2_data_type_t kuksa_v2_metadata_get_data_type(const kuksa_v2_metadata_t *msg) {
    return msg != nullptr
        ? static_cast<kuksa_v2_data_type_t>(unwrap<kuksa_v2_metadata_t, v2::Metadata>(msg)->data_type())
        : KUKSA_V2_DATA_TYPE_UNSPECIFIED;
}
void kuksa_v2_metadata_set_data_type(kuksa_v2_metadata_t *msg, kuksa_v2_data_type_t data_type) {
    if (msg != nullptr) {
        unwrap<kuksa_v2_metadata_t, v2::Metadata>(msg)->set_data_type(static_cast<v2::DataType>(data_type));
    }
}
kuksa_v2_entry_type_t kuksa_v2_metadata_get_entry_type(const kuksa_v2_metadata_t *msg) {
    return msg != nullptr
        ? static_cast<kuksa_v2_entry_type_t>(unwrap<kuksa_v2_metadata_t, v2::Metadata>(msg)->entry_type())
        : KUKSA_V2_ENTRY_TYPE_UNSPECIFIED;
}
void kuksa_v2_metadata_set_entry_type(kuksa_v2_metadata_t *msg, kuksa_v2_entry_type_t entry_type) {
    if (msg != nullptr) {
        unwrap<kuksa_v2_metadata_t, v2::Metadata>(msg)->set_entry_type(static_cast<v2::EntryType>(entry_type));
    }
}
const char *kuksa_v2_metadata_get_description(const kuksa_v2_metadata_t *msg) {
    return msg != nullptr ? unwrap<kuksa_v2_metadata_t, v2::Metadata>(msg)->description().c_str() : "";
}
void kuksa_v2_metadata_set_description(kuksa_v2_metadata_t *msg, const char *description) {
    if (msg != nullptr) {
        unwrap<kuksa_v2_metadata_t, v2::Metadata>(msg)->set_description(description != nullptr ? description : "");
    }
}
const char *kuksa_v2_metadata_get_comment(const kuksa_v2_metadata_t *msg) {
    return msg != nullptr ? unwrap<kuksa_v2_metadata_t, v2::Metadata>(msg)->comment().c_str() : "";
}
void kuksa_v2_metadata_set_comment(kuksa_v2_metadata_t *msg, const char *comment) {
    if (msg != nullptr) {
        unwrap<kuksa_v2_metadata_t, v2::Metadata>(msg)->set_comment(comment != nullptr ? comment : "");
    }
}
const char *kuksa_v2_metadata_get_deprecation(const kuksa_v2_metadata_t *msg) {
    return msg != nullptr ? unwrap<kuksa_v2_metadata_t, v2::Metadata>(msg)->deprecation().c_str() : "";
}
void kuksa_v2_metadata_set_deprecation(kuksa_v2_metadata_t *msg, const char *deprecation) {
    if (msg != nullptr) {
        unwrap<kuksa_v2_metadata_t, v2::Metadata>(msg)->set_deprecation(deprecation != nullptr ? deprecation : "");
    }
}
const char *kuksa_v2_metadata_get_unit(const kuksa_v2_metadata_t *msg) {
    return msg != nullptr ? unwrap<kuksa_v2_metadata_t, v2::Metadata>(msg)->unit().c_str() : "";
}
void kuksa_v2_metadata_set_unit(kuksa_v2_metadata_t *msg, const char *unit) {
    if (msg != nullptr) {
        unwrap<kuksa_v2_metadata_t, v2::Metadata>(msg)->set_unit(unit != nullptr ? unit : "");
    }
}
bool kuksa_v2_metadata_has_allowed_values(const kuksa_v2_metadata_t *msg) {
    return msg != nullptr && unwrap<kuksa_v2_metadata_t, v2::Metadata>(msg)->has_allowed_values();
}
const kuksa_v2_value_t *kuksa_v2_metadata_get_allowed_values(const kuksa_v2_metadata_t *msg) {
    if (msg == nullptr || !unwrap<kuksa_v2_metadata_t, v2::Metadata>(msg)->has_allowed_values()) {
        return nullptr;
    }
    return wrap<kuksa_v2_value_t>(&unwrap<kuksa_v2_metadata_t, v2::Metadata>(msg)->allowed_values());
}
void kuksa_v2_metadata_set_allowed_values(kuksa_v2_metadata_t *msg, const kuksa_v2_value_t *value) {
    if (msg == nullptr) {
        return;
    }
    if (value == nullptr) {
        unwrap<kuksa_v2_metadata_t, v2::Metadata>(msg)->clear_allowed_values();
        return;
    }
    *unwrap<kuksa_v2_metadata_t, v2::Metadata>(msg)->mutable_allowed_values() =
        *unwrap<kuksa_v2_value_t, v2::Value>(value);
}
bool kuksa_v2_metadata_has_min(const kuksa_v2_metadata_t *msg) {
    return msg != nullptr && unwrap<kuksa_v2_metadata_t, v2::Metadata>(msg)->has_min();
}
const kuksa_v2_value_t *kuksa_v2_metadata_get_min(const kuksa_v2_metadata_t *msg) {
    if (msg == nullptr || !unwrap<kuksa_v2_metadata_t, v2::Metadata>(msg)->has_min()) {
        return nullptr;
    }
    return wrap<kuksa_v2_value_t>(&unwrap<kuksa_v2_metadata_t, v2::Metadata>(msg)->min());
}
void kuksa_v2_metadata_set_min(kuksa_v2_metadata_t *msg, const kuksa_v2_value_t *value) {
    if (msg == nullptr) {
        return;
    }
    if (value == nullptr) {
        unwrap<kuksa_v2_metadata_t, v2::Metadata>(msg)->clear_min();
        return;
    }
    *unwrap<kuksa_v2_metadata_t, v2::Metadata>(msg)->mutable_min() =
        *unwrap<kuksa_v2_value_t, v2::Value>(value);
}
bool kuksa_v2_metadata_has_max(const kuksa_v2_metadata_t *msg) {
    return msg != nullptr && unwrap<kuksa_v2_metadata_t, v2::Metadata>(msg)->has_max();
}
const kuksa_v2_value_t *kuksa_v2_metadata_get_max(const kuksa_v2_metadata_t *msg) {
    if (msg == nullptr || !unwrap<kuksa_v2_metadata_t, v2::Metadata>(msg)->has_max()) {
        return nullptr;
    }
    return wrap<kuksa_v2_value_t>(&unwrap<kuksa_v2_metadata_t, v2::Metadata>(msg)->max());
}
void kuksa_v2_metadata_set_max(kuksa_v2_metadata_t *msg, const kuksa_v2_value_t *value) {
    if (msg == nullptr) {
        return;
    }
    if (value == nullptr) {
        unwrap<kuksa_v2_metadata_t, v2::Metadata>(msg)->clear_max();
        return;
    }
    *unwrap<kuksa_v2_metadata_t, v2::Metadata>(msg)->mutable_max() =
        *unwrap<kuksa_v2_value_t, v2::Value>(value);
}
bool kuksa_v2_metadata_has_min_sample_interval(const kuksa_v2_metadata_t *msg) {
    return msg != nullptr && unwrap<kuksa_v2_metadata_t, v2::Metadata>(msg)->has_min_sample_interval();
}
const kuksa_v2_sample_interval_t *kuksa_v2_metadata_get_min_sample_interval(const kuksa_v2_metadata_t *msg) {
    if (msg == nullptr || !unwrap<kuksa_v2_metadata_t, v2::Metadata>(msg)->has_min_sample_interval()) {
        return nullptr;
    }
    return wrap<kuksa_v2_sample_interval_t>(&unwrap<kuksa_v2_metadata_t, v2::Metadata>(msg)->min_sample_interval());
}
void kuksa_v2_metadata_set_min_sample_interval(kuksa_v2_metadata_t *msg, const kuksa_v2_sample_interval_t *interval) {
    if (msg == nullptr) {
        return;
    }
    if (interval == nullptr) {
        unwrap<kuksa_v2_metadata_t, v2::Metadata>(msg)->clear_min_sample_interval();
        return;
    }
    *unwrap<kuksa_v2_metadata_t, v2::Metadata>(msg)->mutable_min_sample_interval() =
        *unwrap<kuksa_v2_sample_interval_t, v2::SampleInterval>(interval);
}

/* ============================================================================
 * val.proto accessors
 * ============================================================================ */

/* GetValueRequest / GetValueResponse */
bool kuksa_v2_get_value_request_has_signal_id(const kuksa_v2_get_value_request_t *msg) {
    return msg != nullptr && unwrap<kuksa_v2_get_value_request_t, v2::GetValueRequest>(msg)->has_signal_id();
}
const kuksa_v2_signal_id_t *kuksa_v2_get_value_request_get_signal_id(const kuksa_v2_get_value_request_t *msg) {
    if (msg == nullptr || !unwrap<kuksa_v2_get_value_request_t, v2::GetValueRequest>(msg)->has_signal_id()) {
        return nullptr;
    }
    return wrap<kuksa_v2_signal_id_t>(&unwrap<kuksa_v2_get_value_request_t, v2::GetValueRequest>(msg)->signal_id());
}
void kuksa_v2_get_value_request_set_signal_id(kuksa_v2_get_value_request_t *msg, const kuksa_v2_signal_id_t *signal_id) {
    if (msg == nullptr) {
        return;
    }
    if (signal_id == nullptr) {
        unwrap<kuksa_v2_get_value_request_t, v2::GetValueRequest>(msg)->clear_signal_id();
        return;
    }
    *unwrap<kuksa_v2_get_value_request_t, v2::GetValueRequest>(msg)->mutable_signal_id() =
        *unwrap<kuksa_v2_signal_id_t, v2::SignalID>(signal_id);
}

bool kuksa_v2_get_value_response_has_data_point(const kuksa_v2_get_value_response_t *msg) {
    return msg != nullptr && unwrap<kuksa_v2_get_value_response_t, v2::GetValueResponse>(msg)->has_data_point();
}
const kuksa_v2_datapoint_t *kuksa_v2_get_value_response_get_data_point(const kuksa_v2_get_value_response_t *msg) {
    if (msg == nullptr || !unwrap<kuksa_v2_get_value_response_t, v2::GetValueResponse>(msg)->has_data_point()) {
        return nullptr;
    }
    return wrap<kuksa_v2_datapoint_t>(&unwrap<kuksa_v2_get_value_response_t, v2::GetValueResponse>(msg)->data_point());
}
void kuksa_v2_get_value_response_set_data_point(kuksa_v2_get_value_response_t *msg, const kuksa_v2_datapoint_t *data_point) {
    if (msg == nullptr) {
        return;
    }
    if (data_point == nullptr) {
        unwrap<kuksa_v2_get_value_response_t, v2::GetValueResponse>(msg)->clear_data_point();
        return;
    }
    *unwrap<kuksa_v2_get_value_response_t, v2::GetValueResponse>(msg)->mutable_data_point() =
        *unwrap<kuksa_v2_datapoint_t, v2::Datapoint>(data_point);
}

/* GetValuesRequest / GetValuesResponse */
size_t kuksa_v2_get_values_request_signal_ids_size(const kuksa_v2_get_values_request_t *msg) {
    return msg != nullptr ? static_cast<size_t>(unwrap<kuksa_v2_get_values_request_t, v2::GetValuesRequest>(msg)->signal_ids_size()) : 0;
}
const kuksa_v2_signal_id_t *kuksa_v2_get_values_request_get_signal_id(const kuksa_v2_get_values_request_t *msg, size_t index) {
    if (msg == nullptr) {
        return nullptr;
    }
    const auto *m = unwrap<kuksa_v2_get_values_request_t, v2::GetValuesRequest>(msg);
    if (index >= static_cast<size_t>(m->signal_ids_size())) {
        return nullptr;
    }
    return wrap<kuksa_v2_signal_id_t>(&m->signal_ids(static_cast<int>(index)));
}
void kuksa_v2_get_values_request_add_signal_id(kuksa_v2_get_values_request_t *msg, const kuksa_v2_signal_id_t *signal_id) {
    if (msg != nullptr && signal_id != nullptr) {
        *unwrap<kuksa_v2_get_values_request_t, v2::GetValuesRequest>(msg)->add_signal_ids() =
            *unwrap<kuksa_v2_signal_id_t, v2::SignalID>(signal_id);
    }
}

size_t kuksa_v2_get_values_response_data_points_size(const kuksa_v2_get_values_response_t *msg) {
    return msg != nullptr ? static_cast<size_t>(unwrap<kuksa_v2_get_values_response_t, v2::GetValuesResponse>(msg)->data_points_size()) : 0;
}
const kuksa_v2_datapoint_t *kuksa_v2_get_values_response_get_data_point(const kuksa_v2_get_values_response_t *msg, size_t index) {
    if (msg == nullptr) {
        return nullptr;
    }
    const auto *m = unwrap<kuksa_v2_get_values_response_t, v2::GetValuesResponse>(msg);
    if (index >= static_cast<size_t>(m->data_points_size())) {
        return nullptr;
    }
    return wrap<kuksa_v2_datapoint_t>(&m->data_points(static_cast<int>(index)));
}
void kuksa_v2_get_values_response_add_data_point(kuksa_v2_get_values_response_t *msg, const kuksa_v2_datapoint_t *data_point) {
    if (msg != nullptr) {
        auto *dst = unwrap<kuksa_v2_get_values_response_t, v2::GetValuesResponse>(msg)->add_data_points();
        if (data_point != nullptr) {
            *dst = *unwrap<kuksa_v2_datapoint_t, v2::Datapoint>(data_point);
        }
    }
}

/* SubscribeRequest / SubscribeResponse */
size_t kuksa_v2_subscribe_request_signal_paths_size(const kuksa_v2_subscribe_request_t *msg) {
    return msg != nullptr ? static_cast<size_t>(unwrap<kuksa_v2_subscribe_request_t, v2::SubscribeRequest>(msg)->signal_paths_size()) : 0;
}
const char *kuksa_v2_subscribe_request_get_signal_path(const kuksa_v2_subscribe_request_t *msg, size_t index) {
    if (msg == nullptr) {
        return nullptr;
    }
    const auto *m = unwrap<kuksa_v2_subscribe_request_t, v2::SubscribeRequest>(msg);
    if (index >= static_cast<size_t>(m->signal_paths_size())) {
        return nullptr;
    }
    return m->signal_paths(static_cast<int>(index)).c_str();
}
void kuksa_v2_subscribe_request_add_signal_path(kuksa_v2_subscribe_request_t *msg, const char *path) {
    if (msg != nullptr && path != nullptr) {
        unwrap<kuksa_v2_subscribe_request_t, v2::SubscribeRequest>(msg)->add_signal_paths(path);
    }
}
uint32_t kuksa_v2_subscribe_request_get_buffer_size(const kuksa_v2_subscribe_request_t *msg) {
    return msg != nullptr ? unwrap<kuksa_v2_subscribe_request_t, v2::SubscribeRequest>(msg)->buffer_size() : 0;
}
void kuksa_v2_subscribe_request_set_buffer_size(kuksa_v2_subscribe_request_t *msg, uint32_t buffer_size) {
    if (msg != nullptr) {
        unwrap<kuksa_v2_subscribe_request_t, v2::SubscribeRequest>(msg)->set_buffer_size(buffer_size);
    }
}
bool kuksa_v2_subscribe_request_has_filter(const kuksa_v2_subscribe_request_t *msg) {
    return msg != nullptr && unwrap<kuksa_v2_subscribe_request_t, v2::SubscribeRequest>(msg)->has_filter();
}
const kuksa_v2_filter_t *kuksa_v2_subscribe_request_get_filter(const kuksa_v2_subscribe_request_t *msg) {
    if (msg == nullptr || !unwrap<kuksa_v2_subscribe_request_t, v2::SubscribeRequest>(msg)->has_filter()) {
        return nullptr;
    }
    return wrap<kuksa_v2_filter_t>(&unwrap<kuksa_v2_subscribe_request_t, v2::SubscribeRequest>(msg)->filter());
}
void kuksa_v2_subscribe_request_set_filter(kuksa_v2_subscribe_request_t *msg, const kuksa_v2_filter_t *filter) {
    if (msg == nullptr) {
        return;
    }
    if (filter == nullptr) {
        unwrap<kuksa_v2_subscribe_request_t, v2::SubscribeRequest>(msg)->clear_filter();
        return;
    }
    *unwrap<kuksa_v2_subscribe_request_t, v2::SubscribeRequest>(msg)->mutable_filter() =
        *unwrap<kuksa_v2_filter_t, v2::Filter>(filter);
}

size_t kuksa_v2_subscribe_response_entries_size(const kuksa_v2_subscribe_response_t *msg) {
    return msg != nullptr ? static_cast<size_t>(unwrap<kuksa_v2_subscribe_response_t, v2::SubscribeResponse>(msg)->entries_size()) : 0;
}
const kuksa_v2_datapoint_t *kuksa_v2_subscribe_response_find_entry(const kuksa_v2_subscribe_response_t *msg, const char *path) {
    if (msg == nullptr || path == nullptr) {
        return nullptr;
    }
    const auto &map = unwrap<kuksa_v2_subscribe_response_t, v2::SubscribeResponse>(msg)->entries();
    const auto it = map.find(path);
    return it == map.end() ? nullptr : wrap<kuksa_v2_datapoint_t>(&it->second);
}
void kuksa_v2_subscribe_response_set_entry(kuksa_v2_subscribe_response_t *msg, const char *path, const kuksa_v2_datapoint_t *data_point) {
    if (msg == nullptr || path == nullptr) {
        return;
    }
    auto &dst = (*unwrap<kuksa_v2_subscribe_response_t, v2::SubscribeResponse>(msg)->mutable_entries())[path];
    if (data_point != nullptr) {
        dst = *unwrap<kuksa_v2_datapoint_t, v2::Datapoint>(data_point);
    } else {
        dst.Clear();
    }
}
bool kuksa_v2_subscribe_response_erase_entry(kuksa_v2_subscribe_response_t *msg, const char *path) {
    if (msg == nullptr || path == nullptr) {
        return false;
    }
    return unwrap<kuksa_v2_subscribe_response_t, v2::SubscribeResponse>(msg)->mutable_entries()->erase(path) > 0;
}
void kuksa_v2_subscribe_response_foreach_entry(const kuksa_v2_subscribe_response_t *msg, kuksa_v2_string_datapoint_cb cb, void *user_data) {
    if (msg == nullptr || cb == nullptr) {
        return;
    }
    const auto &map = unwrap<kuksa_v2_subscribe_response_t, v2::SubscribeResponse>(msg)->entries();
    for (const auto &kv : map) {
        if (!cb(kv.first.c_str(), wrap<kuksa_v2_datapoint_t>(&kv.second), user_data)) {
            break;
        }
    }
}

/* SubscribeByIdRequest / SubscribeByIdResponse */
size_t kuksa_v2_subscribe_by_id_request_signal_ids_size(const kuksa_v2_subscribe_by_id_request_t *msg) {
    return msg != nullptr ? static_cast<size_t>(unwrap<kuksa_v2_subscribe_by_id_request_t, v2::SubscribeByIdRequest>(msg)->signal_ids_size()) : 0;
}
const int32_t *kuksa_v2_subscribe_by_id_request_get_signal_ids(const kuksa_v2_subscribe_by_id_request_t *msg, size_t *out_count) {
    if (out_count != nullptr) {
        *out_count = 0;
    }
    if (msg == nullptr) {
        return nullptr;
    }
    const auto &vals = unwrap<kuksa_v2_subscribe_by_id_request_t, v2::SubscribeByIdRequest>(msg)->signal_ids();
    if (out_count != nullptr) {
        *out_count = static_cast<size_t>(vals.size());
    }
    return vals.empty() ? nullptr : vals.data();
}
void kuksa_v2_subscribe_by_id_request_add_signal_id(kuksa_v2_subscribe_by_id_request_t *msg, int32_t id) {
    if (msg != nullptr) {
        unwrap<kuksa_v2_subscribe_by_id_request_t, v2::SubscribeByIdRequest>(msg)->add_signal_ids(id);
    }
}
uint32_t kuksa_v2_subscribe_by_id_request_get_buffer_size(const kuksa_v2_subscribe_by_id_request_t *msg) {
    return msg != nullptr ? unwrap<kuksa_v2_subscribe_by_id_request_t, v2::SubscribeByIdRequest>(msg)->buffer_size() : 0;
}
void kuksa_v2_subscribe_by_id_request_set_buffer_size(kuksa_v2_subscribe_by_id_request_t *msg, uint32_t buffer_size) {
    if (msg != nullptr) {
        unwrap<kuksa_v2_subscribe_by_id_request_t, v2::SubscribeByIdRequest>(msg)->set_buffer_size(buffer_size);
    }
}
bool kuksa_v2_subscribe_by_id_request_has_filter(const kuksa_v2_subscribe_by_id_request_t *msg) {
    return msg != nullptr && unwrap<kuksa_v2_subscribe_by_id_request_t, v2::SubscribeByIdRequest>(msg)->has_filter();
}
const kuksa_v2_filter_t *kuksa_v2_subscribe_by_id_request_get_filter(const kuksa_v2_subscribe_by_id_request_t *msg) {
    if (msg == nullptr || !unwrap<kuksa_v2_subscribe_by_id_request_t, v2::SubscribeByIdRequest>(msg)->has_filter()) {
        return nullptr;
    }
    return wrap<kuksa_v2_filter_t>(&unwrap<kuksa_v2_subscribe_by_id_request_t, v2::SubscribeByIdRequest>(msg)->filter());
}
void kuksa_v2_subscribe_by_id_request_set_filter(kuksa_v2_subscribe_by_id_request_t *msg, const kuksa_v2_filter_t *filter) {
    if (msg == nullptr) {
        return;
    }
    if (filter == nullptr) {
        unwrap<kuksa_v2_subscribe_by_id_request_t, v2::SubscribeByIdRequest>(msg)->clear_filter();
        return;
    }
    *unwrap<kuksa_v2_subscribe_by_id_request_t, v2::SubscribeByIdRequest>(msg)->mutable_filter() =
        *unwrap<kuksa_v2_filter_t, v2::Filter>(filter);
}

size_t kuksa_v2_subscribe_by_id_response_entries_size(const kuksa_v2_subscribe_by_id_response_t *msg) {
    return msg != nullptr ? static_cast<size_t>(unwrap<kuksa_v2_subscribe_by_id_response_t, v2::SubscribeByIdResponse>(msg)->entries_size()) : 0;
}
const kuksa_v2_datapoint_t *kuksa_v2_subscribe_by_id_response_find_entry(const kuksa_v2_subscribe_by_id_response_t *msg, int32_t id) {
    if (msg == nullptr) {
        return nullptr;
    }
    const auto &map = unwrap<kuksa_v2_subscribe_by_id_response_t, v2::SubscribeByIdResponse>(msg)->entries();
    const auto it = map.find(id);
    return it == map.end() ? nullptr : wrap<kuksa_v2_datapoint_t>(&it->second);
}
void kuksa_v2_subscribe_by_id_response_set_entry(kuksa_v2_subscribe_by_id_response_t *msg, int32_t id, const kuksa_v2_datapoint_t *data_point) {
    if (msg == nullptr) {
        return;
    }
    auto &dst = (*unwrap<kuksa_v2_subscribe_by_id_response_t, v2::SubscribeByIdResponse>(msg)->mutable_entries())[id];
    if (data_point != nullptr) {
        dst = *unwrap<kuksa_v2_datapoint_t, v2::Datapoint>(data_point);
    } else {
        dst.Clear();
    }
}
bool kuksa_v2_subscribe_by_id_response_erase_entry(kuksa_v2_subscribe_by_id_response_t *msg, int32_t id) {
    if (msg == nullptr) {
        return false;
    }
    return unwrap<kuksa_v2_subscribe_by_id_response_t, v2::SubscribeByIdResponse>(msg)->mutable_entries()->erase(id) > 0;
}
void kuksa_v2_subscribe_by_id_response_foreach_entry(const kuksa_v2_subscribe_by_id_response_t *msg, kuksa_v2_int32_datapoint_cb cb, void *user_data) {
    if (msg == nullptr || cb == nullptr) {
        return;
    }
    const auto &map = unwrap<kuksa_v2_subscribe_by_id_response_t, v2::SubscribeByIdResponse>(msg)->entries();
    for (const auto &kv : map) {
        if (!cb(kv.first, wrap<kuksa_v2_datapoint_t>(&kv.second), user_data)) {
            break;
        }
    }
}

/* ActuateRequest */
bool kuksa_v2_actuate_request_has_signal_id(const kuksa_v2_actuate_request_t *msg) {
    return msg != nullptr && unwrap<kuksa_v2_actuate_request_t, v2::ActuateRequest>(msg)->has_signal_id();
}
const kuksa_v2_signal_id_t *kuksa_v2_actuate_request_get_signal_id(const kuksa_v2_actuate_request_t *msg) {
    if (msg == nullptr || !unwrap<kuksa_v2_actuate_request_t, v2::ActuateRequest>(msg)->has_signal_id()) {
        return nullptr;
    }
    return wrap<kuksa_v2_signal_id_t>(&unwrap<kuksa_v2_actuate_request_t, v2::ActuateRequest>(msg)->signal_id());
}
void kuksa_v2_actuate_request_set_signal_id(kuksa_v2_actuate_request_t *msg, const kuksa_v2_signal_id_t *signal_id) {
    if (msg == nullptr) {
        return;
    }
    if (signal_id == nullptr) {
        unwrap<kuksa_v2_actuate_request_t, v2::ActuateRequest>(msg)->clear_signal_id();
        return;
    }
    *unwrap<kuksa_v2_actuate_request_t, v2::ActuateRequest>(msg)->mutable_signal_id() =
        *unwrap<kuksa_v2_signal_id_t, v2::SignalID>(signal_id);
}
bool kuksa_v2_actuate_request_has_value(const kuksa_v2_actuate_request_t *msg) {
    return msg != nullptr && unwrap<kuksa_v2_actuate_request_t, v2::ActuateRequest>(msg)->has_value();
}
const kuksa_v2_value_t *kuksa_v2_actuate_request_get_value(const kuksa_v2_actuate_request_t *msg) {
    if (msg == nullptr || !unwrap<kuksa_v2_actuate_request_t, v2::ActuateRequest>(msg)->has_value()) {
        return nullptr;
    }
    return wrap<kuksa_v2_value_t>(&unwrap<kuksa_v2_actuate_request_t, v2::ActuateRequest>(msg)->value());
}
void kuksa_v2_actuate_request_set_value(kuksa_v2_actuate_request_t *msg, const kuksa_v2_value_t *value) {
    if (msg == nullptr) {
        return;
    }
    if (value == nullptr) {
        unwrap<kuksa_v2_actuate_request_t, v2::ActuateRequest>(msg)->clear_value();
        return;
    }
    *unwrap<kuksa_v2_actuate_request_t, v2::ActuateRequest>(msg)->mutable_value() =
        *unwrap<kuksa_v2_value_t, v2::Value>(value);
}

/* BatchActuateRequest */
size_t kuksa_v2_batch_actuate_request_actuate_requests_size(const kuksa_v2_batch_actuate_request_t *msg) {
    return msg != nullptr ? static_cast<size_t>(unwrap<kuksa_v2_batch_actuate_request_t, v2::BatchActuateRequest>(msg)->actuate_requests_size()) : 0;
}
const kuksa_v2_actuate_request_t *kuksa_v2_batch_actuate_request_get_actuate_request(const kuksa_v2_batch_actuate_request_t *msg, size_t index) {
    if (msg == nullptr) {
        return nullptr;
    }
    const auto *m = unwrap<kuksa_v2_batch_actuate_request_t, v2::BatchActuateRequest>(msg);
    if (index >= static_cast<size_t>(m->actuate_requests_size())) {
        return nullptr;
    }
    return wrap<kuksa_v2_actuate_request_t>(&m->actuate_requests(static_cast<int>(index)));
}
void kuksa_v2_batch_actuate_request_add_actuate_request(kuksa_v2_batch_actuate_request_t *msg, const kuksa_v2_actuate_request_t *req) {
    if (msg != nullptr && req != nullptr) {
        *unwrap<kuksa_v2_batch_actuate_request_t, v2::BatchActuateRequest>(msg)->add_actuate_requests() =
            *unwrap<kuksa_v2_actuate_request_t, v2::ActuateRequest>(req);
    }
}

/* ListMetadataRequest / ListMetadataResponse */
const char *kuksa_v2_list_metadata_request_get_root(const kuksa_v2_list_metadata_request_t *msg) {
    return msg != nullptr ? unwrap<kuksa_v2_list_metadata_request_t, v2::ListMetadataRequest>(msg)->root().c_str() : "";
}
void kuksa_v2_list_metadata_request_set_root(kuksa_v2_list_metadata_request_t *msg, const char *root) {
    if (msg != nullptr) {
        unwrap<kuksa_v2_list_metadata_request_t, v2::ListMetadataRequest>(msg)->set_root(root != nullptr ? root : "");
    }
}
const char *kuksa_v2_list_metadata_request_get_filter(const kuksa_v2_list_metadata_request_t *msg) {
    return msg != nullptr ? unwrap<kuksa_v2_list_metadata_request_t, v2::ListMetadataRequest>(msg)->filter().c_str() : "";
}
void kuksa_v2_list_metadata_request_set_filter(kuksa_v2_list_metadata_request_t *msg, const char *filter) {
    if (msg != nullptr) {
        unwrap<kuksa_v2_list_metadata_request_t, v2::ListMetadataRequest>(msg)->set_filter(filter != nullptr ? filter : "");
    }
}

size_t kuksa_v2_list_metadata_response_metadata_size(const kuksa_v2_list_metadata_response_t *msg) {
    return msg != nullptr ? static_cast<size_t>(unwrap<kuksa_v2_list_metadata_response_t, v2::ListMetadataResponse>(msg)->metadata_size()) : 0;
}
const kuksa_v2_metadata_t *kuksa_v2_list_metadata_response_get_metadata(const kuksa_v2_list_metadata_response_t *msg, size_t index) {
    if (msg == nullptr) {
        return nullptr;
    }
    const auto *m = unwrap<kuksa_v2_list_metadata_response_t, v2::ListMetadataResponse>(msg);
    if (index >= static_cast<size_t>(m->metadata_size())) {
        return nullptr;
    }
    return wrap<kuksa_v2_metadata_t>(&m->metadata(static_cast<int>(index)));
}
void kuksa_v2_list_metadata_response_add_metadata(kuksa_v2_list_metadata_response_t *msg, const kuksa_v2_metadata_t *metadata) {
    if (msg != nullptr && metadata != nullptr) {
        *unwrap<kuksa_v2_list_metadata_response_t, v2::ListMetadataResponse>(msg)->add_metadata() =
            *unwrap<kuksa_v2_metadata_t, v2::Metadata>(metadata);
    }
}

/* PublishValueRequest */
bool kuksa_v2_publish_value_request_has_signal_id(const kuksa_v2_publish_value_request_t *msg) {
    return msg != nullptr && unwrap<kuksa_v2_publish_value_request_t, v2::PublishValueRequest>(msg)->has_signal_id();
}
const kuksa_v2_signal_id_t *kuksa_v2_publish_value_request_get_signal_id(const kuksa_v2_publish_value_request_t *msg) {
    if (msg == nullptr || !unwrap<kuksa_v2_publish_value_request_t, v2::PublishValueRequest>(msg)->has_signal_id()) {
        return nullptr;
    }
    return wrap<kuksa_v2_signal_id_t>(&unwrap<kuksa_v2_publish_value_request_t, v2::PublishValueRequest>(msg)->signal_id());
}
void kuksa_v2_publish_value_request_set_signal_id(kuksa_v2_publish_value_request_t *msg, const kuksa_v2_signal_id_t *signal_id) {
    if (msg == nullptr) {
        return;
    }
    if (signal_id == nullptr) {
        unwrap<kuksa_v2_publish_value_request_t, v2::PublishValueRequest>(msg)->clear_signal_id();
        return;
    }
    *unwrap<kuksa_v2_publish_value_request_t, v2::PublishValueRequest>(msg)->mutable_signal_id() =
        *unwrap<kuksa_v2_signal_id_t, v2::SignalID>(signal_id);
}
bool kuksa_v2_publish_value_request_has_data_point(const kuksa_v2_publish_value_request_t *msg) {
    return msg != nullptr && unwrap<kuksa_v2_publish_value_request_t, v2::PublishValueRequest>(msg)->has_data_point();
}
const kuksa_v2_datapoint_t *kuksa_v2_publish_value_request_get_data_point(const kuksa_v2_publish_value_request_t *msg) {
    if (msg == nullptr || !unwrap<kuksa_v2_publish_value_request_t, v2::PublishValueRequest>(msg)->has_data_point()) {
        return nullptr;
    }
    return wrap<kuksa_v2_datapoint_t>(&unwrap<kuksa_v2_publish_value_request_t, v2::PublishValueRequest>(msg)->data_point());
}
void kuksa_v2_publish_value_request_set_data_point(kuksa_v2_publish_value_request_t *msg, const kuksa_v2_datapoint_t *data_point) {
    if (msg == nullptr) {
        return;
    }
    if (data_point == nullptr) {
        unwrap<kuksa_v2_publish_value_request_t, v2::PublishValueRequest>(msg)->clear_data_point();
        return;
    }
    *unwrap<kuksa_v2_publish_value_request_t, v2::PublishValueRequest>(msg)->mutable_data_point() =
        *unwrap<kuksa_v2_datapoint_t, v2::Datapoint>(data_point);
}

/* PublishValuesRequest / PublishValuesResponse */
uint32_t kuksa_v2_publish_values_request_get_request_id(const kuksa_v2_publish_values_request_t *msg) {
    return msg != nullptr ? unwrap<kuksa_v2_publish_values_request_t, v2::PublishValuesRequest>(msg)->request_id() : 0;
}
void kuksa_v2_publish_values_request_set_request_id(kuksa_v2_publish_values_request_t *msg, uint32_t request_id) {
    if (msg != nullptr) {
        unwrap<kuksa_v2_publish_values_request_t, v2::PublishValuesRequest>(msg)->set_request_id(request_id);
    }
}
size_t kuksa_v2_publish_values_request_data_points_size(const kuksa_v2_publish_values_request_t *msg) {
    return msg != nullptr ? static_cast<size_t>(unwrap<kuksa_v2_publish_values_request_t, v2::PublishValuesRequest>(msg)->data_points_size()) : 0;
}
const kuksa_v2_datapoint_t *kuksa_v2_publish_values_request_find_data_point(const kuksa_v2_publish_values_request_t *msg, int32_t id) {
    if (msg == nullptr) {
        return nullptr;
    }
    const auto &map = unwrap<kuksa_v2_publish_values_request_t, v2::PublishValuesRequest>(msg)->data_points();
    const auto it = map.find(id);
    return it == map.end() ? nullptr : wrap<kuksa_v2_datapoint_t>(&it->second);
}
void kuksa_v2_publish_values_request_set_data_point(kuksa_v2_publish_values_request_t *msg, int32_t id, const kuksa_v2_datapoint_t *data_point) {
    if (msg == nullptr) {
        return;
    }
    auto &dst = (*unwrap<kuksa_v2_publish_values_request_t, v2::PublishValuesRequest>(msg)->mutable_data_points())[id];
    if (data_point != nullptr) {
        dst = *unwrap<kuksa_v2_datapoint_t, v2::Datapoint>(data_point);
    } else {
        dst.Clear();
    }
}
bool kuksa_v2_publish_values_request_erase_data_point(kuksa_v2_publish_values_request_t *msg, int32_t id) {
    if (msg == nullptr) {
        return false;
    }
    return unwrap<kuksa_v2_publish_values_request_t, v2::PublishValuesRequest>(msg)->mutable_data_points()->erase(id) > 0;
}
void kuksa_v2_publish_values_request_foreach_data_point(const kuksa_v2_publish_values_request_t *msg, kuksa_v2_int32_datapoint_cb cb, void *user_data) {
    if (msg == nullptr || cb == nullptr) {
        return;
    }
    const auto &map = unwrap<kuksa_v2_publish_values_request_t, v2::PublishValuesRequest>(msg)->data_points();
    for (const auto &kv : map) {
        if (!cb(kv.first, wrap<kuksa_v2_datapoint_t>(&kv.second), user_data)) {
            break;
        }
    }
}

uint32_t kuksa_v2_publish_values_response_get_request_id(const kuksa_v2_publish_values_response_t *msg) {
    return msg != nullptr ? unwrap<kuksa_v2_publish_values_response_t, v2::PublishValuesResponse>(msg)->request_id() : 0;
}
void kuksa_v2_publish_values_response_set_request_id(kuksa_v2_publish_values_response_t *msg, uint32_t request_id) {
    if (msg != nullptr) {
        unwrap<kuksa_v2_publish_values_response_t, v2::PublishValuesResponse>(msg)->set_request_id(request_id);
    }
}
size_t kuksa_v2_publish_values_response_status_size(const kuksa_v2_publish_values_response_t *msg) {
    return msg != nullptr ? static_cast<size_t>(unwrap<kuksa_v2_publish_values_response_t, v2::PublishValuesResponse>(msg)->status_size()) : 0;
}
const kuksa_v2_error_t *kuksa_v2_publish_values_response_find_status(const kuksa_v2_publish_values_response_t *msg, int32_t id) {
    if (msg == nullptr) {
        return nullptr;
    }
    const auto &map = unwrap<kuksa_v2_publish_values_response_t, v2::PublishValuesResponse>(msg)->status();
    const auto it = map.find(id);
    return it == map.end() ? nullptr : wrap<kuksa_v2_error_t>(&it->second);
}
void kuksa_v2_publish_values_response_set_status(kuksa_v2_publish_values_response_t *msg, int32_t id, const kuksa_v2_error_t *error) {
    if (msg == nullptr) {
        return;
    }
    auto &dst = (*unwrap<kuksa_v2_publish_values_response_t, v2::PublishValuesResponse>(msg)->mutable_status())[id];
    if (error != nullptr) {
        dst = *unwrap<kuksa_v2_error_t, v2::Error>(error);
    } else {
        dst.Clear();
    }
}
bool kuksa_v2_publish_values_response_erase_status(kuksa_v2_publish_values_response_t *msg, int32_t id) {
    if (msg == nullptr) {
        return false;
    }
    return unwrap<kuksa_v2_publish_values_response_t, v2::PublishValuesResponse>(msg)->mutable_status()->erase(id) > 0;
}
void kuksa_v2_publish_values_response_foreach_status(const kuksa_v2_publish_values_response_t *msg, kuksa_v2_int32_error_cb cb, void *user_data) {
    if (msg == nullptr || cb == nullptr) {
        return;
    }
    const auto &map = unwrap<kuksa_v2_publish_values_response_t, v2::PublishValuesResponse>(msg)->status();
    for (const auto &kv : map) {
        if (!cb(kv.first, wrap<kuksa_v2_error_t>(&kv.second), user_data)) {
            break;
        }
    }
}

/* ProvideActuationRequest */
size_t kuksa_v2_provide_actuation_request_actuator_identifiers_size(const kuksa_v2_provide_actuation_request_t *msg) {
    return msg != nullptr ? static_cast<size_t>(unwrap<kuksa_v2_provide_actuation_request_t, v2::ProvideActuationRequest>(msg)->actuator_identifiers_size()) : 0;
}
const kuksa_v2_signal_id_t *kuksa_v2_provide_actuation_request_get_actuator_identifier(const kuksa_v2_provide_actuation_request_t *msg, size_t index) {
    if (msg == nullptr) {
        return nullptr;
    }
    const auto *m = unwrap<kuksa_v2_provide_actuation_request_t, v2::ProvideActuationRequest>(msg);
    if (index >= static_cast<size_t>(m->actuator_identifiers_size())) {
        return nullptr;
    }
    return wrap<kuksa_v2_signal_id_t>(&m->actuator_identifiers(static_cast<int>(index)));
}
void kuksa_v2_provide_actuation_request_add_actuator_identifier(kuksa_v2_provide_actuation_request_t *msg, const kuksa_v2_signal_id_t *signal_id) {
    if (msg != nullptr && signal_id != nullptr) {
        *unwrap<kuksa_v2_provide_actuation_request_t, v2::ProvideActuationRequest>(msg)->add_actuator_identifiers() =
            *unwrap<kuksa_v2_signal_id_t, v2::SignalID>(signal_id);
    }
}

/* ProvideSignalRequest */
size_t kuksa_v2_provide_signal_request_signals_sample_intervals_size(const kuksa_v2_provide_signal_request_t *msg) {
    return msg != nullptr ? static_cast<size_t>(unwrap<kuksa_v2_provide_signal_request_t, v2::ProvideSignalRequest>(msg)->signals_sample_intervals_size()) : 0;
}
const kuksa_v2_sample_interval_t *kuksa_v2_provide_signal_request_find_sample_interval(const kuksa_v2_provide_signal_request_t *msg, int32_t id) {
    if (msg == nullptr) {
        return nullptr;
    }
    const auto &map = unwrap<kuksa_v2_provide_signal_request_t, v2::ProvideSignalRequest>(msg)->signals_sample_intervals();
    const auto it = map.find(id);
    return it == map.end() ? nullptr : wrap<kuksa_v2_sample_interval_t>(&it->second);
}
void kuksa_v2_provide_signal_request_set_sample_interval(kuksa_v2_provide_signal_request_t *msg, int32_t id, const kuksa_v2_sample_interval_t *interval) {
    if (msg == nullptr) {
        return;
    }
    auto &dst = (*unwrap<kuksa_v2_provide_signal_request_t, v2::ProvideSignalRequest>(msg)->mutable_signals_sample_intervals())[id];
    if (interval != nullptr) {
        dst = *unwrap<kuksa_v2_sample_interval_t, v2::SampleInterval>(interval);
    } else {
        dst.Clear();
    }
}
bool kuksa_v2_provide_signal_request_erase_sample_interval(kuksa_v2_provide_signal_request_t *msg, int32_t id) {
    if (msg == nullptr) {
        return false;
    }
    return unwrap<kuksa_v2_provide_signal_request_t, v2::ProvideSignalRequest>(msg)->mutable_signals_sample_intervals()->erase(id) > 0;
}
void kuksa_v2_provide_signal_request_foreach_sample_interval(const kuksa_v2_provide_signal_request_t *msg, kuksa_v2_int32_sample_interval_cb cb, void *user_data) {
    if (msg == nullptr || cb == nullptr) {
        return;
    }
    const auto &map = unwrap<kuksa_v2_provide_signal_request_t, v2::ProvideSignalRequest>(msg)->signals_sample_intervals();
    for (const auto &kv : map) {
        if (!cb(kv.first, wrap<kuksa_v2_sample_interval_t>(&kv.second), user_data)) {
            break;
        }
    }
}

/* BatchActuateStreamRequest / BatchActuateStreamResponse */
size_t kuksa_v2_batch_actuate_stream_request_actuate_requests_size(const kuksa_v2_batch_actuate_stream_request_t *msg) {
    return msg != nullptr ? static_cast<size_t>(unwrap<kuksa_v2_batch_actuate_stream_request_t, v2::BatchActuateStreamRequest>(msg)->actuate_requests_size()) : 0;
}
const kuksa_v2_actuate_request_t *kuksa_v2_batch_actuate_stream_request_get_actuate_request(const kuksa_v2_batch_actuate_stream_request_t *msg, size_t index) {
    if (msg == nullptr) {
        return nullptr;
    }
    const auto *m = unwrap<kuksa_v2_batch_actuate_stream_request_t, v2::BatchActuateStreamRequest>(msg);
    if (index >= static_cast<size_t>(m->actuate_requests_size())) {
        return nullptr;
    }
    return wrap<kuksa_v2_actuate_request_t>(&m->actuate_requests(static_cast<int>(index)));
}
void kuksa_v2_batch_actuate_stream_request_add_actuate_request(kuksa_v2_batch_actuate_stream_request_t *msg, const kuksa_v2_actuate_request_t *req) {
    if (msg != nullptr && req != nullptr) {
        *unwrap<kuksa_v2_batch_actuate_stream_request_t, v2::BatchActuateStreamRequest>(msg)->add_actuate_requests() =
            *unwrap<kuksa_v2_actuate_request_t, v2::ActuateRequest>(req);
    }
}

bool kuksa_v2_batch_actuate_stream_response_has_signal_id(const kuksa_v2_batch_actuate_stream_response_t *msg) {
    return msg != nullptr && unwrap<kuksa_v2_batch_actuate_stream_response_t, v2::BatchActuateStreamResponse>(msg)->has_signal_id();
}
const kuksa_v2_signal_id_t *kuksa_v2_batch_actuate_stream_response_get_signal_id(const kuksa_v2_batch_actuate_stream_response_t *msg) {
    if (msg == nullptr || !unwrap<kuksa_v2_batch_actuate_stream_response_t, v2::BatchActuateStreamResponse>(msg)->has_signal_id()) {
        return nullptr;
    }
    return wrap<kuksa_v2_signal_id_t>(&unwrap<kuksa_v2_batch_actuate_stream_response_t, v2::BatchActuateStreamResponse>(msg)->signal_id());
}
void kuksa_v2_batch_actuate_stream_response_set_signal_id(kuksa_v2_batch_actuate_stream_response_t *msg, const kuksa_v2_signal_id_t *signal_id) {
    if (msg == nullptr) {
        return;
    }
    if (signal_id == nullptr) {
        unwrap<kuksa_v2_batch_actuate_stream_response_t, v2::BatchActuateStreamResponse>(msg)->clear_signal_id();
        return;
    }
    *unwrap<kuksa_v2_batch_actuate_stream_response_t, v2::BatchActuateStreamResponse>(msg)->mutable_signal_id() =
        *unwrap<kuksa_v2_signal_id_t, v2::SignalID>(signal_id);
}
bool kuksa_v2_batch_actuate_stream_response_has_error(const kuksa_v2_batch_actuate_stream_response_t *msg) {
    return msg != nullptr && unwrap<kuksa_v2_batch_actuate_stream_response_t, v2::BatchActuateStreamResponse>(msg)->has_error();
}
const kuksa_v2_error_t *kuksa_v2_batch_actuate_stream_response_get_error(const kuksa_v2_batch_actuate_stream_response_t *msg) {
    if (msg == nullptr || !unwrap<kuksa_v2_batch_actuate_stream_response_t, v2::BatchActuateStreamResponse>(msg)->has_error()) {
        return nullptr;
    }
    return wrap<kuksa_v2_error_t>(&unwrap<kuksa_v2_batch_actuate_stream_response_t, v2::BatchActuateStreamResponse>(msg)->error());
}
void kuksa_v2_batch_actuate_stream_response_set_error(kuksa_v2_batch_actuate_stream_response_t *msg, const kuksa_v2_error_t *error) {
    if (msg == nullptr) {
        return;
    }
    if (error == nullptr) {
        unwrap<kuksa_v2_batch_actuate_stream_response_t, v2::BatchActuateStreamResponse>(msg)->clear_error();
        return;
    }
    *unwrap<kuksa_v2_batch_actuate_stream_response_t, v2::BatchActuateStreamResponse>(msg)->mutable_error() =
        *unwrap<kuksa_v2_error_t, v2::Error>(error);
}

/* UpdateFilterRequest / UpdateFilterResponse */
uint32_t kuksa_v2_update_filter_request_get_request_id(const kuksa_v2_update_filter_request_t *msg) {
    return msg != nullptr ? unwrap<kuksa_v2_update_filter_request_t, v2::UpdateFilterRequest>(msg)->request_id() : 0;
}
void kuksa_v2_update_filter_request_set_request_id(kuksa_v2_update_filter_request_t *msg, uint32_t request_id) {
    if (msg != nullptr) {
        unwrap<kuksa_v2_update_filter_request_t, v2::UpdateFilterRequest>(msg)->set_request_id(request_id);
    }
}
size_t kuksa_v2_update_filter_request_filters_update_size(const kuksa_v2_update_filter_request_t *msg) {
    return msg != nullptr ? static_cast<size_t>(unwrap<kuksa_v2_update_filter_request_t, v2::UpdateFilterRequest>(msg)->filters_update_size()) : 0;
}
const kuksa_v2_filter_t *kuksa_v2_update_filter_request_find_filter(const kuksa_v2_update_filter_request_t *msg, int32_t id) {
    if (msg == nullptr) {
        return nullptr;
    }
    const auto &map = unwrap<kuksa_v2_update_filter_request_t, v2::UpdateFilterRequest>(msg)->filters_update();
    const auto it = map.find(id);
    return it == map.end() ? nullptr : wrap<kuksa_v2_filter_t>(&it->second);
}
void kuksa_v2_update_filter_request_set_filter(kuksa_v2_update_filter_request_t *msg, int32_t id, const kuksa_v2_filter_t *filter) {
    if (msg == nullptr) {
        return;
    }
    auto &dst = (*unwrap<kuksa_v2_update_filter_request_t, v2::UpdateFilterRequest>(msg)->mutable_filters_update())[id];
    if (filter != nullptr) {
        dst = *unwrap<kuksa_v2_filter_t, v2::Filter>(filter);
    } else {
        dst.Clear();
    }
}
bool kuksa_v2_update_filter_request_erase_filter(kuksa_v2_update_filter_request_t *msg, int32_t id) {
    if (msg == nullptr) {
        return false;
    }
    return unwrap<kuksa_v2_update_filter_request_t, v2::UpdateFilterRequest>(msg)->mutable_filters_update()->erase(id) > 0;
}
void kuksa_v2_update_filter_request_foreach_filter(const kuksa_v2_update_filter_request_t *msg, kuksa_v2_int32_filter_cb cb, void *user_data) {
    if (msg == nullptr || cb == nullptr) {
        return;
    }
    const auto &map = unwrap<kuksa_v2_update_filter_request_t, v2::UpdateFilterRequest>(msg)->filters_update();
    for (const auto &kv : map) {
        if (!cb(kv.first, wrap<kuksa_v2_filter_t>(&kv.second), user_data)) {
            break;
        }
    }
}

uint32_t kuksa_v2_update_filter_response_get_request_id(const kuksa_v2_update_filter_response_t *msg) {
    return msg != nullptr ? unwrap<kuksa_v2_update_filter_response_t, v2::UpdateFilterResponse>(msg)->request_id() : 0;
}
void kuksa_v2_update_filter_response_set_request_id(kuksa_v2_update_filter_response_t *msg, uint32_t request_id) {
    if (msg != nullptr) {
        unwrap<kuksa_v2_update_filter_response_t, v2::UpdateFilterResponse>(msg)->set_request_id(request_id);
    }
}
kuksa_v2_filter_error_t kuksa_v2_update_filter_response_get_filter_error(const kuksa_v2_update_filter_response_t *msg) {
    return msg != nullptr
        ? static_cast<kuksa_v2_filter_error_t>(unwrap<kuksa_v2_update_filter_response_t, v2::UpdateFilterResponse>(msg)->filter_error())
        : KUKSA_V2_FILTER_ERROR_CODE_UNSPECIFIED;
}
void kuksa_v2_update_filter_response_set_filter_error(kuksa_v2_update_filter_response_t *msg, kuksa_v2_filter_error_t error) {
    if (msg != nullptr) {
        unwrap<kuksa_v2_update_filter_response_t, v2::UpdateFilterResponse>(msg)->set_filter_error(static_cast<v2::FilterError>(error));
    }
}

/* ProviderErrorIndication */
kuksa_v2_provider_error_t kuksa_v2_provider_error_indication_get_provider_error(const kuksa_v2_provider_error_indication_t *msg) {
    return msg != nullptr
        ? static_cast<kuksa_v2_provider_error_t>(unwrap<kuksa_v2_provider_error_indication_t, v2::ProviderErrorIndication>(msg)->provider_error())
        : KUKSA_V2_PROVIDER_ERROR_CODE_UNSPECIFIED;
}
void kuksa_v2_provider_error_indication_set_provider_error(kuksa_v2_provider_error_indication_t *msg, kuksa_v2_provider_error_t error) {
    if (msg != nullptr) {
        unwrap<kuksa_v2_provider_error_indication_t, v2::ProviderErrorIndication>(msg)->set_provider_error(static_cast<v2::ProviderError>(error));
    }
}

/* GetProviderValueRequest / GetProviderValueResponse */
uint32_t kuksa_v2_get_provider_value_request_get_request_id(const kuksa_v2_get_provider_value_request_t *msg) {
    return msg != nullptr ? unwrap<kuksa_v2_get_provider_value_request_t, v2::GetProviderValueRequest>(msg)->request_id() : 0;
}
void kuksa_v2_get_provider_value_request_set_request_id(kuksa_v2_get_provider_value_request_t *msg, uint32_t request_id) {
    if (msg != nullptr) {
        unwrap<kuksa_v2_get_provider_value_request_t, v2::GetProviderValueRequest>(msg)->set_request_id(request_id);
    }
}
size_t kuksa_v2_get_provider_value_request_signal_ids_size(const kuksa_v2_get_provider_value_request_t *msg) {
    return msg != nullptr ? static_cast<size_t>(unwrap<kuksa_v2_get_provider_value_request_t, v2::GetProviderValueRequest>(msg)->signal_ids_size()) : 0;
}
const int32_t *kuksa_v2_get_provider_value_request_get_signal_ids(const kuksa_v2_get_provider_value_request_t *msg, size_t *out_count) {
    if (out_count != nullptr) {
        *out_count = 0;
    }
    if (msg == nullptr) {
        return nullptr;
    }
    const auto &vals = unwrap<kuksa_v2_get_provider_value_request_t, v2::GetProviderValueRequest>(msg)->signal_ids();
    if (out_count != nullptr) {
        *out_count = static_cast<size_t>(vals.size());
    }
    return vals.empty() ? nullptr : vals.data();
}
void kuksa_v2_get_provider_value_request_add_signal_id(kuksa_v2_get_provider_value_request_t *msg, int32_t id) {
    if (msg != nullptr) {
        unwrap<kuksa_v2_get_provider_value_request_t, v2::GetProviderValueRequest>(msg)->add_signal_ids(id);
    }
}

uint32_t kuksa_v2_get_provider_value_response_get_request_id(const kuksa_v2_get_provider_value_response_t *msg) {
    return msg != nullptr ? unwrap<kuksa_v2_get_provider_value_response_t, v2::GetProviderValueResponse>(msg)->request_id() : 0;
}
void kuksa_v2_get_provider_value_response_set_request_id(kuksa_v2_get_provider_value_response_t *msg, uint32_t request_id) {
    if (msg != nullptr) {
        unwrap<kuksa_v2_get_provider_value_response_t, v2::GetProviderValueResponse>(msg)->set_request_id(request_id);
    }
}
size_t kuksa_v2_get_provider_value_response_entries_size(const kuksa_v2_get_provider_value_response_t *msg) {
    return msg != nullptr ? static_cast<size_t>(unwrap<kuksa_v2_get_provider_value_response_t, v2::GetProviderValueResponse>(msg)->entries_size()) : 0;
}
const kuksa_v2_datapoint_t *kuksa_v2_get_provider_value_response_find_entry(const kuksa_v2_get_provider_value_response_t *msg, int32_t id) {
    if (msg == nullptr) {
        return nullptr;
    }
    const auto &map = unwrap<kuksa_v2_get_provider_value_response_t, v2::GetProviderValueResponse>(msg)->entries();
    const auto it = map.find(id);
    return it == map.end() ? nullptr : wrap<kuksa_v2_datapoint_t>(&it->second);
}
void kuksa_v2_get_provider_value_response_set_entry(kuksa_v2_get_provider_value_response_t *msg, int32_t id, const kuksa_v2_datapoint_t *data_point) {
    if (msg == nullptr) {
        return;
    }
    auto &dst = (*unwrap<kuksa_v2_get_provider_value_response_t, v2::GetProviderValueResponse>(msg)->mutable_entries())[id];
    if (data_point != nullptr) {
        dst = *unwrap<kuksa_v2_datapoint_t, v2::Datapoint>(data_point);
    } else {
        dst.Clear();
    }
}
bool kuksa_v2_get_provider_value_response_erase_entry(kuksa_v2_get_provider_value_response_t *msg, int32_t id) {
    if (msg == nullptr) {
        return false;
    }
    return unwrap<kuksa_v2_get_provider_value_response_t, v2::GetProviderValueResponse>(msg)->mutable_entries()->erase(id) > 0;
}
void kuksa_v2_get_provider_value_response_foreach_entry(const kuksa_v2_get_provider_value_response_t *msg, kuksa_v2_int32_datapoint_cb cb, void *user_data) {
    if (msg == nullptr || cb == nullptr) {
        return;
    }
    const auto &map = unwrap<kuksa_v2_get_provider_value_response_t, v2::GetProviderValueResponse>(msg)->entries();
    for (const auto &kv : map) {
        if (!cb(kv.first, wrap<kuksa_v2_datapoint_t>(&kv.second), user_data)) {
            break;
        }
    }
}

/* OpenProviderStreamRequest */
kuksa_v2_provider_stream_request_case_t kuksa_v2_open_provider_stream_request_get_case(const kuksa_v2_open_provider_stream_request_t *msg) {
    return msg != nullptr
        ? static_cast<kuksa_v2_provider_stream_request_case_t>(unwrap<kuksa_v2_open_provider_stream_request_t, v2::OpenProviderStreamRequest>(msg)->action_case())
        : KUKSA_V2_PROVIDER_REQ_NOT_SET;
}

#define KUKSA_V2_DEFINE_PROVIDER_ONEOF(msg_c, msg_cpp, field, field_c, field_cpp) \
    const field_c##_t *msg_c##_get_##field(const msg_c##_t *msg) { \
        if (msg == nullptr || !unwrap<msg_c##_t, v2::msg_cpp>(msg)->has_##field()) { \
            return nullptr; \
        } \
        return wrap<field_c##_t>(&unwrap<msg_c##_t, v2::msg_cpp>(msg)->field()); \
    } \
    void msg_c##_set_##field(msg_c##_t *msg, const field_c##_t *val) { \
        if (msg == nullptr) { \
            return; \
        } \
        if (val == nullptr) { \
            unwrap<msg_c##_t, v2::msg_cpp>(msg)->clear_##field(); \
            return; \
        } \
        *unwrap<msg_c##_t, v2::msg_cpp>(msg)->mutable_##field() = *unwrap<field_c##_t, v2::field_cpp>(val); \
    }

KUKSA_V2_DEFINE_PROVIDER_ONEOF(kuksa_v2_open_provider_stream_request, OpenProviderStreamRequest, provide_actuation_request, kuksa_v2_provide_actuation_request, ProvideActuationRequest)
KUKSA_V2_DEFINE_PROVIDER_ONEOF(kuksa_v2_open_provider_stream_request, OpenProviderStreamRequest, publish_values_request, kuksa_v2_publish_values_request, PublishValuesRequest)
KUKSA_V2_DEFINE_PROVIDER_ONEOF(kuksa_v2_open_provider_stream_request, OpenProviderStreamRequest, batch_actuate_stream_response, kuksa_v2_batch_actuate_stream_response, BatchActuateStreamResponse)
KUKSA_V2_DEFINE_PROVIDER_ONEOF(kuksa_v2_open_provider_stream_request, OpenProviderStreamRequest, provide_signal_request, kuksa_v2_provide_signal_request, ProvideSignalRequest)
KUKSA_V2_DEFINE_PROVIDER_ONEOF(kuksa_v2_open_provider_stream_request, OpenProviderStreamRequest, update_filter_response, kuksa_v2_update_filter_response, UpdateFilterResponse)
KUKSA_V2_DEFINE_PROVIDER_ONEOF(kuksa_v2_open_provider_stream_request, OpenProviderStreamRequest, get_provider_value_response, kuksa_v2_get_provider_value_response, GetProviderValueResponse)
KUKSA_V2_DEFINE_PROVIDER_ONEOF(kuksa_v2_open_provider_stream_request, OpenProviderStreamRequest, provider_error_indication, kuksa_v2_provider_error_indication, ProviderErrorIndication)

/* OpenProviderStreamResponse */
kuksa_v2_provider_stream_response_case_t kuksa_v2_open_provider_stream_response_get_case(const kuksa_v2_open_provider_stream_response_t *msg) {
    return msg != nullptr
        ? static_cast<kuksa_v2_provider_stream_response_case_t>(unwrap<kuksa_v2_open_provider_stream_response_t, v2::OpenProviderStreamResponse>(msg)->action_case())
        : KUKSA_V2_PROVIDER_RESP_NOT_SET;
}

KUKSA_V2_DEFINE_PROVIDER_ONEOF(kuksa_v2_open_provider_stream_response, OpenProviderStreamResponse, provide_actuation_response, kuksa_v2_provide_actuation_response, ProvideActuationResponse)
KUKSA_V2_DEFINE_PROVIDER_ONEOF(kuksa_v2_open_provider_stream_response, OpenProviderStreamResponse, publish_values_response, kuksa_v2_publish_values_response, PublishValuesResponse)
KUKSA_V2_DEFINE_PROVIDER_ONEOF(kuksa_v2_open_provider_stream_response, OpenProviderStreamResponse, batch_actuate_stream_request, kuksa_v2_batch_actuate_stream_request, BatchActuateStreamRequest)
KUKSA_V2_DEFINE_PROVIDER_ONEOF(kuksa_v2_open_provider_stream_response, OpenProviderStreamResponse, provide_signal_response, kuksa_v2_provide_signal_response, ProvideSignalResponse)
KUKSA_V2_DEFINE_PROVIDER_ONEOF(kuksa_v2_open_provider_stream_response, OpenProviderStreamResponse, update_filter_request, kuksa_v2_update_filter_request, UpdateFilterRequest)
KUKSA_V2_DEFINE_PROVIDER_ONEOF(kuksa_v2_open_provider_stream_response, OpenProviderStreamResponse, get_provider_value_request, kuksa_v2_get_provider_value_request, GetProviderValueRequest)

#undef KUKSA_V2_DEFINE_PROVIDER_ONEOF

/* GetServerInfoResponse */
const char *kuksa_v2_get_server_info_response_get_name(const kuksa_v2_get_server_info_response_t *msg) {
    return msg != nullptr ? unwrap<kuksa_v2_get_server_info_response_t, v2::GetServerInfoResponse>(msg)->name().c_str() : "";
}
void kuksa_v2_get_server_info_response_set_name(kuksa_v2_get_server_info_response_t *msg, const char *name) {
    if (msg != nullptr) {
        unwrap<kuksa_v2_get_server_info_response_t, v2::GetServerInfoResponse>(msg)->set_name(name != nullptr ? name : "");
    }
}
const char *kuksa_v2_get_server_info_response_get_version(const kuksa_v2_get_server_info_response_t *msg) {
    return msg != nullptr ? unwrap<kuksa_v2_get_server_info_response_t, v2::GetServerInfoResponse>(msg)->version().c_str() : "";
}
void kuksa_v2_get_server_info_response_set_version(kuksa_v2_get_server_info_response_t *msg, const char *version) {
    if (msg != nullptr) {
        unwrap<kuksa_v2_get_server_info_response_t, v2::GetServerInfoResponse>(msg)->set_version(version != nullptr ? version : "");
    }
}
const char *kuksa_v2_get_server_info_response_get_commit_hash(const kuksa_v2_get_server_info_response_t *msg) {
    return msg != nullptr ? unwrap<kuksa_v2_get_server_info_response_t, v2::GetServerInfoResponse>(msg)->commit_hash().c_str() : "";
}
void kuksa_v2_get_server_info_response_set_commit_hash(kuksa_v2_get_server_info_response_t *msg, const char *commit_hash) {
    if (msg != nullptr) {
        unwrap<kuksa_v2_get_server_info_response_t, v2::GetServerInfoResponse>(msg)->set_commit_hash(commit_hash != nullptr ? commit_hash : "");
    }
}

/* ============================================================================
 * gRPC client for service kuksa.val.v2.VAL
 * ============================================================================ */

kuksa_v2_client_t *kuksa_v2_client_create(const char *target, const kuksa_v2_client_options_t *options) {
    if (target == nullptr || target[0] == '\0') {
        return nullptr;
    }
    try {
        std::shared_ptr<grpc::ChannelCredentials> creds;
        if (options != nullptr && options->use_tls) {
            grpc::SslCredentialsOptions ssl_opts;
            if (options->pem_root_certs != nullptr) {
                ssl_opts.pem_root_certs = options->pem_root_certs;
            }
            if (options->pem_private_key != nullptr) {
                ssl_opts.pem_private_key = options->pem_private_key;
            }
            if (options->pem_cert_chain != nullptr) {
                ssl_opts.pem_cert_chain = options->pem_cert_chain;
            }
            creds = grpc::SslCredentials(ssl_opts);
        } else {
            creds = grpc::InsecureChannelCredentials();
        }
        auto client = std::make_unique<kuksa_v2_client>();
        client->channel = grpc::CreateChannel(target, creds);
        if (!client->channel) {
            return nullptr;
        }
        client->stub = v2::VAL::NewStub(client->channel);
        return client.release();
    } catch (...) {
        return nullptr;
    }
}

void kuksa_v2_client_destroy(kuksa_v2_client_t *client) {
    delete client;
}

bool kuksa_v2_client_get_value(
    kuksa_v2_client_t *client,
    const kuksa_v2_get_value_request_t *request,
    kuksa_v2_get_value_response_t *response,
    const kuksa_v2_call_options_t *call_options,
    kuksa_v2_status_t *status) {
    return call_unary_rpc(
        client,
        unwrap<kuksa_v2_get_value_request_t, v2::GetValueRequest>(request),
        unwrap<kuksa_v2_get_value_response_t, v2::GetValueResponse>(response),
        call_options,
        status,
        [](v2::VAL::Stub *s, grpc::ClientContext *c, const v2::GetValueRequest &req, v2::GetValueResponse *resp) {
            return s->GetValue(c, req, resp);
        });
}

bool kuksa_v2_client_get_values(
    kuksa_v2_client_t *client,
    const kuksa_v2_get_values_request_t *request,
    kuksa_v2_get_values_response_t *response,
    const kuksa_v2_call_options_t *call_options,
    kuksa_v2_status_t *status) {
    return call_unary_rpc(
        client,
        unwrap<kuksa_v2_get_values_request_t, v2::GetValuesRequest>(request),
        unwrap<kuksa_v2_get_values_response_t, v2::GetValuesResponse>(response),
        call_options,
        status,
        [](v2::VAL::Stub *s, grpc::ClientContext *c, const v2::GetValuesRequest &req, v2::GetValuesResponse *resp) {
            return s->GetValues(c, req, resp);
        });
}

bool kuksa_v2_client_actuate(
    kuksa_v2_client_t *client,
    const kuksa_v2_actuate_request_t *request,
    kuksa_v2_actuate_response_t *response,
    const kuksa_v2_call_options_t *call_options,
    kuksa_v2_status_t *status) {
    return call_unary_rpc(
        client,
        unwrap<kuksa_v2_actuate_request_t, v2::ActuateRequest>(request),
        unwrap<kuksa_v2_actuate_response_t, v2::ActuateResponse>(response),
        call_options,
        status,
        [](v2::VAL::Stub *s, grpc::ClientContext *c, const v2::ActuateRequest &req, v2::ActuateResponse *resp) {
            return s->Actuate(c, req, resp);
        });
}

bool kuksa_v2_client_batch_actuate(
    kuksa_v2_client_t *client,
    const kuksa_v2_batch_actuate_request_t *request,
    kuksa_v2_batch_actuate_response_t *response,
    const kuksa_v2_call_options_t *call_options,
    kuksa_v2_status_t *status) {
    return call_unary_rpc(
        client,
        unwrap<kuksa_v2_batch_actuate_request_t, v2::BatchActuateRequest>(request),
        unwrap<kuksa_v2_batch_actuate_response_t, v2::BatchActuateResponse>(response),
        call_options,
        status,
        [](v2::VAL::Stub *s, grpc::ClientContext *c, const v2::BatchActuateRequest &req, v2::BatchActuateResponse *resp) {
            return s->BatchActuate(c, req, resp);
        });
}

bool kuksa_v2_client_list_metadata(
    kuksa_v2_client_t *client,
    const kuksa_v2_list_metadata_request_t *request,
    kuksa_v2_list_metadata_response_t *response,
    const kuksa_v2_call_options_t *call_options,
    kuksa_v2_status_t *status) {
    return call_unary_rpc(
        client,
        unwrap<kuksa_v2_list_metadata_request_t, v2::ListMetadataRequest>(request),
        unwrap<kuksa_v2_list_metadata_response_t, v2::ListMetadataResponse>(response),
        call_options,
        status,
        [](v2::VAL::Stub *s, grpc::ClientContext *c, const v2::ListMetadataRequest &req, v2::ListMetadataResponse *resp) {
            return s->ListMetadata(c, req, resp);
        });
}

bool kuksa_v2_client_publish_value(
    kuksa_v2_client_t *client,
    const kuksa_v2_publish_value_request_t *request,
    kuksa_v2_publish_value_response_t *response,
    const kuksa_v2_call_options_t *call_options,
    kuksa_v2_status_t *status) {
    return call_unary_rpc(
        client,
        unwrap<kuksa_v2_publish_value_request_t, v2::PublishValueRequest>(request),
        unwrap<kuksa_v2_publish_value_response_t, v2::PublishValueResponse>(response),
        call_options,
        status,
        [](v2::VAL::Stub *s, grpc::ClientContext *c, const v2::PublishValueRequest &req, v2::PublishValueResponse *resp) {
            return s->PublishValue(c, req, resp);
        });
}

bool kuksa_v2_client_get_server_info(
    kuksa_v2_client_t *client,
    const kuksa_v2_get_server_info_request_t *request,
    kuksa_v2_get_server_info_response_t *response,
    const kuksa_v2_call_options_t *call_options,
    kuksa_v2_status_t *status) {
    return call_unary_rpc(
        client,
        unwrap<kuksa_v2_get_server_info_request_t, v2::GetServerInfoRequest>(request),
        unwrap<kuksa_v2_get_server_info_response_t, v2::GetServerInfoResponse>(response),
        call_options,
        status,
        [](v2::VAL::Stub *s, grpc::ClientContext *c, const v2::GetServerInfoRequest &req, v2::GetServerInfoResponse *resp) {
            return s->GetServerInfo(c, req, resp);
        });
}

/* Server-streaming: Subscribe */
kuksa_v2_subscribe_stream_t *kuksa_v2_client_subscribe(
    kuksa_v2_client_t *client,
    const kuksa_v2_subscribe_request_t *request,
    const kuksa_v2_call_options_t *call_options) {
    if (client == nullptr || client->stub == nullptr || request == nullptr) {
        return nullptr;
    }
    try {
        auto s = std::make_unique<kuksa_v2_subscribe_stream>();
        s->context = std::make_unique<grpc::ClientContext>();
        apply_call_options(s->context.get(), call_options);
        s->reader = client->stub->Subscribe(
            s->context.get(),
            *unwrap<kuksa_v2_subscribe_request_t, v2::SubscribeRequest>(request));
        return s.release();
    } catch (...) {
        return nullptr;
    }
}

bool kuksa_v2_subscribe_stream_read(kuksa_v2_subscribe_stream_t *stream, kuksa_v2_subscribe_response_t *response) {
    if (stream == nullptr || stream->reader == nullptr || response == nullptr) {
        return false;
    }
    try {
        return stream->reader->Read(unwrap<kuksa_v2_subscribe_response_t, v2::SubscribeResponse>(response));
    } catch (...) {
        return false;
    }
}

void kuksa_v2_subscribe_stream_try_cancel(kuksa_v2_subscribe_stream_t *stream) {
    if (stream != nullptr && stream->context != nullptr) {
        stream->context->TryCancel();
    }
}

bool kuksa_v2_subscribe_stream_finish(kuksa_v2_subscribe_stream_t *stream, kuksa_v2_status_t *status) {
    if (stream == nullptr || stream->reader == nullptr) {
        set_status(status, KUKSA_V2_GRPC_INVALID_ARGUMENT, "stream is NULL");
        return false;
    }
    try {
        const grpc::Status st = stream->reader->Finish();
        set_status_from_grpc(status, st);
        return st.ok();
    } catch (const std::exception &e) {
        set_status(status, KUKSA_V2_GRPC_INTERNAL, e.what());
        return false;
    } catch (...) {
        set_status(status, KUKSA_V2_GRPC_INTERNAL, "unknown C++ exception");
        return false;
    }
}

void kuksa_v2_subscribe_stream_destroy(kuksa_v2_subscribe_stream_t *stream) {
    delete stream;
}

/* Server-streaming: SubscribeById */
kuksa_v2_subscribe_by_id_stream_t *kuksa_v2_client_subscribe_by_id(
    kuksa_v2_client_t *client,
    const kuksa_v2_subscribe_by_id_request_t *request,
    const kuksa_v2_call_options_t *call_options) {
    if (client == nullptr || client->stub == nullptr || request == nullptr) {
        return nullptr;
    }
    try {
        auto s = std::make_unique<kuksa_v2_subscribe_by_id_stream>();
        s->context = std::make_unique<grpc::ClientContext>();
        apply_call_options(s->context.get(), call_options);
        s->reader = client->stub->SubscribeById(
            s->context.get(),
            *unwrap<kuksa_v2_subscribe_by_id_request_t, v2::SubscribeByIdRequest>(request));
        return s.release();
    } catch (...) {
        return nullptr;
    }
}

bool kuksa_v2_subscribe_by_id_stream_read(kuksa_v2_subscribe_by_id_stream_t *stream, kuksa_v2_subscribe_by_id_response_t *response) {
    if (stream == nullptr || stream->reader == nullptr || response == nullptr) {
        return false;
    }
    try {
        return stream->reader->Read(unwrap<kuksa_v2_subscribe_by_id_response_t, v2::SubscribeByIdResponse>(response));
    } catch (...) {
        return false;
    }
}

void kuksa_v2_subscribe_by_id_stream_try_cancel(kuksa_v2_subscribe_by_id_stream_t *stream) {
    if (stream != nullptr && stream->context != nullptr) {
        stream->context->TryCancel();
    }
}

bool kuksa_v2_subscribe_by_id_stream_finish(kuksa_v2_subscribe_by_id_stream_t *stream, kuksa_v2_status_t *status) {
    if (stream == nullptr || stream->reader == nullptr) {
        set_status(status, KUKSA_V2_GRPC_INVALID_ARGUMENT, "stream is NULL");
        return false;
    }
    try {
        const grpc::Status st = stream->reader->Finish();
        set_status_from_grpc(status, st);
        return st.ok();
    } catch (const std::exception &e) {
        set_status(status, KUKSA_V2_GRPC_INTERNAL, e.what());
        return false;
    } catch (...) {
        set_status(status, KUKSA_V2_GRPC_INTERNAL, "unknown C++ exception");
        return false;
    }
}

void kuksa_v2_subscribe_by_id_stream_destroy(kuksa_v2_subscribe_by_id_stream_t *stream) {
    delete stream;
}

/* Client-streaming: ActuateStream */
kuksa_v2_actuate_stream_t *kuksa_v2_client_actuate_stream(
    kuksa_v2_client_t *client,
    const kuksa_v2_call_options_t *call_options) {
    if (client == nullptr || client->stub == nullptr) {
        return nullptr;
    }
    try {
        auto s = std::make_unique<kuksa_v2_actuate_stream>();
        s->context = std::make_unique<grpc::ClientContext>();
        apply_call_options(s->context.get(), call_options);
        s->writer = client->stub->ActuateStream(s->context.get(), &s->response);
        return s.release();
    } catch (...) {
        return nullptr;
    }
}

bool kuksa_v2_actuate_stream_write(kuksa_v2_actuate_stream_t *stream, const kuksa_v2_actuate_request_t *request) {
    if (stream == nullptr || stream->writer == nullptr || request == nullptr) {
        return false;
    }
    try {
        return stream->writer->Write(*unwrap<kuksa_v2_actuate_request_t, v2::ActuateRequest>(request));
    } catch (...) {
        return false;
    }
}

bool kuksa_v2_actuate_stream_writes_done(kuksa_v2_actuate_stream_t *stream) {
    if (stream == nullptr || stream->writer == nullptr) {
        return false;
    }
    try {
        return stream->writer->WritesDone();
    } catch (...) {
        return false;
    }
}

void kuksa_v2_actuate_stream_try_cancel(kuksa_v2_actuate_stream_t *stream) {
    if (stream != nullptr && stream->context != nullptr) {
        stream->context->TryCancel();
    }
}

bool kuksa_v2_actuate_stream_finish(kuksa_v2_actuate_stream_t *stream, kuksa_v2_actuate_response_t *response, kuksa_v2_status_t *status) {
    if (stream == nullptr || stream->writer == nullptr) {
        set_status(status, KUKSA_V2_GRPC_INVALID_ARGUMENT, "stream is NULL");
        return false;
    }
    try {
        const grpc::Status st = stream->writer->Finish();
        if (st.ok() && response != nullptr) {
            *unwrap<kuksa_v2_actuate_response_t, v2::ActuateResponse>(response) = stream->response;
        }
        set_status_from_grpc(status, st);
        return st.ok();
    } catch (const std::exception &e) {
        set_status(status, KUKSA_V2_GRPC_INTERNAL, e.what());
        return false;
    } catch (...) {
        set_status(status, KUKSA_V2_GRPC_INTERNAL, "unknown C++ exception");
        return false;
    }
}

void kuksa_v2_actuate_stream_destroy(kuksa_v2_actuate_stream_t *stream) {
    delete stream;
}

/* Bidirectional-streaming: OpenProviderStream */
kuksa_v2_provider_stream_t *kuksa_v2_client_open_provider_stream(
    kuksa_v2_client_t *client,
    const kuksa_v2_call_options_t *call_options) {
    if (client == nullptr || client->stub == nullptr) {
        return nullptr;
    }
    try {
        auto s = std::make_unique<kuksa_v2_provider_stream>();
        s->context = std::make_unique<grpc::ClientContext>();
        apply_call_options(s->context.get(), call_options);
        s->stream = client->stub->OpenProviderStream(s->context.get());
        return s.release();
    } catch (...) {
        return nullptr;
    }
}

bool kuksa_v2_provider_stream_write(kuksa_v2_provider_stream_t *stream, const kuksa_v2_open_provider_stream_request_t *request) {
    if (stream == nullptr || stream->stream == nullptr || request == nullptr) {
        return false;
    }
    try {
        return stream->stream->Write(*unwrap<kuksa_v2_open_provider_stream_request_t, v2::OpenProviderStreamRequest>(request));
    } catch (...) {
        return false;
    }
}

bool kuksa_v2_provider_stream_writes_done(kuksa_v2_provider_stream_t *stream) {
    if (stream == nullptr || stream->stream == nullptr) {
        return false;
    }
    try {
        return stream->stream->WritesDone();
    } catch (...) {
        return false;
    }
}

bool kuksa_v2_provider_stream_read(kuksa_v2_provider_stream_t *stream, kuksa_v2_open_provider_stream_response_t *response) {
    if (stream == nullptr || stream->stream == nullptr || response == nullptr) {
        return false;
    }
    try {
        return stream->stream->Read(unwrap<kuksa_v2_open_provider_stream_response_t, v2::OpenProviderStreamResponse>(response));
    } catch (...) {
        return false;
    }
}

void kuksa_v2_provider_stream_try_cancel(kuksa_v2_provider_stream_t *stream) {
    if (stream != nullptr && stream->context != nullptr) {
        stream->context->TryCancel();
    }
}

bool kuksa_v2_provider_stream_finish(kuksa_v2_provider_stream_t *stream, kuksa_v2_status_t *status) {
    if (stream == nullptr || stream->stream == nullptr) {
        set_status(status, KUKSA_V2_GRPC_INVALID_ARGUMENT, "stream is NULL");
        return false;
    }
    try {
        const grpc::Status st = stream->stream->Finish();
        set_status_from_grpc(status, st);
        return st.ok();
    } catch (const std::exception &e) {
        set_status(status, KUKSA_V2_GRPC_INTERNAL, e.what());
        return false;
    } catch (...) {
        set_status(status, KUKSA_V2_GRPC_INTERNAL, "unknown C++ exception");
        return false;
    }
}

void kuksa_v2_provider_stream_destroy(kuksa_v2_provider_stream_t *stream) {
    delete stream;
}

} /* extern "C" */
