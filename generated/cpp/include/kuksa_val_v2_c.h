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

#ifndef KUKSA_VAL_V2_C_H_
#define KUKSA_VAL_V2_C_H_

/*
 * C-ABI wrapper around the generated C++ Protobuf and gRPC bindings for
 * kuksa.val.v2 (kuksa/val/v2/types.proto and kuksa/val/v2/val.proto).
 *
 * Standard protoc C++ outputs (*.pb.h, *.grpc.pb.h) cannot be included from C
 * directly. This header exposes an opaque-handle, extern "C" API compatible
 * with ISO C11+ and C++17+.
 */

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#if defined(_WIN32) || defined(__CYGWIN__)
#  if defined(KUKSA_V2_C_BUILDING_SHARED)
#    define KUKSA_V2_API __declspec(dllexport)
#  elif defined(KUKSA_V2_C_USE_SHARED)
#    define KUKSA_V2_API __declspec(dllimport)
#  else
#    define KUKSA_V2_API
#  endif
#elif defined(__GNUC__) || defined(__clang__)
#  define KUKSA_V2_API __attribute__((visibility("default")))
#else
#  define KUKSA_V2_API
#endif

#ifdef __cplusplus
extern "C" {
#endif

/* ============================================================================
 * Common types, status codes, and memory helpers
 * ============================================================================ */

typedef struct kuksa_v2_buffer {
    uint8_t *data;
    size_t size;
} kuksa_v2_buffer_t;

KUKSA_V2_API void kuksa_v2_buffer_free(kuksa_v2_buffer_t *buf);

typedef struct kuksa_v2_timestamp {
    int64_t seconds;
    int32_t nanos;
} kuksa_v2_timestamp_t;

typedef enum kuksa_v2_grpc_status_code {
    KUKSA_V2_GRPC_OK = 0,
    KUKSA_V2_GRPC_CANCELLED = 1,
    KUKSA_V2_GRPC_UNKNOWN = 2,
    KUKSA_V2_GRPC_INVALID_ARGUMENT = 3,
    KUKSA_V2_GRPC_DEADLINE_EXCEEDED = 4,
    KUKSA_V2_GRPC_NOT_FOUND = 5,
    KUKSA_V2_GRPC_ALREADY_EXISTS = 6,
    KUKSA_V2_GRPC_PERMISSION_DENIED = 7,
    KUKSA_V2_GRPC_RESOURCE_EXHAUSTED = 8,
    KUKSA_V2_GRPC_FAILED_PRECONDITION = 9,
    KUKSA_V2_GRPC_ABORTED = 10,
    KUKSA_V2_GRPC_OUT_OF_RANGE = 11,
    KUKSA_V2_GRPC_UNIMPLEMENTED = 12,
    KUKSA_V2_GRPC_INTERNAL = 13,
    KUKSA_V2_GRPC_UNAVAILABLE = 14,
    KUKSA_V2_GRPC_DATA_LOSS = 15,
    KUKSA_V2_GRPC_UNAUTHENTICATED = 16
} kuksa_v2_grpc_status_code_t;

typedef struct kuksa_v2_status {
    kuksa_v2_grpc_status_code_t code;
    char *message; /* Owned when non-NULL; release with kuksa_v2_status_clear(). */
} kuksa_v2_status_t;

KUKSA_V2_API void kuksa_v2_status_clear(kuksa_v2_status_t *status);
KUKSA_V2_API const char *kuksa_v2_grpc_status_code_name(kuksa_v2_grpc_status_code_t code);

/* ============================================================================
 * Protobuf enums from kuksa/val/v2/types.proto
 * ============================================================================ */

typedef enum kuksa_v2_filter_error {
    KUKSA_V2_FILTER_ERROR_CODE_UNSPECIFIED = 0,
    /* Preserves exact spelling from kuksa/val/v2/types.proto. */
    KUKSA_V2_FILTER_ERROR_CODE_UNKNOWN_SINGAL_ID = 1
} kuksa_v2_filter_error_t;

typedef enum kuksa_v2_provider_error {
    KUKSA_V2_PROVIDER_ERROR_CODE_UNSPECIFIED = 0,
    KUKSA_V2_PROVIDER_ERROR_CODE_NETWORK_ERROR = 1,
    KUKSA_V2_PROVIDER_ERROR_CODE_OVERLOAD = 2
} kuksa_v2_provider_error_t;

typedef enum kuksa_v2_error_code {
    KUKSA_V2_ERROR_CODE_UNSPECIFIED = 0,
    KUKSA_V2_ERROR_CODE_OK = 1,
    KUKSA_V2_ERROR_CODE_INVALID_ARGUMENT = 2,
    KUKSA_V2_ERROR_CODE_NOT_FOUND = 3,
    KUKSA_V2_ERROR_CODE_PERMISSION_DENIED = 4
} kuksa_v2_error_code_t;

typedef enum kuksa_v2_data_type {
    KUKSA_V2_DATA_TYPE_UNSPECIFIED = 0,
    KUKSA_V2_DATA_TYPE_STRING = 1,
    KUKSA_V2_DATA_TYPE_BOOLEAN = 2,
    KUKSA_V2_DATA_TYPE_INT8 = 3,
    KUKSA_V2_DATA_TYPE_INT16 = 4,
    KUKSA_V2_DATA_TYPE_INT32 = 5,
    KUKSA_V2_DATA_TYPE_INT64 = 6,
    KUKSA_V2_DATA_TYPE_UINT8 = 7,
    KUKSA_V2_DATA_TYPE_UINT16 = 8,
    KUKSA_V2_DATA_TYPE_UINT32 = 9,
    KUKSA_V2_DATA_TYPE_UINT64 = 10,
    KUKSA_V2_DATA_TYPE_FLOAT = 11,
    KUKSA_V2_DATA_TYPE_DOUBLE = 12,
    KUKSA_V2_DATA_TYPE_TIMESTAMP = 13,
    KUKSA_V2_DATA_TYPE_STRING_ARRAY = 20,
    KUKSA_V2_DATA_TYPE_BOOLEAN_ARRAY = 21,
    KUKSA_V2_DATA_TYPE_INT8_ARRAY = 22,
    KUKSA_V2_DATA_TYPE_INT16_ARRAY = 23,
    KUKSA_V2_DATA_TYPE_INT32_ARRAY = 24,
    KUKSA_V2_DATA_TYPE_INT64_ARRAY = 25,
    KUKSA_V2_DATA_TYPE_UINT8_ARRAY = 26,
    KUKSA_V2_DATA_TYPE_UINT16_ARRAY = 27,
    KUKSA_V2_DATA_TYPE_UINT32_ARRAY = 28,
    KUKSA_V2_DATA_TYPE_UINT64_ARRAY = 29,
    KUKSA_V2_DATA_TYPE_FLOAT_ARRAY = 30,
    KUKSA_V2_DATA_TYPE_DOUBLE_ARRAY = 31,
    KUKSA_V2_DATA_TYPE_TIMESTAMP_ARRAY = 32
} kuksa_v2_data_type_t;

typedef enum kuksa_v2_entry_type {
    KUKSA_V2_ENTRY_TYPE_UNSPECIFIED = 0,
    KUKSA_V2_ENTRY_TYPE_ATTRIBUTE = 1,
    KUKSA_V2_ENTRY_TYPE_SENSOR = 2,
    KUKSA_V2_ENTRY_TYPE_ACTUATOR = 3
} kuksa_v2_entry_type_t;

/* oneof discriminants */

typedef enum kuksa_v2_value_case {
    KUKSA_V2_VALUE_NOT_SET = 0,
    KUKSA_V2_VALUE_STRING = 11,
    KUKSA_V2_VALUE_BOOL = 12,
    KUKSA_V2_VALUE_INT32 = 13,
    KUKSA_V2_VALUE_INT64 = 14,
    KUKSA_V2_VALUE_UINT32 = 15,
    KUKSA_V2_VALUE_UINT64 = 16,
    KUKSA_V2_VALUE_FLOAT = 17,
    KUKSA_V2_VALUE_DOUBLE = 18,
    KUKSA_V2_VALUE_STRING_ARRAY = 21,
    KUKSA_V2_VALUE_BOOL_ARRAY = 22,
    KUKSA_V2_VALUE_INT32_ARRAY = 23,
    KUKSA_V2_VALUE_INT64_ARRAY = 24,
    KUKSA_V2_VALUE_UINT32_ARRAY = 25,
    KUKSA_V2_VALUE_UINT64_ARRAY = 26,
    KUKSA_V2_VALUE_FLOAT_ARRAY = 27,
    KUKSA_V2_VALUE_DOUBLE_ARRAY = 28
} kuksa_v2_value_case_t;

typedef enum kuksa_v2_signal_id_case {
    KUKSA_V2_SIGNAL_ID_NOT_SET = 0,
    KUKSA_V2_SIGNAL_ID_ID = 1,
    KUKSA_V2_SIGNAL_ID_PATH = 2
} kuksa_v2_signal_id_case_t;

typedef enum kuksa_v2_provider_stream_request_case {
    KUKSA_V2_PROVIDER_REQ_NOT_SET = 0,
    KUKSA_V2_PROVIDER_REQ_PROVIDE_ACTUATION = 1,
    KUKSA_V2_PROVIDER_REQ_PUBLISH_VALUES = 2,
    KUKSA_V2_PROVIDER_REQ_BATCH_ACTUATE_STREAM_RESPONSE = 3,
    KUKSA_V2_PROVIDER_REQ_PROVIDE_SIGNAL = 4,
    KUKSA_V2_PROVIDER_REQ_UPDATE_FILTER_RESPONSE = 5,
    KUKSA_V2_PROVIDER_REQ_GET_PROVIDER_VALUE_RESPONSE = 6,
    KUKSA_V2_PROVIDER_REQ_PROVIDER_ERROR_INDICATION = 7
} kuksa_v2_provider_stream_request_case_t;

typedef enum kuksa_v2_provider_stream_response_case {
    KUKSA_V2_PROVIDER_RESP_NOT_SET = 0,
    KUKSA_V2_PROVIDER_RESP_PROVIDE_ACTUATION = 1,
    KUKSA_V2_PROVIDER_RESP_PUBLISH_VALUES = 2,
    KUKSA_V2_PROVIDER_RESP_BATCH_ACTUATE_STREAM_REQUEST = 3,
    KUKSA_V2_PROVIDER_RESP_PROVIDE_SIGNAL = 4,
    KUKSA_V2_PROVIDER_RESP_UPDATE_FILTER_REQUEST = 5,
    KUKSA_V2_PROVIDER_RESP_GET_PROVIDER_VALUE_REQUEST = 6
} kuksa_v2_provider_stream_response_case_t;

/* ============================================================================
 * Opaque message handles
 * ============================================================================ */

/* types.proto */
typedef struct kuksa_v2_datapoint kuksa_v2_datapoint_t;
typedef struct kuksa_v2_value kuksa_v2_value_t;
typedef struct kuksa_v2_sample_interval kuksa_v2_sample_interval_t;
typedef struct kuksa_v2_filter kuksa_v2_filter_t;
typedef struct kuksa_v2_signal_id kuksa_v2_signal_id_t;
typedef struct kuksa_v2_error kuksa_v2_error_t;
typedef struct kuksa_v2_metadata kuksa_v2_metadata_t;

/* val.proto */
typedef struct kuksa_v2_get_value_request kuksa_v2_get_value_request_t;
typedef struct kuksa_v2_get_value_response kuksa_v2_get_value_response_t;
typedef struct kuksa_v2_get_values_request kuksa_v2_get_values_request_t;
typedef struct kuksa_v2_get_values_response kuksa_v2_get_values_response_t;
typedef struct kuksa_v2_subscribe_request kuksa_v2_subscribe_request_t;
typedef struct kuksa_v2_subscribe_response kuksa_v2_subscribe_response_t;
typedef struct kuksa_v2_subscribe_by_id_request kuksa_v2_subscribe_by_id_request_t;
typedef struct kuksa_v2_subscribe_by_id_response kuksa_v2_subscribe_by_id_response_t;
typedef struct kuksa_v2_actuate_request kuksa_v2_actuate_request_t;
typedef struct kuksa_v2_actuate_response kuksa_v2_actuate_response_t;
typedef struct kuksa_v2_batch_actuate_request kuksa_v2_batch_actuate_request_t;
typedef struct kuksa_v2_batch_actuate_response kuksa_v2_batch_actuate_response_t;
typedef struct kuksa_v2_list_metadata_request kuksa_v2_list_metadata_request_t;
typedef struct kuksa_v2_list_metadata_response kuksa_v2_list_metadata_response_t;
typedef struct kuksa_v2_publish_value_request kuksa_v2_publish_value_request_t;
typedef struct kuksa_v2_publish_value_response kuksa_v2_publish_value_response_t;
typedef struct kuksa_v2_publish_values_request kuksa_v2_publish_values_request_t;
typedef struct kuksa_v2_publish_values_response kuksa_v2_publish_values_response_t;
typedef struct kuksa_v2_provide_actuation_request kuksa_v2_provide_actuation_request_t;
typedef struct kuksa_v2_provide_actuation_response kuksa_v2_provide_actuation_response_t;
typedef struct kuksa_v2_provide_signal_request kuksa_v2_provide_signal_request_t;
typedef struct kuksa_v2_provide_signal_response kuksa_v2_provide_signal_response_t;
typedef struct kuksa_v2_batch_actuate_stream_request kuksa_v2_batch_actuate_stream_request_t;
typedef struct kuksa_v2_batch_actuate_stream_response kuksa_v2_batch_actuate_stream_response_t;
typedef struct kuksa_v2_update_filter_request kuksa_v2_update_filter_request_t;
typedef struct kuksa_v2_update_filter_response kuksa_v2_update_filter_response_t;
typedef struct kuksa_v2_provider_error_indication kuksa_v2_provider_error_indication_t;
typedef struct kuksa_v2_get_provider_value_request kuksa_v2_get_provider_value_request_t;
typedef struct kuksa_v2_get_provider_value_response kuksa_v2_get_provider_value_response_t;
typedef struct kuksa_v2_open_provider_stream_request kuksa_v2_open_provider_stream_request_t;
typedef struct kuksa_v2_open_provider_stream_response kuksa_v2_open_provider_stream_response_t;
typedef struct kuksa_v2_get_server_info_request kuksa_v2_get_server_info_request_t;
typedef struct kuksa_v2_get_server_info_response kuksa_v2_get_server_info_response_t;

/* gRPC client and stream handles */
typedef struct kuksa_v2_client kuksa_v2_client_t;
typedef struct kuksa_v2_subscribe_stream kuksa_v2_subscribe_stream_t;
typedef struct kuksa_v2_subscribe_by_id_stream kuksa_v2_subscribe_by_id_stream_t;
typedef struct kuksa_v2_actuate_stream kuksa_v2_actuate_stream_t;
typedef struct kuksa_v2_provider_stream kuksa_v2_provider_stream_t;

/* Map iteration callbacks: return true to continue, false to stop early. */
typedef bool (*kuksa_v2_string_datapoint_cb)(const char *key, const kuksa_v2_datapoint_t *value, void *user_data);
typedef bool (*kuksa_v2_int32_datapoint_cb)(int32_t key, const kuksa_v2_datapoint_t *value, void *user_data);
typedef bool (*kuksa_v2_int32_error_cb)(int32_t key, const kuksa_v2_error_t *value, void *user_data);
typedef bool (*kuksa_v2_int32_sample_interval_cb)(int32_t key, const kuksa_v2_sample_interval_t *value, void *user_data);
typedef bool (*kuksa_v2_int32_filter_cb)(int32_t key, const kuksa_v2_filter_t *value, void *user_data);

/* Lifecycle & wire serialization declarations for every message type. */
#define KUKSA_V2_DECLARE_MSG_COMMON(name) \
    KUKSA_V2_API name##_t *name##_create(void); \
    KUKSA_V2_API void name##_destroy(name##_t *msg); \
    KUKSA_V2_API void name##_clear(name##_t *msg); \
    KUKSA_V2_API bool name##_serialize(const name##_t *msg, kuksa_v2_buffer_t *out); \
    KUKSA_V2_API bool name##_deserialize(name##_t *msg, const uint8_t *data, size_t size)

/* types.proto messages */
KUKSA_V2_DECLARE_MSG_COMMON(kuksa_v2_datapoint);
KUKSA_V2_DECLARE_MSG_COMMON(kuksa_v2_value);
KUKSA_V2_DECLARE_MSG_COMMON(kuksa_v2_sample_interval);
KUKSA_V2_DECLARE_MSG_COMMON(kuksa_v2_filter);
KUKSA_V2_DECLARE_MSG_COMMON(kuksa_v2_signal_id);
KUKSA_V2_DECLARE_MSG_COMMON(kuksa_v2_error);
KUKSA_V2_DECLARE_MSG_COMMON(kuksa_v2_metadata);

/* val.proto messages */
KUKSA_V2_DECLARE_MSG_COMMON(kuksa_v2_get_value_request);
KUKSA_V2_DECLARE_MSG_COMMON(kuksa_v2_get_value_response);
KUKSA_V2_DECLARE_MSG_COMMON(kuksa_v2_get_values_request);
KUKSA_V2_DECLARE_MSG_COMMON(kuksa_v2_get_values_response);
KUKSA_V2_DECLARE_MSG_COMMON(kuksa_v2_subscribe_request);
KUKSA_V2_DECLARE_MSG_COMMON(kuksa_v2_subscribe_response);
KUKSA_V2_DECLARE_MSG_COMMON(kuksa_v2_subscribe_by_id_request);
KUKSA_V2_DECLARE_MSG_COMMON(kuksa_v2_subscribe_by_id_response);
KUKSA_V2_DECLARE_MSG_COMMON(kuksa_v2_actuate_request);
KUKSA_V2_DECLARE_MSG_COMMON(kuksa_v2_actuate_response);
KUKSA_V2_DECLARE_MSG_COMMON(kuksa_v2_batch_actuate_request);
KUKSA_V2_DECLARE_MSG_COMMON(kuksa_v2_batch_actuate_response);
KUKSA_V2_DECLARE_MSG_COMMON(kuksa_v2_list_metadata_request);
KUKSA_V2_DECLARE_MSG_COMMON(kuksa_v2_list_metadata_response);
KUKSA_V2_DECLARE_MSG_COMMON(kuksa_v2_publish_value_request);
KUKSA_V2_DECLARE_MSG_COMMON(kuksa_v2_publish_value_response);
KUKSA_V2_DECLARE_MSG_COMMON(kuksa_v2_publish_values_request);
KUKSA_V2_DECLARE_MSG_COMMON(kuksa_v2_publish_values_response);
KUKSA_V2_DECLARE_MSG_COMMON(kuksa_v2_provide_actuation_request);
KUKSA_V2_DECLARE_MSG_COMMON(kuksa_v2_provide_actuation_response);
KUKSA_V2_DECLARE_MSG_COMMON(kuksa_v2_provide_signal_request);
KUKSA_V2_DECLARE_MSG_COMMON(kuksa_v2_provide_signal_response);
KUKSA_V2_DECLARE_MSG_COMMON(kuksa_v2_batch_actuate_stream_request);
KUKSA_V2_DECLARE_MSG_COMMON(kuksa_v2_batch_actuate_stream_response);
KUKSA_V2_DECLARE_MSG_COMMON(kuksa_v2_update_filter_request);
KUKSA_V2_DECLARE_MSG_COMMON(kuksa_v2_update_filter_response);
KUKSA_V2_DECLARE_MSG_COMMON(kuksa_v2_provider_error_indication);
KUKSA_V2_DECLARE_MSG_COMMON(kuksa_v2_get_provider_value_request);
KUKSA_V2_DECLARE_MSG_COMMON(kuksa_v2_get_provider_value_response);
KUKSA_V2_DECLARE_MSG_COMMON(kuksa_v2_open_provider_stream_request);
KUKSA_V2_DECLARE_MSG_COMMON(kuksa_v2_open_provider_stream_response);
KUKSA_V2_DECLARE_MSG_COMMON(kuksa_v2_get_server_info_request);
KUKSA_V2_DECLARE_MSG_COMMON(kuksa_v2_get_server_info_response);

#undef KUKSA_V2_DECLARE_MSG_COMMON

/* ============================================================================
 * Field accessors: types.proto
 * Returned pointers (const char *, const kuksa_v2_*_t *, const T *) are
 * borrowed from the parent message and invalidated if the parent is mutated
 * or destroyed. Setter pointer arguments are copied into the message.
 * ============================================================================ */

/* Datapoint */
KUKSA_V2_API bool kuksa_v2_datapoint_has_timestamp(const kuksa_v2_datapoint_t *msg);
KUKSA_V2_API kuksa_v2_timestamp_t kuksa_v2_datapoint_get_timestamp(const kuksa_v2_datapoint_t *msg);
KUKSA_V2_API void kuksa_v2_datapoint_set_timestamp(kuksa_v2_datapoint_t *msg, kuksa_v2_timestamp_t ts);
KUKSA_V2_API void kuksa_v2_datapoint_clear_timestamp(kuksa_v2_datapoint_t *msg);
KUKSA_V2_API bool kuksa_v2_datapoint_has_value(const kuksa_v2_datapoint_t *msg);
KUKSA_V2_API const kuksa_v2_value_t *kuksa_v2_datapoint_get_value(const kuksa_v2_datapoint_t *msg);
KUKSA_V2_API void kuksa_v2_datapoint_set_value(kuksa_v2_datapoint_t *msg, const kuksa_v2_value_t *value);
KUKSA_V2_API void kuksa_v2_datapoint_clear_value(kuksa_v2_datapoint_t *msg);

/* Value */
KUKSA_V2_API kuksa_v2_value_case_t kuksa_v2_value_get_case(const kuksa_v2_value_t *msg);

KUKSA_V2_API void kuksa_v2_value_set_string(kuksa_v2_value_t *msg, const char *value);
KUKSA_V2_API const char *kuksa_v2_value_get_string(const kuksa_v2_value_t *msg);

KUKSA_V2_API void kuksa_v2_value_set_bool(kuksa_v2_value_t *msg, bool value);
KUKSA_V2_API bool kuksa_v2_value_get_bool(const kuksa_v2_value_t *msg);

KUKSA_V2_API void kuksa_v2_value_set_int32(kuksa_v2_value_t *msg, int32_t value);
KUKSA_V2_API int32_t kuksa_v2_value_get_int32(const kuksa_v2_value_t *msg);

KUKSA_V2_API void kuksa_v2_value_set_int64(kuksa_v2_value_t *msg, int64_t value);
KUKSA_V2_API int64_t kuksa_v2_value_get_int64(const kuksa_v2_value_t *msg);

KUKSA_V2_API void kuksa_v2_value_set_uint32(kuksa_v2_value_t *msg, uint32_t value);
KUKSA_V2_API uint32_t kuksa_v2_value_get_uint32(const kuksa_v2_value_t *msg);

KUKSA_V2_API void kuksa_v2_value_set_uint64(kuksa_v2_value_t *msg, uint64_t value);
KUKSA_V2_API uint64_t kuksa_v2_value_get_uint64(const kuksa_v2_value_t *msg);

KUKSA_V2_API void kuksa_v2_value_set_float(kuksa_v2_value_t *msg, float value);
KUKSA_V2_API float kuksa_v2_value_get_float(const kuksa_v2_value_t *msg);

KUKSA_V2_API void kuksa_v2_value_set_double(kuksa_v2_value_t *msg, double value);
KUKSA_V2_API double kuksa_v2_value_get_double(const kuksa_v2_value_t *msg);

KUKSA_V2_API void kuksa_v2_value_set_string_array(kuksa_v2_value_t *msg, const char *const *values, size_t count);
KUKSA_V2_API size_t kuksa_v2_value_get_string_array_size(const kuksa_v2_value_t *msg);
KUKSA_V2_API const char *kuksa_v2_value_get_string_array_at(const kuksa_v2_value_t *msg, size_t index);

KUKSA_V2_API void kuksa_v2_value_set_bool_array(kuksa_v2_value_t *msg, const bool *values, size_t count);
KUKSA_V2_API size_t kuksa_v2_value_get_bool_array_size(const kuksa_v2_value_t *msg);
KUKSA_V2_API bool kuksa_v2_value_get_bool_array_at(const kuksa_v2_value_t *msg, size_t index);

KUKSA_V2_API void kuksa_v2_value_set_int32_array(kuksa_v2_value_t *msg, const int32_t *values, size_t count);
KUKSA_V2_API const int32_t *kuksa_v2_value_get_int32_array(const kuksa_v2_value_t *msg, size_t *out_count);

KUKSA_V2_API void kuksa_v2_value_set_int64_array(kuksa_v2_value_t *msg, const int64_t *values, size_t count);
KUKSA_V2_API const int64_t *kuksa_v2_value_get_int64_array(const kuksa_v2_value_t *msg, size_t *out_count);

KUKSA_V2_API void kuksa_v2_value_set_uint32_array(kuksa_v2_value_t *msg, const uint32_t *values, size_t count);
KUKSA_V2_API const uint32_t *kuksa_v2_value_get_uint32_array(const kuksa_v2_value_t *msg, size_t *out_count);

KUKSA_V2_API void kuksa_v2_value_set_uint64_array(kuksa_v2_value_t *msg, const uint64_t *values, size_t count);
KUKSA_V2_API const uint64_t *kuksa_v2_value_get_uint64_array(const kuksa_v2_value_t *msg, size_t *out_count);

KUKSA_V2_API void kuksa_v2_value_set_float_array(kuksa_v2_value_t *msg, const float *values, size_t count);
KUKSA_V2_API const float *kuksa_v2_value_get_float_array(const kuksa_v2_value_t *msg, size_t *out_count);

KUKSA_V2_API void kuksa_v2_value_set_double_array(kuksa_v2_value_t *msg, const double *values, size_t count);
KUKSA_V2_API const double *kuksa_v2_value_get_double_array(const kuksa_v2_value_t *msg, size_t *out_count);

/* SampleInterval */
KUKSA_V2_API uint32_t kuksa_v2_sample_interval_get_interval_ms(const kuksa_v2_sample_interval_t *msg);
KUKSA_V2_API void kuksa_v2_sample_interval_set_interval_ms(kuksa_v2_sample_interval_t *msg, uint32_t interval_ms);

/* Filter */
KUKSA_V2_API uint32_t kuksa_v2_filter_get_duration_ms(const kuksa_v2_filter_t *msg);
KUKSA_V2_API void kuksa_v2_filter_set_duration_ms(kuksa_v2_filter_t *msg, uint32_t duration_ms);
KUKSA_V2_API bool kuksa_v2_filter_has_min_sample_interval(const kuksa_v2_filter_t *msg);
KUKSA_V2_API const kuksa_v2_sample_interval_t *kuksa_v2_filter_get_min_sample_interval(const kuksa_v2_filter_t *msg);
KUKSA_V2_API void kuksa_v2_filter_set_min_sample_interval(kuksa_v2_filter_t *msg, const kuksa_v2_sample_interval_t *interval);

/* SignalID */
KUKSA_V2_API kuksa_v2_signal_id_case_t kuksa_v2_signal_id_get_case(const kuksa_v2_signal_id_t *msg);
KUKSA_V2_API int32_t kuksa_v2_signal_id_get_id(const kuksa_v2_signal_id_t *msg);
KUKSA_V2_API void kuksa_v2_signal_id_set_id(kuksa_v2_signal_id_t *msg, int32_t id);
KUKSA_V2_API const char *kuksa_v2_signal_id_get_path(const kuksa_v2_signal_id_t *msg);
KUKSA_V2_API void kuksa_v2_signal_id_set_path(kuksa_v2_signal_id_t *msg, const char *path);

/* Error */
KUKSA_V2_API kuksa_v2_error_code_t kuksa_v2_error_get_code(const kuksa_v2_error_t *msg);
KUKSA_V2_API void kuksa_v2_error_set_code(kuksa_v2_error_t *msg, kuksa_v2_error_code_t code);
KUKSA_V2_API const char *kuksa_v2_error_get_message(const kuksa_v2_error_t *msg);
KUKSA_V2_API void kuksa_v2_error_set_message(kuksa_v2_error_t *msg, const char *message);

/* Metadata */
KUKSA_V2_API const char *kuksa_v2_metadata_get_path(const kuksa_v2_metadata_t *msg);
KUKSA_V2_API void kuksa_v2_metadata_set_path(kuksa_v2_metadata_t *msg, const char *path);
KUKSA_V2_API int32_t kuksa_v2_metadata_get_id(const kuksa_v2_metadata_t *msg);
KUKSA_V2_API void kuksa_v2_metadata_set_id(kuksa_v2_metadata_t *msg, int32_t id);
KUKSA_V2_API kuksa_v2_data_type_t kuksa_v2_metadata_get_data_type(const kuksa_v2_metadata_t *msg);
KUKSA_V2_API void kuksa_v2_metadata_set_data_type(kuksa_v2_metadata_t *msg, kuksa_v2_data_type_t data_type);
KUKSA_V2_API kuksa_v2_entry_type_t kuksa_v2_metadata_get_entry_type(const kuksa_v2_metadata_t *msg);
KUKSA_V2_API void kuksa_v2_metadata_set_entry_type(kuksa_v2_metadata_t *msg, kuksa_v2_entry_type_t entry_type);
KUKSA_V2_API const char *kuksa_v2_metadata_get_description(const kuksa_v2_metadata_t *msg);
KUKSA_V2_API void kuksa_v2_metadata_set_description(kuksa_v2_metadata_t *msg, const char *description);
KUKSA_V2_API const char *kuksa_v2_metadata_get_comment(const kuksa_v2_metadata_t *msg);
KUKSA_V2_API void kuksa_v2_metadata_set_comment(kuksa_v2_metadata_t *msg, const char *comment);
KUKSA_V2_API const char *kuksa_v2_metadata_get_deprecation(const kuksa_v2_metadata_t *msg);
KUKSA_V2_API void kuksa_v2_metadata_set_deprecation(kuksa_v2_metadata_t *msg, const char *deprecation);
KUKSA_V2_API const char *kuksa_v2_metadata_get_unit(const kuksa_v2_metadata_t *msg);
KUKSA_V2_API void kuksa_v2_metadata_set_unit(kuksa_v2_metadata_t *msg, const char *unit);
KUKSA_V2_API bool kuksa_v2_metadata_has_allowed_values(const kuksa_v2_metadata_t *msg);
KUKSA_V2_API const kuksa_v2_value_t *kuksa_v2_metadata_get_allowed_values(const kuksa_v2_metadata_t *msg);
KUKSA_V2_API void kuksa_v2_metadata_set_allowed_values(kuksa_v2_metadata_t *msg, const kuksa_v2_value_t *value);
KUKSA_V2_API bool kuksa_v2_metadata_has_min(const kuksa_v2_metadata_t *msg);
KUKSA_V2_API const kuksa_v2_value_t *kuksa_v2_metadata_get_min(const kuksa_v2_metadata_t *msg);
KUKSA_V2_API void kuksa_v2_metadata_set_min(kuksa_v2_metadata_t *msg, const kuksa_v2_value_t *value);
KUKSA_V2_API bool kuksa_v2_metadata_has_max(const kuksa_v2_metadata_t *msg);
KUKSA_V2_API const kuksa_v2_value_t *kuksa_v2_metadata_get_max(const kuksa_v2_metadata_t *msg);
KUKSA_V2_API void kuksa_v2_metadata_set_max(kuksa_v2_metadata_t *msg, const kuksa_v2_value_t *value);
KUKSA_V2_API bool kuksa_v2_metadata_has_min_sample_interval(const kuksa_v2_metadata_t *msg);
KUKSA_V2_API const kuksa_v2_sample_interval_t *kuksa_v2_metadata_get_min_sample_interval(const kuksa_v2_metadata_t *msg);
KUKSA_V2_API void kuksa_v2_metadata_set_min_sample_interval(kuksa_v2_metadata_t *msg, const kuksa_v2_sample_interval_t *interval);

/* ============================================================================
 * Field accessors: val.proto
 * ============================================================================ */

/* GetValueRequest / GetValueResponse */
KUKSA_V2_API bool kuksa_v2_get_value_request_has_signal_id(const kuksa_v2_get_value_request_t *msg);
KUKSA_V2_API const kuksa_v2_signal_id_t *kuksa_v2_get_value_request_get_signal_id(const kuksa_v2_get_value_request_t *msg);
KUKSA_V2_API void kuksa_v2_get_value_request_set_signal_id(kuksa_v2_get_value_request_t *msg, const kuksa_v2_signal_id_t *signal_id);

KUKSA_V2_API bool kuksa_v2_get_value_response_has_data_point(const kuksa_v2_get_value_response_t *msg);
KUKSA_V2_API const kuksa_v2_datapoint_t *kuksa_v2_get_value_response_get_data_point(const kuksa_v2_get_value_response_t *msg);
KUKSA_V2_API void kuksa_v2_get_value_response_set_data_point(kuksa_v2_get_value_response_t *msg, const kuksa_v2_datapoint_t *data_point);

/* GetValuesRequest / GetValuesResponse */
KUKSA_V2_API size_t kuksa_v2_get_values_request_signal_ids_size(const kuksa_v2_get_values_request_t *msg);
KUKSA_V2_API const kuksa_v2_signal_id_t *kuksa_v2_get_values_request_get_signal_id(const kuksa_v2_get_values_request_t *msg, size_t index);
KUKSA_V2_API void kuksa_v2_get_values_request_add_signal_id(kuksa_v2_get_values_request_t *msg, const kuksa_v2_signal_id_t *signal_id);

KUKSA_V2_API size_t kuksa_v2_get_values_response_data_points_size(const kuksa_v2_get_values_response_t *msg);
KUKSA_V2_API const kuksa_v2_datapoint_t *kuksa_v2_get_values_response_get_data_point(const kuksa_v2_get_values_response_t *msg, size_t index);
KUKSA_V2_API void kuksa_v2_get_values_response_add_data_point(kuksa_v2_get_values_response_t *msg, const kuksa_v2_datapoint_t *data_point);

/* SubscribeRequest / SubscribeResponse */
KUKSA_V2_API size_t kuksa_v2_subscribe_request_signal_paths_size(const kuksa_v2_subscribe_request_t *msg);
KUKSA_V2_API const char *kuksa_v2_subscribe_request_get_signal_path(const kuksa_v2_subscribe_request_t *msg, size_t index);
KUKSA_V2_API void kuksa_v2_subscribe_request_add_signal_path(kuksa_v2_subscribe_request_t *msg, const char *path);
KUKSA_V2_API uint32_t kuksa_v2_subscribe_request_get_buffer_size(const kuksa_v2_subscribe_request_t *msg);
KUKSA_V2_API void kuksa_v2_subscribe_request_set_buffer_size(kuksa_v2_subscribe_request_t *msg, uint32_t buffer_size);
KUKSA_V2_API bool kuksa_v2_subscribe_request_has_filter(const kuksa_v2_subscribe_request_t *msg);
KUKSA_V2_API const kuksa_v2_filter_t *kuksa_v2_subscribe_request_get_filter(const kuksa_v2_subscribe_request_t *msg);
KUKSA_V2_API void kuksa_v2_subscribe_request_set_filter(kuksa_v2_subscribe_request_t *msg, const kuksa_v2_filter_t *filter);

KUKSA_V2_API size_t kuksa_v2_subscribe_response_entries_size(const kuksa_v2_subscribe_response_t *msg);
KUKSA_V2_API const kuksa_v2_datapoint_t *kuksa_v2_subscribe_response_find_entry(const kuksa_v2_subscribe_response_t *msg, const char *path);
KUKSA_V2_API void kuksa_v2_subscribe_response_set_entry(kuksa_v2_subscribe_response_t *msg, const char *path, const kuksa_v2_datapoint_t *data_point);
KUKSA_V2_API bool kuksa_v2_subscribe_response_erase_entry(kuksa_v2_subscribe_response_t *msg, const char *path);
KUKSA_V2_API void kuksa_v2_subscribe_response_foreach_entry(const kuksa_v2_subscribe_response_t *msg, kuksa_v2_string_datapoint_cb cb, void *user_data);

/* SubscribeByIdRequest / SubscribeByIdResponse */
KUKSA_V2_API size_t kuksa_v2_subscribe_by_id_request_signal_ids_size(const kuksa_v2_subscribe_by_id_request_t *msg);
KUKSA_V2_API const int32_t *kuksa_v2_subscribe_by_id_request_get_signal_ids(const kuksa_v2_subscribe_by_id_request_t *msg, size_t *out_count);
KUKSA_V2_API void kuksa_v2_subscribe_by_id_request_add_signal_id(kuksa_v2_subscribe_by_id_request_t *msg, int32_t id);
KUKSA_V2_API uint32_t kuksa_v2_subscribe_by_id_request_get_buffer_size(const kuksa_v2_subscribe_by_id_request_t *msg);
KUKSA_V2_API void kuksa_v2_subscribe_by_id_request_set_buffer_size(kuksa_v2_subscribe_by_id_request_t *msg, uint32_t buffer_size);
KUKSA_V2_API bool kuksa_v2_subscribe_by_id_request_has_filter(const kuksa_v2_subscribe_by_id_request_t *msg);
KUKSA_V2_API const kuksa_v2_filter_t *kuksa_v2_subscribe_by_id_request_get_filter(const kuksa_v2_subscribe_by_id_request_t *msg);
KUKSA_V2_API void kuksa_v2_subscribe_by_id_request_set_filter(kuksa_v2_subscribe_by_id_request_t *msg, const kuksa_v2_filter_t *filter);

KUKSA_V2_API size_t kuksa_v2_subscribe_by_id_response_entries_size(const kuksa_v2_subscribe_by_id_response_t *msg);
KUKSA_V2_API const kuksa_v2_datapoint_t *kuksa_v2_subscribe_by_id_response_find_entry(const kuksa_v2_subscribe_by_id_response_t *msg, int32_t id);
KUKSA_V2_API void kuksa_v2_subscribe_by_id_response_set_entry(kuksa_v2_subscribe_by_id_response_t *msg, int32_t id, const kuksa_v2_datapoint_t *data_point);
KUKSA_V2_API bool kuksa_v2_subscribe_by_id_response_erase_entry(kuksa_v2_subscribe_by_id_response_t *msg, int32_t id);
KUKSA_V2_API void kuksa_v2_subscribe_by_id_response_foreach_entry(const kuksa_v2_subscribe_by_id_response_t *msg, kuksa_v2_int32_datapoint_cb cb, void *user_data);

/* ActuateRequest */
KUKSA_V2_API bool kuksa_v2_actuate_request_has_signal_id(const kuksa_v2_actuate_request_t *msg);
KUKSA_V2_API const kuksa_v2_signal_id_t *kuksa_v2_actuate_request_get_signal_id(const kuksa_v2_actuate_request_t *msg);
KUKSA_V2_API void kuksa_v2_actuate_request_set_signal_id(kuksa_v2_actuate_request_t *msg, const kuksa_v2_signal_id_t *signal_id);
KUKSA_V2_API bool kuksa_v2_actuate_request_has_value(const kuksa_v2_actuate_request_t *msg);
KUKSA_V2_API const kuksa_v2_value_t *kuksa_v2_actuate_request_get_value(const kuksa_v2_actuate_request_t *msg);
KUKSA_V2_API void kuksa_v2_actuate_request_set_value(kuksa_v2_actuate_request_t *msg, const kuksa_v2_value_t *value);

/* BatchActuateRequest */
KUKSA_V2_API size_t kuksa_v2_batch_actuate_request_actuate_requests_size(const kuksa_v2_batch_actuate_request_t *msg);
KUKSA_V2_API const kuksa_v2_actuate_request_t *kuksa_v2_batch_actuate_request_get_actuate_request(const kuksa_v2_batch_actuate_request_t *msg, size_t index);
KUKSA_V2_API void kuksa_v2_batch_actuate_request_add_actuate_request(kuksa_v2_batch_actuate_request_t *msg, const kuksa_v2_actuate_request_t *req);

/* ListMetadataRequest / ListMetadataResponse */
KUKSA_V2_API const char *kuksa_v2_list_metadata_request_get_root(const kuksa_v2_list_metadata_request_t *msg);
KUKSA_V2_API void kuksa_v2_list_metadata_request_set_root(kuksa_v2_list_metadata_request_t *msg, const char *root);
KUKSA_V2_API const char *kuksa_v2_list_metadata_request_get_filter(const kuksa_v2_list_metadata_request_t *msg);
KUKSA_V2_API void kuksa_v2_list_metadata_request_set_filter(kuksa_v2_list_metadata_request_t *msg, const char *filter);

KUKSA_V2_API size_t kuksa_v2_list_metadata_response_metadata_size(const kuksa_v2_list_metadata_response_t *msg);
KUKSA_V2_API const kuksa_v2_metadata_t *kuksa_v2_list_metadata_response_get_metadata(const kuksa_v2_list_metadata_response_t *msg, size_t index);
KUKSA_V2_API void kuksa_v2_list_metadata_response_add_metadata(kuksa_v2_list_metadata_response_t *msg, const kuksa_v2_metadata_t *metadata);

/* PublishValueRequest */
KUKSA_V2_API bool kuksa_v2_publish_value_request_has_signal_id(const kuksa_v2_publish_value_request_t *msg);
KUKSA_V2_API const kuksa_v2_signal_id_t *kuksa_v2_publish_value_request_get_signal_id(const kuksa_v2_publish_value_request_t *msg);
KUKSA_V2_API void kuksa_v2_publish_value_request_set_signal_id(kuksa_v2_publish_value_request_t *msg, const kuksa_v2_signal_id_t *signal_id);
KUKSA_V2_API bool kuksa_v2_publish_value_request_has_data_point(const kuksa_v2_publish_value_request_t *msg);
KUKSA_V2_API const kuksa_v2_datapoint_t *kuksa_v2_publish_value_request_get_data_point(const kuksa_v2_publish_value_request_t *msg);
KUKSA_V2_API void kuksa_v2_publish_value_request_set_data_point(kuksa_v2_publish_value_request_t *msg, const kuksa_v2_datapoint_t *data_point);

/* PublishValuesRequest / PublishValuesResponse */
KUKSA_V2_API uint32_t kuksa_v2_publish_values_request_get_request_id(const kuksa_v2_publish_values_request_t *msg);
KUKSA_V2_API void kuksa_v2_publish_values_request_set_request_id(kuksa_v2_publish_values_request_t *msg, uint32_t request_id);
KUKSA_V2_API size_t kuksa_v2_publish_values_request_data_points_size(const kuksa_v2_publish_values_request_t *msg);
KUKSA_V2_API const kuksa_v2_datapoint_t *kuksa_v2_publish_values_request_find_data_point(const kuksa_v2_publish_values_request_t *msg, int32_t id);
KUKSA_V2_API void kuksa_v2_publish_values_request_set_data_point(kuksa_v2_publish_values_request_t *msg, int32_t id, const kuksa_v2_datapoint_t *data_point);
KUKSA_V2_API bool kuksa_v2_publish_values_request_erase_data_point(kuksa_v2_publish_values_request_t *msg, int32_t id);
KUKSA_V2_API void kuksa_v2_publish_values_request_foreach_data_point(const kuksa_v2_publish_values_request_t *msg, kuksa_v2_int32_datapoint_cb cb, void *user_data);

KUKSA_V2_API uint32_t kuksa_v2_publish_values_response_get_request_id(const kuksa_v2_publish_values_response_t *msg);
KUKSA_V2_API void kuksa_v2_publish_values_response_set_request_id(kuksa_v2_publish_values_response_t *msg, uint32_t request_id);
KUKSA_V2_API size_t kuksa_v2_publish_values_response_status_size(const kuksa_v2_publish_values_response_t *msg);
KUKSA_V2_API const kuksa_v2_error_t *kuksa_v2_publish_values_response_find_status(const kuksa_v2_publish_values_response_t *msg, int32_t id);
KUKSA_V2_API void kuksa_v2_publish_values_response_set_status(kuksa_v2_publish_values_response_t *msg, int32_t id, const kuksa_v2_error_t *error);
KUKSA_V2_API bool kuksa_v2_publish_values_response_erase_status(kuksa_v2_publish_values_response_t *msg, int32_t id);
KUKSA_V2_API void kuksa_v2_publish_values_response_foreach_status(const kuksa_v2_publish_values_response_t *msg, kuksa_v2_int32_error_cb cb, void *user_data);

/* ProvideActuationRequest */
KUKSA_V2_API size_t kuksa_v2_provide_actuation_request_actuator_identifiers_size(const kuksa_v2_provide_actuation_request_t *msg);
KUKSA_V2_API const kuksa_v2_signal_id_t *kuksa_v2_provide_actuation_request_get_actuator_identifier(const kuksa_v2_provide_actuation_request_t *msg, size_t index);
KUKSA_V2_API void kuksa_v2_provide_actuation_request_add_actuator_identifier(kuksa_v2_provide_actuation_request_t *msg, const kuksa_v2_signal_id_t *signal_id);

/* ProvideSignalRequest */
KUKSA_V2_API size_t kuksa_v2_provide_signal_request_signals_sample_intervals_size(const kuksa_v2_provide_signal_request_t *msg);
KUKSA_V2_API const kuksa_v2_sample_interval_t *kuksa_v2_provide_signal_request_find_sample_interval(const kuksa_v2_provide_signal_request_t *msg, int32_t id);
KUKSA_V2_API void kuksa_v2_provide_signal_request_set_sample_interval(kuksa_v2_provide_signal_request_t *msg, int32_t id, const kuksa_v2_sample_interval_t *interval);
KUKSA_V2_API bool kuksa_v2_provide_signal_request_erase_sample_interval(kuksa_v2_provide_signal_request_t *msg, int32_t id);
KUKSA_V2_API void kuksa_v2_provide_signal_request_foreach_sample_interval(const kuksa_v2_provide_signal_request_t *msg, kuksa_v2_int32_sample_interval_cb cb, void *user_data);

/* BatchActuateStreamRequest / BatchActuateStreamResponse */
KUKSA_V2_API size_t kuksa_v2_batch_actuate_stream_request_actuate_requests_size(const kuksa_v2_batch_actuate_stream_request_t *msg);
KUKSA_V2_API const kuksa_v2_actuate_request_t *kuksa_v2_batch_actuate_stream_request_get_actuate_request(const kuksa_v2_batch_actuate_stream_request_t *msg, size_t index);
KUKSA_V2_API void kuksa_v2_batch_actuate_stream_request_add_actuate_request(kuksa_v2_batch_actuate_stream_request_t *msg, const kuksa_v2_actuate_request_t *req);

KUKSA_V2_API bool kuksa_v2_batch_actuate_stream_response_has_signal_id(const kuksa_v2_batch_actuate_stream_response_t *msg);
KUKSA_V2_API const kuksa_v2_signal_id_t *kuksa_v2_batch_actuate_stream_response_get_signal_id(const kuksa_v2_batch_actuate_stream_response_t *msg);
KUKSA_V2_API void kuksa_v2_batch_actuate_stream_response_set_signal_id(kuksa_v2_batch_actuate_stream_response_t *msg, const kuksa_v2_signal_id_t *signal_id);
KUKSA_V2_API bool kuksa_v2_batch_actuate_stream_response_has_error(const kuksa_v2_batch_actuate_stream_response_t *msg);
KUKSA_V2_API const kuksa_v2_error_t *kuksa_v2_batch_actuate_stream_response_get_error(const kuksa_v2_batch_actuate_stream_response_t *msg);
KUKSA_V2_API void kuksa_v2_batch_actuate_stream_response_set_error(kuksa_v2_batch_actuate_stream_response_t *msg, const kuksa_v2_error_t *error);

/* UpdateFilterRequest / UpdateFilterResponse */
KUKSA_V2_API uint32_t kuksa_v2_update_filter_request_get_request_id(const kuksa_v2_update_filter_request_t *msg);
KUKSA_V2_API void kuksa_v2_update_filter_request_set_request_id(kuksa_v2_update_filter_request_t *msg, uint32_t request_id);
KUKSA_V2_API size_t kuksa_v2_update_filter_request_filters_update_size(const kuksa_v2_update_filter_request_t *msg);
KUKSA_V2_API const kuksa_v2_filter_t *kuksa_v2_update_filter_request_find_filter(const kuksa_v2_update_filter_request_t *msg, int32_t id);
/* Passing NULL for filter inserts a default-initialized Filter message. */
KUKSA_V2_API void kuksa_v2_update_filter_request_set_filter(kuksa_v2_update_filter_request_t *msg, int32_t id, const kuksa_v2_filter_t *filter);
KUKSA_V2_API bool kuksa_v2_update_filter_request_erase_filter(kuksa_v2_update_filter_request_t *msg, int32_t id);
KUKSA_V2_API void kuksa_v2_update_filter_request_foreach_filter(const kuksa_v2_update_filter_request_t *msg, kuksa_v2_int32_filter_cb cb, void *user_data);

KUKSA_V2_API uint32_t kuksa_v2_update_filter_response_get_request_id(const kuksa_v2_update_filter_response_t *msg);
KUKSA_V2_API void kuksa_v2_update_filter_response_set_request_id(kuksa_v2_update_filter_response_t *msg, uint32_t request_id);
KUKSA_V2_API kuksa_v2_filter_error_t kuksa_v2_update_filter_response_get_filter_error(const kuksa_v2_update_filter_response_t *msg);
KUKSA_V2_API void kuksa_v2_update_filter_response_set_filter_error(kuksa_v2_update_filter_response_t *msg, kuksa_v2_filter_error_t error);

/* ProviderErrorIndication */
KUKSA_V2_API kuksa_v2_provider_error_t kuksa_v2_provider_error_indication_get_provider_error(const kuksa_v2_provider_error_indication_t *msg);
KUKSA_V2_API void kuksa_v2_provider_error_indication_set_provider_error(kuksa_v2_provider_error_indication_t *msg, kuksa_v2_provider_error_t error);

/* GetProviderValueRequest / GetProviderValueResponse */
KUKSA_V2_API uint32_t kuksa_v2_get_provider_value_request_get_request_id(const kuksa_v2_get_provider_value_request_t *msg);
KUKSA_V2_API void kuksa_v2_get_provider_value_request_set_request_id(kuksa_v2_get_provider_value_request_t *msg, uint32_t request_id);
KUKSA_V2_API size_t kuksa_v2_get_provider_value_request_signal_ids_size(const kuksa_v2_get_provider_value_request_t *msg);
KUKSA_V2_API const int32_t *kuksa_v2_get_provider_value_request_get_signal_ids(const kuksa_v2_get_provider_value_request_t *msg, size_t *out_count);
KUKSA_V2_API void kuksa_v2_get_provider_value_request_add_signal_id(kuksa_v2_get_provider_value_request_t *msg, int32_t id);

KUKSA_V2_API uint32_t kuksa_v2_get_provider_value_response_get_request_id(const kuksa_v2_get_provider_value_response_t *msg);
KUKSA_V2_API void kuksa_v2_get_provider_value_response_set_request_id(kuksa_v2_get_provider_value_response_t *msg, uint32_t request_id);
KUKSA_V2_API size_t kuksa_v2_get_provider_value_response_entries_size(const kuksa_v2_get_provider_value_response_t *msg);
KUKSA_V2_API const kuksa_v2_datapoint_t *kuksa_v2_get_provider_value_response_find_entry(const kuksa_v2_get_provider_value_response_t *msg, int32_t id);
KUKSA_V2_API void kuksa_v2_get_provider_value_response_set_entry(kuksa_v2_get_provider_value_response_t *msg, int32_t id, const kuksa_v2_datapoint_t *data_point);
KUKSA_V2_API bool kuksa_v2_get_provider_value_response_erase_entry(kuksa_v2_get_provider_value_response_t *msg, int32_t id);
KUKSA_V2_API void kuksa_v2_get_provider_value_response_foreach_entry(const kuksa_v2_get_provider_value_response_t *msg, kuksa_v2_int32_datapoint_cb cb, void *user_data);

/* OpenProviderStreamRequest */
KUKSA_V2_API kuksa_v2_provider_stream_request_case_t kuksa_v2_open_provider_stream_request_get_case(const kuksa_v2_open_provider_stream_request_t *msg);
KUKSA_V2_API const kuksa_v2_provide_actuation_request_t *kuksa_v2_open_provider_stream_request_get_provide_actuation_request(const kuksa_v2_open_provider_stream_request_t *msg);
KUKSA_V2_API void kuksa_v2_open_provider_stream_request_set_provide_actuation_request(kuksa_v2_open_provider_stream_request_t *msg, const kuksa_v2_provide_actuation_request_t *req);
KUKSA_V2_API const kuksa_v2_publish_values_request_t *kuksa_v2_open_provider_stream_request_get_publish_values_request(const kuksa_v2_open_provider_stream_request_t *msg);
KUKSA_V2_API void kuksa_v2_open_provider_stream_request_set_publish_values_request(kuksa_v2_open_provider_stream_request_t *msg, const kuksa_v2_publish_values_request_t *req);
KUKSA_V2_API const kuksa_v2_batch_actuate_stream_response_t *kuksa_v2_open_provider_stream_request_get_batch_actuate_stream_response(const kuksa_v2_open_provider_stream_request_t *msg);
KUKSA_V2_API void kuksa_v2_open_provider_stream_request_set_batch_actuate_stream_response(kuksa_v2_open_provider_stream_request_t *msg, const kuksa_v2_batch_actuate_stream_response_t *resp);
KUKSA_V2_API const kuksa_v2_provide_signal_request_t *kuksa_v2_open_provider_stream_request_get_provide_signal_request(const kuksa_v2_open_provider_stream_request_t *msg);
KUKSA_V2_API void kuksa_v2_open_provider_stream_request_set_provide_signal_request(kuksa_v2_open_provider_stream_request_t *msg, const kuksa_v2_provide_signal_request_t *req);
KUKSA_V2_API const kuksa_v2_update_filter_response_t *kuksa_v2_open_provider_stream_request_get_update_filter_response(const kuksa_v2_open_provider_stream_request_t *msg);
KUKSA_V2_API void kuksa_v2_open_provider_stream_request_set_update_filter_response(kuksa_v2_open_provider_stream_request_t *msg, const kuksa_v2_update_filter_response_t *resp);
KUKSA_V2_API const kuksa_v2_get_provider_value_response_t *kuksa_v2_open_provider_stream_request_get_get_provider_value_response(const kuksa_v2_open_provider_stream_request_t *msg);
KUKSA_V2_API void kuksa_v2_open_provider_stream_request_set_get_provider_value_response(kuksa_v2_open_provider_stream_request_t *msg, const kuksa_v2_get_provider_value_response_t *resp);
KUKSA_V2_API const kuksa_v2_provider_error_indication_t *kuksa_v2_open_provider_stream_request_get_provider_error_indication(const kuksa_v2_open_provider_stream_request_t *msg);
KUKSA_V2_API void kuksa_v2_open_provider_stream_request_set_provider_error_indication(kuksa_v2_open_provider_stream_request_t *msg, const kuksa_v2_provider_error_indication_t *indication);

/* OpenProviderStreamResponse */
KUKSA_V2_API kuksa_v2_provider_stream_response_case_t kuksa_v2_open_provider_stream_response_get_case(const kuksa_v2_open_provider_stream_response_t *msg);
KUKSA_V2_API const kuksa_v2_provide_actuation_response_t *kuksa_v2_open_provider_stream_response_get_provide_actuation_response(const kuksa_v2_open_provider_stream_response_t *msg);
KUKSA_V2_API void kuksa_v2_open_provider_stream_response_set_provide_actuation_response(kuksa_v2_open_provider_stream_response_t *msg, const kuksa_v2_provide_actuation_response_t *resp);
KUKSA_V2_API const kuksa_v2_publish_values_response_t *kuksa_v2_open_provider_stream_response_get_publish_values_response(const kuksa_v2_open_provider_stream_response_t *msg);
KUKSA_V2_API void kuksa_v2_open_provider_stream_response_set_publish_values_response(kuksa_v2_open_provider_stream_response_t *msg, const kuksa_v2_publish_values_response_t *resp);
KUKSA_V2_API const kuksa_v2_batch_actuate_stream_request_t *kuksa_v2_open_provider_stream_response_get_batch_actuate_stream_request(const kuksa_v2_open_provider_stream_response_t *msg);
KUKSA_V2_API void kuksa_v2_open_provider_stream_response_set_batch_actuate_stream_request(kuksa_v2_open_provider_stream_response_t *msg, const kuksa_v2_batch_actuate_stream_request_t *req);
KUKSA_V2_API const kuksa_v2_provide_signal_response_t *kuksa_v2_open_provider_stream_response_get_provide_signal_response(const kuksa_v2_open_provider_stream_response_t *msg);
KUKSA_V2_API void kuksa_v2_open_provider_stream_response_set_provide_signal_response(kuksa_v2_open_provider_stream_response_t *msg, const kuksa_v2_provide_signal_response_t *resp);
KUKSA_V2_API const kuksa_v2_update_filter_request_t *kuksa_v2_open_provider_stream_response_get_update_filter_request(const kuksa_v2_open_provider_stream_response_t *msg);
KUKSA_V2_API void kuksa_v2_open_provider_stream_response_set_update_filter_request(kuksa_v2_open_provider_stream_response_t *msg, const kuksa_v2_update_filter_request_t *req);
KUKSA_V2_API const kuksa_v2_get_provider_value_request_t *kuksa_v2_open_provider_stream_response_get_get_provider_value_request(const kuksa_v2_open_provider_stream_response_t *msg);
KUKSA_V2_API void kuksa_v2_open_provider_stream_response_set_get_provider_value_request(kuksa_v2_open_provider_stream_response_t *msg, const kuksa_v2_get_provider_value_request_t *req);

/* GetServerInfoResponse */
KUKSA_V2_API const char *kuksa_v2_get_server_info_response_get_name(const kuksa_v2_get_server_info_response_t *msg);
KUKSA_V2_API void kuksa_v2_get_server_info_response_set_name(kuksa_v2_get_server_info_response_t *msg, const char *name);
KUKSA_V2_API const char *kuksa_v2_get_server_info_response_get_version(const kuksa_v2_get_server_info_response_t *msg);
KUKSA_V2_API void kuksa_v2_get_server_info_response_set_version(kuksa_v2_get_server_info_response_t *msg, const char *version);
KUKSA_V2_API const char *kuksa_v2_get_server_info_response_get_commit_hash(const kuksa_v2_get_server_info_response_t *msg);
KUKSA_V2_API void kuksa_v2_get_server_info_response_set_commit_hash(kuksa_v2_get_server_info_response_t *msg, const char *commit_hash);

/* ============================================================================
 * gRPC client for service kuksa.val.v2.VAL
 * ============================================================================ */

typedef struct kuksa_v2_metadata_entry {
    const char *key;
    const char *value;
} kuksa_v2_metadata_entry_t;

typedef struct kuksa_v2_client_options {
    bool use_tls;
    const char *pem_root_certs;  /* Optional PEM root certs (NULL = system default) */
    const char *pem_private_key; /* Optional mTLS client key */
    const char *pem_cert_chain;  /* Optional mTLS client cert chain */
} kuksa_v2_client_options_t;

typedef struct kuksa_v2_call_options {
    int64_t timeout_ms; /* <= 0 means no deadline */
    const kuksa_v2_metadata_entry_t *metadata;
    size_t metadata_count;
} kuksa_v2_call_options_t;

KUKSA_V2_API kuksa_v2_client_t *kuksa_v2_client_create(const char *target, const kuksa_v2_client_options_t *options);
KUKSA_V2_API void kuksa_v2_client_destroy(kuksa_v2_client_t *client);

/* Unary RPCs: return true on gRPC OK, false otherwise (details written to status if non-NULL). */
KUKSA_V2_API bool kuksa_v2_client_get_value(
    kuksa_v2_client_t *client,
    const kuksa_v2_get_value_request_t *request,
    kuksa_v2_get_value_response_t *response,
    const kuksa_v2_call_options_t *call_options,
    kuksa_v2_status_t *status);

KUKSA_V2_API bool kuksa_v2_client_get_values(
    kuksa_v2_client_t *client,
    const kuksa_v2_get_values_request_t *request,
    kuksa_v2_get_values_response_t *response,
    const kuksa_v2_call_options_t *call_options,
    kuksa_v2_status_t *status);

KUKSA_V2_API bool kuksa_v2_client_actuate(
    kuksa_v2_client_t *client,
    const kuksa_v2_actuate_request_t *request,
    kuksa_v2_actuate_response_t *response,
    const kuksa_v2_call_options_t *call_options,
    kuksa_v2_status_t *status);

KUKSA_V2_API bool kuksa_v2_client_batch_actuate(
    kuksa_v2_client_t *client,
    const kuksa_v2_batch_actuate_request_t *request,
    kuksa_v2_batch_actuate_response_t *response,
    const kuksa_v2_call_options_t *call_options,
    kuksa_v2_status_t *status);

KUKSA_V2_API bool kuksa_v2_client_list_metadata(
    kuksa_v2_client_t *client,
    const kuksa_v2_list_metadata_request_t *request,
    kuksa_v2_list_metadata_response_t *response,
    const kuksa_v2_call_options_t *call_options,
    kuksa_v2_status_t *status);

KUKSA_V2_API bool kuksa_v2_client_publish_value(
    kuksa_v2_client_t *client,
    const kuksa_v2_publish_value_request_t *request,
    kuksa_v2_publish_value_response_t *response,
    const kuksa_v2_call_options_t *call_options,
    kuksa_v2_status_t *status);

KUKSA_V2_API bool kuksa_v2_client_get_server_info(
    kuksa_v2_client_t *client,
    const kuksa_v2_get_server_info_request_t *request,
    kuksa_v2_get_server_info_response_t *response,
    const kuksa_v2_call_options_t *call_options,
    kuksa_v2_status_t *status);

/* Server-streaming RPC: Subscribe */
KUKSA_V2_API kuksa_v2_subscribe_stream_t *kuksa_v2_client_subscribe(
    kuksa_v2_client_t *client,
    const kuksa_v2_subscribe_request_t *request,
    const kuksa_v2_call_options_t *call_options);
KUKSA_V2_API bool kuksa_v2_subscribe_stream_read(kuksa_v2_subscribe_stream_t *stream, kuksa_v2_subscribe_response_t *response);
KUKSA_V2_API void kuksa_v2_subscribe_stream_try_cancel(kuksa_v2_subscribe_stream_t *stream);
KUKSA_V2_API bool kuksa_v2_subscribe_stream_finish(kuksa_v2_subscribe_stream_t *stream, kuksa_v2_status_t *status);
KUKSA_V2_API void kuksa_v2_subscribe_stream_destroy(kuksa_v2_subscribe_stream_t *stream);

/* Server-streaming RPC: SubscribeById */
KUKSA_V2_API kuksa_v2_subscribe_by_id_stream_t *kuksa_v2_client_subscribe_by_id(
    kuksa_v2_client_t *client,
    const kuksa_v2_subscribe_by_id_request_t *request,
    const kuksa_v2_call_options_t *call_options);
KUKSA_V2_API bool kuksa_v2_subscribe_by_id_stream_read(kuksa_v2_subscribe_by_id_stream_t *stream, kuksa_v2_subscribe_by_id_response_t *response);
KUKSA_V2_API void kuksa_v2_subscribe_by_id_stream_try_cancel(kuksa_v2_subscribe_by_id_stream_t *stream);
KUKSA_V2_API bool kuksa_v2_subscribe_by_id_stream_finish(kuksa_v2_subscribe_by_id_stream_t *stream, kuksa_v2_status_t *status);
KUKSA_V2_API void kuksa_v2_subscribe_by_id_stream_destroy(kuksa_v2_subscribe_by_id_stream_t *stream);

/* Client-streaming RPC: ActuateStream */
KUKSA_V2_API kuksa_v2_actuate_stream_t *kuksa_v2_client_actuate_stream(
    kuksa_v2_client_t *client,
    const kuksa_v2_call_options_t *call_options);
KUKSA_V2_API bool kuksa_v2_actuate_stream_write(kuksa_v2_actuate_stream_t *stream, const kuksa_v2_actuate_request_t *request);
KUKSA_V2_API bool kuksa_v2_actuate_stream_writes_done(kuksa_v2_actuate_stream_t *stream);
KUKSA_V2_API void kuksa_v2_actuate_stream_try_cancel(kuksa_v2_actuate_stream_t *stream);
KUKSA_V2_API bool kuksa_v2_actuate_stream_finish(kuksa_v2_actuate_stream_t *stream, kuksa_v2_actuate_response_t *response, kuksa_v2_status_t *status);
KUKSA_V2_API void kuksa_v2_actuate_stream_destroy(kuksa_v2_actuate_stream_t *stream);

/* Bidirectional-streaming RPC: OpenProviderStream */
KUKSA_V2_API kuksa_v2_provider_stream_t *kuksa_v2_client_open_provider_stream(
    kuksa_v2_client_t *client,
    const kuksa_v2_call_options_t *call_options);
KUKSA_V2_API bool kuksa_v2_provider_stream_write(kuksa_v2_provider_stream_t *stream, const kuksa_v2_open_provider_stream_request_t *request);
KUKSA_V2_API bool kuksa_v2_provider_stream_writes_done(kuksa_v2_provider_stream_t *stream);
KUKSA_V2_API bool kuksa_v2_provider_stream_read(kuksa_v2_provider_stream_t *stream, kuksa_v2_open_provider_stream_response_t *response);
KUKSA_V2_API void kuksa_v2_provider_stream_try_cancel(kuksa_v2_provider_stream_t *stream);
KUKSA_V2_API bool kuksa_v2_provider_stream_finish(kuksa_v2_provider_stream_t *stream, kuksa_v2_status_t *status);
KUKSA_V2_API void kuksa_v2_provider_stream_destroy(kuksa_v2_provider_stream_t *stream);

#ifdef __cplusplus
} /* extern "C" */
#endif

#endif /* KUKSA_VAL_V2_C_H_ */
