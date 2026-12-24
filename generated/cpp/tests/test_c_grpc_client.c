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

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define CHECK(expr) \
    do { \
        if (!(expr)) { \
            fprintf(stderr, "CHECK failed at %s:%d: %s\n", __FILE__, __LINE__, #expr); \
            exit(1); \
        } \
    } while (0)

/* Invoked from test_cpp_api.cpp against an in-process mock VAL gRPC server. */
int run_c_grpc_tests(const char *target) {
    kuksa_v2_client_t *client = kuksa_v2_client_create(target, NULL);
    CHECK(client != NULL);

    kuksa_v2_metadata_entry_t auth = { "authorization", "Bearer test-token" };
    kuksa_v2_call_options_t call_opts = { 5000, &auth, 1 };
    kuksa_v2_status_t status = { KUKSA_V2_GRPC_OK, NULL };

    /* 1. GetServerInfo */
    kuksa_v2_get_server_info_request_t *info_req = kuksa_v2_get_server_info_request_create();
    kuksa_v2_get_server_info_response_t *info_resp = kuksa_v2_get_server_info_response_create();
    CHECK(kuksa_v2_client_get_server_info(client, info_req, info_resp, &call_opts, &status));
    CHECK(status.code == KUKSA_V2_GRPC_OK);
    CHECK(strcmp(kuksa_v2_get_server_info_response_get_name(info_resp), "mock-kuksa") == 0);
    CHECK(strcmp(kuksa_v2_get_server_info_response_get_version(info_resp), "2.0.0") == 0);
    kuksa_v2_get_server_info_request_destroy(info_req);
    kuksa_v2_get_server_info_response_destroy(info_resp);

    /* 2. PublishValue + GetValue + GetValue NOT_FOUND */
    kuksa_v2_signal_id_t *sid = kuksa_v2_signal_id_create();
    kuksa_v2_signal_id_set_path(sid, "Vehicle.Speed");
    kuksa_v2_value_t *val = kuksa_v2_value_create();
    kuksa_v2_value_set_float(val, 64.25f);
    kuksa_v2_datapoint_t *dp = kuksa_v2_datapoint_create();
    kuksa_v2_timestamp_t ts = { 1000, 500 };
    kuksa_v2_datapoint_set_timestamp(dp, ts);
    kuksa_v2_datapoint_set_value(dp, val);

    kuksa_v2_publish_value_request_t *pub_req = kuksa_v2_publish_value_request_create();
    kuksa_v2_publish_value_response_t *pub_resp = kuksa_v2_publish_value_response_create();
    kuksa_v2_publish_value_request_set_signal_id(pub_req, sid);
    kuksa_v2_publish_value_request_set_data_point(pub_req, dp);
    CHECK(kuksa_v2_client_publish_value(client, pub_req, pub_resp, &call_opts, &status));
    kuksa_v2_publish_value_request_destroy(pub_req);
    kuksa_v2_publish_value_response_destroy(pub_resp);

    kuksa_v2_get_value_request_t *gv_req = kuksa_v2_get_value_request_create();
    kuksa_v2_get_value_response_t *gv_resp = kuksa_v2_get_value_response_create();
    kuksa_v2_get_value_request_set_signal_id(gv_req, sid);
    CHECK(kuksa_v2_client_get_value(client, gv_req, gv_resp, &call_opts, &status));
    CHECK(kuksa_v2_get_value_response_has_data_point(gv_resp));
    CHECK(fabsf(kuksa_v2_value_get_float(kuksa_v2_datapoint_get_value(
        kuksa_v2_get_value_response_get_data_point(gv_resp))) - 64.25f) < 1e-6f);

    kuksa_v2_signal_id_set_path(sid, "Vehicle.Unknown");
    kuksa_v2_get_value_request_set_signal_id(gv_req, sid);
    CHECK(!kuksa_v2_client_get_value(client, gv_req, gv_resp, &call_opts, &status));
    CHECK(status.code == KUKSA_V2_GRPC_NOT_FOUND);
    CHECK(status.message != NULL && strcmp(status.message, "signal not found") == 0);
    kuksa_v2_status_clear(&status);
    kuksa_v2_get_value_request_destroy(gv_req);
    kuksa_v2_get_value_response_destroy(gv_resp);

    /* 3. GetValues */
    kuksa_v2_signal_id_set_path(sid, "Vehicle.Speed");
    kuksa_v2_get_values_request_t *gvs_req = kuksa_v2_get_values_request_create();
    kuksa_v2_get_values_response_t *gvs_resp = kuksa_v2_get_values_response_create();
    kuksa_v2_get_values_request_add_signal_id(gvs_req, sid);
    CHECK(kuksa_v2_client_get_values(client, gvs_req, gvs_resp, &call_opts, &status));
    CHECK(kuksa_v2_get_values_response_data_points_size(gvs_resp) == 1);
    kuksa_v2_get_values_request_destroy(gvs_req);
    kuksa_v2_get_values_response_destroy(gvs_resp);

    /* 4. Actuate & BatchActuate */
    kuksa_v2_actuate_request_t *act_req = kuksa_v2_actuate_request_create();
    kuksa_v2_actuate_response_t *act_resp = kuksa_v2_actuate_response_create();
    kuksa_v2_actuate_request_set_signal_id(act_req, sid);
    kuksa_v2_value_set_float(val, 72.0f);
    kuksa_v2_actuate_request_set_value(act_req, val);
    CHECK(kuksa_v2_client_actuate(client, act_req, act_resp, &call_opts, &status));

    kuksa_v2_batch_actuate_request_t *ba_req = kuksa_v2_batch_actuate_request_create();
    kuksa_v2_batch_actuate_response_t *ba_resp = kuksa_v2_batch_actuate_response_create();
    kuksa_v2_batch_actuate_request_add_actuate_request(ba_req, act_req);
    CHECK(kuksa_v2_client_batch_actuate(client, ba_req, ba_resp, &call_opts, &status));
    kuksa_v2_batch_actuate_request_destroy(ba_req);
    kuksa_v2_batch_actuate_response_destroy(ba_resp);

    /* 5. ListMetadata */
    kuksa_v2_list_metadata_request_t *lm_req = kuksa_v2_list_metadata_request_create();
    kuksa_v2_list_metadata_response_t *lm_resp = kuksa_v2_list_metadata_response_create();
    kuksa_v2_list_metadata_request_set_root(lm_req, "Vehicle");
    CHECK(kuksa_v2_client_list_metadata(client, lm_req, lm_resp, &call_opts, &status));
    CHECK(kuksa_v2_list_metadata_response_metadata_size(lm_resp) == 1);
    CHECK(strcmp(kuksa_v2_metadata_get_path(
        kuksa_v2_list_metadata_response_get_metadata(lm_resp, 0)), "Vehicle.Speed") == 0);
    kuksa_v2_list_metadata_request_destroy(lm_req);
    kuksa_v2_list_metadata_response_destroy(lm_resp);

    /* 6. Server-streaming: Subscribe */
    kuksa_v2_subscribe_request_t *sub_req = kuksa_v2_subscribe_request_create();
    kuksa_v2_subscribe_request_add_signal_path(sub_req, "Vehicle.Speed");
    kuksa_v2_subscribe_stream_t *sub_stream = kuksa_v2_client_subscribe(client, sub_req, &call_opts);
    CHECK(sub_stream != NULL);
    kuksa_v2_subscribe_response_t *sub_resp = kuksa_v2_subscribe_response_create();
    CHECK(kuksa_v2_subscribe_stream_read(sub_stream, sub_resp));
    CHECK(kuksa_v2_subscribe_response_find_entry(sub_resp, "Vehicle.Speed") != NULL);
    CHECK(!kuksa_v2_subscribe_stream_read(sub_stream, sub_resp));
    CHECK(kuksa_v2_subscribe_stream_finish(sub_stream, &status));
    kuksa_v2_subscribe_response_destroy(sub_resp);
    kuksa_v2_subscribe_stream_destroy(sub_stream);
    kuksa_v2_subscribe_request_destroy(sub_req);

    /* 7. Server-streaming: SubscribeById */
    kuksa_v2_subscribe_by_id_request_t *subid_req = kuksa_v2_subscribe_by_id_request_create();
    kuksa_v2_subscribe_by_id_request_add_signal_id(subid_req, 7);
    kuksa_v2_subscribe_by_id_stream_t *subid_stream = kuksa_v2_client_subscribe_by_id(client, subid_req, &call_opts);
    CHECK(subid_stream != NULL);
    kuksa_v2_subscribe_by_id_response_t *subid_resp = kuksa_v2_subscribe_by_id_response_create();
    CHECK(kuksa_v2_subscribe_by_id_stream_read(subid_stream, subid_resp));
    CHECK(kuksa_v2_subscribe_by_id_response_find_entry(subid_resp, 7) != NULL);
    CHECK(!kuksa_v2_subscribe_by_id_stream_read(subid_stream, subid_resp));
    CHECK(kuksa_v2_subscribe_by_id_stream_finish(subid_stream, &status));
    kuksa_v2_subscribe_by_id_response_destroy(subid_resp);
    kuksa_v2_subscribe_by_id_stream_destroy(subid_stream);
    kuksa_v2_subscribe_by_id_request_destroy(subid_req);

    /* 8. Client-streaming: ActuateStream */
    kuksa_v2_actuate_stream_t *act_stream = kuksa_v2_client_actuate_stream(client, &call_opts);
    CHECK(act_stream != NULL);
    CHECK(kuksa_v2_actuate_stream_write(act_stream, act_req));
    CHECK(kuksa_v2_actuate_stream_writes_done(act_stream));
    CHECK(kuksa_v2_actuate_stream_finish(act_stream, act_resp, &status));
    kuksa_v2_actuate_stream_destroy(act_stream);
    kuksa_v2_actuate_request_destroy(act_req);
    kuksa_v2_actuate_response_destroy(act_resp);

    /* 9. Bidirectional-streaming: OpenProviderStream */
    kuksa_v2_provider_stream_t *prov_stream = kuksa_v2_client_open_provider_stream(client, &call_opts);
    CHECK(prov_stream != NULL);
    kuksa_v2_open_provider_stream_request_t *preq = kuksa_v2_open_provider_stream_request_create();
    kuksa_v2_provide_actuation_request_t *pareq = kuksa_v2_provide_actuation_request_create();
    kuksa_v2_provide_actuation_request_add_actuator_identifier(pareq, sid);
    kuksa_v2_open_provider_stream_request_set_provide_actuation_request(preq, pareq);
    CHECK(kuksa_v2_provider_stream_write(prov_stream, preq));
    CHECK(kuksa_v2_provider_stream_writes_done(prov_stream));
    kuksa_v2_open_provider_stream_response_t *presp = kuksa_v2_open_provider_stream_response_create();
    CHECK(kuksa_v2_provider_stream_read(prov_stream, presp));
    CHECK(kuksa_v2_open_provider_stream_response_get_case(presp) == KUKSA_V2_PROVIDER_RESP_PROVIDE_ACTUATION);
    CHECK(!kuksa_v2_provider_stream_read(prov_stream, presp));
    CHECK(kuksa_v2_provider_stream_finish(prov_stream, &status));
    kuksa_v2_open_provider_stream_response_destroy(presp);
    kuksa_v2_provide_actuation_request_destroy(pareq);
    kuksa_v2_open_provider_stream_request_destroy(preq);
    kuksa_v2_provider_stream_destroy(prov_stream);

    kuksa_v2_datapoint_destroy(dp);
    kuksa_v2_value_destroy(val);
    kuksa_v2_signal_id_destroy(sid);
    kuksa_v2_status_clear(&status);
    kuksa_v2_client_destroy(client);
    printf("run_c_grpc_tests: all 11 VAL RPCs passed from pure C11\n");
    return 0;
}
