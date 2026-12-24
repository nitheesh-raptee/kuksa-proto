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

typedef struct map_count_ctx {
    size_t count;
    int32_t last_key;
    const char *last_str_key;
} map_count_ctx_t;

static bool count_str_dp(const char *key, const kuksa_v2_datapoint_t *value, void *user_data) {
    map_count_ctx_t *ctx = (map_count_ctx_t *)user_data;
    CHECK(key != NULL);
    CHECK(value != NULL);
    ctx->count++;
    ctx->last_str_key = key;
    return true;
}

static bool count_i32_dp(int32_t key, const kuksa_v2_datapoint_t *value, void *user_data) {
    map_count_ctx_t *ctx = (map_count_ctx_t *)user_data;
    CHECK(value != NULL);
    ctx->count++;
    ctx->last_key = key;
    return true;
}

static bool count_i32_err(int32_t key, const kuksa_v2_error_t *value, void *user_data) {
    map_count_ctx_t *ctx = (map_count_ctx_t *)user_data;
    CHECK(value != NULL);
    ctx->count++;
    ctx->last_key = key;
    return true;
}

static bool count_i32_filter(int32_t key, const kuksa_v2_filter_t *value, void *user_data) {
    map_count_ctx_t *ctx = (map_count_ctx_t *)user_data;
    CHECK(value != NULL);
    ctx->count++;
    ctx->last_key = key;
    return true;
}

static void test_value_all_variants(void) {
    kuksa_v2_value_t *v = kuksa_v2_value_create();
    CHECK(v != NULL);
    CHECK(kuksa_v2_value_get_case(v) == KUKSA_V2_VALUE_NOT_SET);

    kuksa_v2_value_set_string(v, "hello");
    CHECK(kuksa_v2_value_get_case(v) == KUKSA_V2_VALUE_STRING);
    CHECK(strcmp(kuksa_v2_value_get_string(v), "hello") == 0);

    kuksa_v2_value_set_bool(v, true);
    CHECK(kuksa_v2_value_get_case(v) == KUKSA_V2_VALUE_BOOL);
    CHECK(kuksa_v2_value_get_bool(v) == true);

    kuksa_v2_value_set_int32(v, -42);
    CHECK(kuksa_v2_value_get_case(v) == KUKSA_V2_VALUE_INT32);
    CHECK(kuksa_v2_value_get_int32(v) == -42);

    kuksa_v2_value_set_int64(v, -9876543210LL);
    CHECK(kuksa_v2_value_get_case(v) == KUKSA_V2_VALUE_INT64);
    CHECK(kuksa_v2_value_get_int64(v) == -9876543210LL);

    kuksa_v2_value_set_uint32(v, 42000U);
    CHECK(kuksa_v2_value_get_case(v) == KUKSA_V2_VALUE_UINT32);
    CHECK(kuksa_v2_value_get_uint32(v) == 42000U);

    kuksa_v2_value_set_uint64(v, 9876543210ULL);
    CHECK(kuksa_v2_value_get_case(v) == KUKSA_V2_VALUE_UINT64);
    CHECK(kuksa_v2_value_get_uint64(v) == 9876543210ULL);

    kuksa_v2_value_set_float(v, 12.5f);
    CHECK(kuksa_v2_value_get_case(v) == KUKSA_V2_VALUE_FLOAT);
    CHECK(fabsf(kuksa_v2_value_get_float(v) - 12.5f) < 1e-6f);

    kuksa_v2_value_set_double(v, 3.14159265358979);
    CHECK(kuksa_v2_value_get_case(v) == KUKSA_V2_VALUE_DOUBLE);
    CHECK(fabs(kuksa_v2_value_get_double(v) - 3.14159265358979) < 1e-12);

    const char *strs[2] = { "alpha", "beta" };
    kuksa_v2_value_set_string_array(v, strs, 2);
    CHECK(kuksa_v2_value_get_case(v) == KUKSA_V2_VALUE_STRING_ARRAY);
    CHECK(kuksa_v2_value_get_string_array_size(v) == 2);
    CHECK(strcmp(kuksa_v2_value_get_string_array_at(v, 0), "alpha") == 0);
    CHECK(strcmp(kuksa_v2_value_get_string_array_at(v, 1), "beta") == 0);
    CHECK(kuksa_v2_value_get_string_array_at(v, 2) == NULL);

    const bool bools[3] = { true, false, true };
    kuksa_v2_value_set_bool_array(v, bools, 3);
    CHECK(kuksa_v2_value_get_case(v) == KUKSA_V2_VALUE_BOOL_ARRAY);
    CHECK(kuksa_v2_value_get_bool_array_size(v) == 3);
    CHECK(kuksa_v2_value_get_bool_array_at(v, 0) == true);
    CHECK(kuksa_v2_value_get_bool_array_at(v, 1) == false);
    CHECK(kuksa_v2_value_get_bool_array_at(v, 2) == true);

    const int32_t i32s[3] = { -1, 0, 1 };
    size_t count = 0;
    kuksa_v2_value_set_int32_array(v, i32s, 3);
    CHECK(kuksa_v2_value_get_case(v) == KUKSA_V2_VALUE_INT32_ARRAY);
    const int32_t *i32_out = kuksa_v2_value_get_int32_array(v, &count);
    CHECK(count == 3 && i32_out[0] == -1 && i32_out[2] == 1);

    const int64_t i64s[2] = { -10000000000LL, 10000000000LL };
    kuksa_v2_value_set_int64_array(v, i64s, 2);
    const int64_t *i64_out = kuksa_v2_value_get_int64_array(v, &count);
    CHECK(count == 2 && i64_out[0] == -10000000000LL && i64_out[1] == 10000000000LL);

    const uint32_t u32s[2] = { 1U, 2U };
    kuksa_v2_value_set_uint32_array(v, u32s, 2);
    const uint32_t *u32_out = kuksa_v2_value_get_uint32_array(v, &count);
    CHECK(count == 2 && u32_out[1] == 2U);

    const uint64_t u64s[2] = { 3ULL, 4ULL };
    kuksa_v2_value_set_uint64_array(v, u64s, 2);
    const uint64_t *u64_out = kuksa_v2_value_get_uint64_array(v, &count);
    CHECK(count == 2 && u64_out[1] == 4ULL);

    const float flts[2] = { 1.25f, 2.5f };
    kuksa_v2_value_set_float_array(v, flts, 2);
    const float *flt_out = kuksa_v2_value_get_float_array(v, &count);
    CHECK(count == 2 && fabsf(flt_out[0] - 1.25f) < 1e-6f);

    const double dbls[2] = { 1.5, 2.75 };
    kuksa_v2_value_set_double_array(v, dbls, 2);
    const double *dbl_out = kuksa_v2_value_get_double_array(v, &count);
    CHECK(count == 2 && fabs(dbl_out[1] - 2.75) < 1e-12);

    kuksa_v2_value_clear(v);
    CHECK(kuksa_v2_value_get_case(v) == KUKSA_V2_VALUE_NOT_SET);
    kuksa_v2_value_destroy(v);
}

static void test_messages_and_serialization(void) {
    kuksa_v2_datapoint_t *dp = kuksa_v2_datapoint_create();
    kuksa_v2_value_t *val = kuksa_v2_value_create();
    kuksa_v2_timestamp_t ts = { 1735050000LL, 123456789 };
    kuksa_v2_datapoint_set_timestamp(dp, ts);
    kuksa_v2_value_set_float(val, 88.5f);
    kuksa_v2_datapoint_set_value(dp, val);

    kuksa_v2_buffer_t buf = { NULL, 0 };
    CHECK(kuksa_v2_datapoint_serialize(dp, &buf));
    CHECK(buf.data != NULL && buf.size > 0);

    kuksa_v2_datapoint_t *dp2 = kuksa_v2_datapoint_create();
    CHECK(kuksa_v2_datapoint_deserialize(dp2, buf.data, buf.size));
    CHECK(kuksa_v2_datapoint_has_timestamp(dp2));
    kuksa_v2_timestamp_t ts2 = kuksa_v2_datapoint_get_timestamp(dp2);
    CHECK(ts2.seconds == 1735050000LL && ts2.nanos == 123456789);
    CHECK(kuksa_v2_datapoint_has_value(dp2));
    CHECK(fabsf(kuksa_v2_value_get_float(kuksa_v2_datapoint_get_value(dp2)) - 88.5f) < 1e-6f);
    kuksa_v2_buffer_free(&buf);

    /* Metadata roundtrip */
    kuksa_v2_metadata_t *meta = kuksa_v2_metadata_create();
    kuksa_v2_metadata_set_path(meta, "Vehicle.Speed");
    kuksa_v2_metadata_set_id(meta, 7);
    kuksa_v2_metadata_set_data_type(meta, KUKSA_V2_DATA_TYPE_FLOAT);
    kuksa_v2_metadata_set_entry_type(meta, KUKSA_V2_ENTRY_TYPE_SENSOR);
    kuksa_v2_metadata_set_unit(meta, "km/h");
    kuksa_v2_sample_interval_t *si = kuksa_v2_sample_interval_create();
    kuksa_v2_sample_interval_set_interval_ms(si, 50);
    kuksa_v2_metadata_set_min_sample_interval(meta, si);
    CHECK(kuksa_v2_metadata_serialize(meta, &buf));
    kuksa_v2_metadata_t *meta2 = kuksa_v2_metadata_create();
    CHECK(kuksa_v2_metadata_deserialize(meta2, buf.data, buf.size));
    CHECK(strcmp(kuksa_v2_metadata_get_path(meta2), "Vehicle.Speed") == 0);
    CHECK(kuksa_v2_metadata_get_id(meta2) == 7);
    CHECK(kuksa_v2_metadata_get_data_type(meta2) == KUKSA_V2_DATA_TYPE_FLOAT);
    CHECK(kuksa_v2_metadata_get_entry_type(meta2) == KUKSA_V2_ENTRY_TYPE_SENSOR);
    CHECK(strcmp(kuksa_v2_metadata_get_unit(meta2), "km/h") == 0);
    CHECK(kuksa_v2_sample_interval_get_interval_ms(kuksa_v2_metadata_get_min_sample_interval(meta2)) == 50);
    kuksa_v2_buffer_free(&buf);

    /* SubscribeResponse map */
    kuksa_v2_subscribe_response_t *sub_resp = kuksa_v2_subscribe_response_create();
    kuksa_v2_subscribe_response_set_entry(sub_resp, "Vehicle.Speed", dp);
    CHECK(kuksa_v2_subscribe_response_entries_size(sub_resp) == 1);
    CHECK(kuksa_v2_subscribe_response_find_entry(sub_resp, "Vehicle.Speed") != NULL);
    map_count_ctx_t ctx = { 0, 0, NULL };
    kuksa_v2_subscribe_response_foreach_entry(sub_resp, count_str_dp, &ctx);
    CHECK(ctx.count == 1 && strcmp(ctx.last_str_key, "Vehicle.Speed") == 0);
    CHECK(kuksa_v2_subscribe_response_erase_entry(sub_resp, "Vehicle.Speed"));
    CHECK(kuksa_v2_subscribe_response_entries_size(sub_resp) == 0);

    /* PublishValuesRequest / Response maps */
    kuksa_v2_publish_values_request_t *pub_req = kuksa_v2_publish_values_request_create();
    kuksa_v2_publish_values_request_set_request_id(pub_req, 11);
    kuksa_v2_publish_values_request_set_data_point(pub_req, 42, dp);
    ctx.count = 0;
    ctx.last_key = 0;
    kuksa_v2_publish_values_request_foreach_data_point(pub_req, count_i32_dp, &ctx);
    CHECK(ctx.count == 1 && ctx.last_key == 42);

    kuksa_v2_publish_values_response_t *pub_resp = kuksa_v2_publish_values_response_create();
    kuksa_v2_error_t *err = kuksa_v2_error_create();
    kuksa_v2_error_set_code(err, KUKSA_V2_ERROR_CODE_NOT_FOUND);
    kuksa_v2_error_set_message(err, "missing");
    kuksa_v2_publish_values_response_set_status(pub_resp, 42, err);
    ctx.count = 0;
    kuksa_v2_publish_values_response_foreach_status(pub_resp, count_i32_err, &ctx);
    CHECK(ctx.count == 1 && ctx.last_key == 42);
    CHECK(kuksa_v2_error_get_code(kuksa_v2_publish_values_response_find_status(pub_resp, 42)) == KUKSA_V2_ERROR_CODE_NOT_FOUND);

    /* UpdateFilterRequest map including NULL default filter */
    kuksa_v2_update_filter_request_t *ufr = kuksa_v2_update_filter_request_create();
    kuksa_v2_update_filter_request_set_filter(ufr, 99, NULL);
    ctx.count = 0;
    kuksa_v2_update_filter_request_foreach_filter(ufr, count_i32_filter, &ctx);
    CHECK(ctx.count == 1 && ctx.last_key == 99);

    /* OpenProviderStreamRequest / Response oneof */
    kuksa_v2_open_provider_stream_request_t *opr = kuksa_v2_open_provider_stream_request_create();
    kuksa_v2_provider_error_indication_t *pei = kuksa_v2_provider_error_indication_create();
    kuksa_v2_provider_error_indication_set_provider_error(pei, KUKSA_V2_PROVIDER_ERROR_CODE_OVERLOAD);
    kuksa_v2_open_provider_stream_request_set_provider_error_indication(opr, pei);
    CHECK(kuksa_v2_open_provider_stream_request_get_case(opr) == KUKSA_V2_PROVIDER_REQ_PROVIDER_ERROR_INDICATION);
    CHECK(kuksa_v2_provider_error_indication_get_provider_error(
        kuksa_v2_open_provider_stream_request_get_provider_error_indication(opr)) == KUKSA_V2_PROVIDER_ERROR_CODE_OVERLOAD);

    /* Empty message serialize/deserialize */
    kuksa_v2_get_server_info_request_t *empty = kuksa_v2_get_server_info_request_create();
    CHECK(kuksa_v2_get_server_info_request_serialize(empty, &buf));
    CHECK(buf.data == NULL && buf.size == 0);
    CHECK(kuksa_v2_get_server_info_request_deserialize(empty, NULL, 0));

    /* Status helpers & NULL safety */
    CHECK(strcmp(kuksa_v2_grpc_status_code_name(KUKSA_V2_GRPC_NOT_FOUND), "NOT_FOUND") == 0);
    kuksa_v2_status_t status = { KUKSA_V2_GRPC_OK, NULL };
    CHECK(!kuksa_v2_client_get_server_info(NULL, empty, NULL, NULL, &status));
    CHECK(status.code == KUKSA_V2_GRPC_INVALID_ARGUMENT);
    CHECK(status.message != NULL);
    kuksa_v2_status_clear(&status);
    CHECK(status.code == KUKSA_V2_GRPC_OK && status.message == NULL);

    kuksa_v2_datapoint_destroy(NULL);
    CHECK(kuksa_v2_value_get_case(NULL) == KUKSA_V2_VALUE_NOT_SET);
    CHECK(!kuksa_v2_datapoint_deserialize(dp2, NULL, 4));

    kuksa_v2_get_server_info_request_destroy(empty);
    kuksa_v2_provider_error_indication_destroy(pei);
    kuksa_v2_open_provider_stream_request_destroy(opr);
    kuksa_v2_update_filter_request_destroy(ufr);
    kuksa_v2_error_destroy(err);
    kuksa_v2_publish_values_response_destroy(pub_resp);
    kuksa_v2_publish_values_request_destroy(pub_req);
    kuksa_v2_subscribe_response_destroy(sub_resp);
    kuksa_v2_sample_interval_destroy(si);
    kuksa_v2_metadata_destroy(meta2);
    kuksa_v2_metadata_destroy(meta);
    kuksa_v2_datapoint_destroy(dp2);
    kuksa_v2_value_destroy(val);
    kuksa_v2_datapoint_destroy(dp);
}

int main(void) {
    test_value_all_variants();
    test_messages_and_serialization();
    printf("test_c_api: all ISO C11 tests passed\n");
    return 0;
}
