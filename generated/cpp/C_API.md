# `kuksa.val.v2` C API Guide

Reference and quick-start guide for using the ISO C11-compatible `extern "C"` API in [`include/kuksa_val_v2_c.h`](include/kuksa_val_v2_c.h) to talk to Eclipse KUKSA Databroker over gRPC (`kuksa.val.v2.VAL`).

---

## Table of Contents

1. [Quick Start](#1-quick-start)
2. [Starting a Session (Client, Transport, Auth, Deadlines)](#2-starting-a-session)
3. [Error Handling & Memory Rules](#3-error-handling--memory-rules)
4. [Enums & Discriminants](#4-enums--discriminants)
5. [Core Message APIs (`types.proto`)](#5-core-message-apis-typesproto)
6. [Request/Response Message APIs (`val.proto`)](#6-requestresponse-message-apis-valproto)
7. [gRPC Client RPC APIs (All 11 `VAL` RPCs)](#7-grpc-client-rpc-apis-all-11-val-rpcs)
8. [Concurrency & Threading Notes](#8-concurrency--threading-notes)

---

## 1. Quick Start

### Build the library (CMake)

```bash
# Static library (default: libkuksa_val_v2_c.a + libkuksa_val_v2_cpp.a)
cmake -S generated/cpp -B build-v2-cpp
cmake --build build-v2-cpp -j

# Shared library (libkuksa_val_v2_c.so + libkuksa_val_v2_cpp.so)
cmake -S generated/cpp -B build-v2-cpp-shared -DBUILD_SHARED_LIBS=ON
cmake --build build-v2-cpp-shared -j
```

Link your C target against `kuksa_val_v2_c` in CMake:

```cmake
add_subdirectory(path/to/kuksa-proto/generated/cpp)
target_link_libraries(my_app PRIVATE kuksa_val_v2_c)
```

### Minimal C program (`GetServerInfo`)

Link with `systemd` (`-lsystemd`) for `sd_journal_print()`.

```c
#include <systemd/sd-journal.h>
#include "kuksa_val_v2_c.h"

#define KUKSA_SOCK "unix:///run/kuksa/databroker.sock"

int main(void) {
    kuksa_v2_client_t *client = kuksa_v2_client_create(KUKSA_SOCK, NULL);
    if (client == NULL) {
        sd_journal_print(LOG_ERR, "Failed to create KUKSA client for %s", KUKSA_SOCK);
        return 1;
    }

    kuksa_v2_get_server_info_request_t *req = kuksa_v2_get_server_info_request_create();
    kuksa_v2_get_server_info_response_t *resp = kuksa_v2_get_server_info_response_create();
    kuksa_v2_status_t status = { KUKSA_V2_GRPC_OK, NULL };

    if (kuksa_v2_client_get_server_info(client, req, resp, NULL, &status)) {
        sd_journal_print(LOG_INFO, "Connected to %s v%s (%s)",
                         kuksa_v2_get_server_info_response_get_name(resp),
                         kuksa_v2_get_server_info_response_get_version(resp),
                         kuksa_v2_get_server_info_response_get_commit_hash(resp));
    } else {
        sd_journal_print(LOG_ERR, "GetServerInfo failed [%s]: %s",
                         kuksa_v2_grpc_status_code_name(status.code),
                         status.message ? status.message : "");
    }

    kuksa_v2_status_clear(&status);
    kuksa_v2_get_server_info_response_destroy(resp);
    kuksa_v2_get_server_info_request_destroy(req);
    kuksa_v2_client_destroy(client);
    return 0;
}
```

---

## 2. Starting a Session

A session is represented by an opaque `kuksa_v2_client_t *` handle wrapping a gRPC channel and `VAL::Stub`.

```c
kuksa_v2_client_t *kuksa_v2_client_create(
    const char *target,
    const kuksa_v2_client_options_t *options);

void kuksa_v2_client_destroy(kuksa_v2_client_t *client);
```

### Transport targets

| Transport | `target` example |
| --- | --- |
| Plain TCP | `"127.0.0.1:55555"` |
| UNIX domain socket (absolute path) | `"unix:///run/kuksa/databroker.sock"` |
| UNIX domain socket (relative path) | `"unix:databroker.sock"` |
| Linux abstract UNIX socket | `"unix-abstract:kuksa-databroker"` |

### TLS / mTLS (`kuksa_v2_client_options_t`)

Pass `NULL` for plaintext (typical for localhost or UNIX sockets). For TLS/mTLS:

```c
kuksa_v2_client_options_t opts = {
    .use_tls = true,
    .pem_root_certs = root_ca_pem,     /* NULL = system default trust store */
    .pem_private_key = client_key_pem, /* Optional mTLS private key */
    .pem_cert_chain = client_cert_pem  /* Optional mTLS certificate chain */
};
kuksa_v2_client_t *client = kuksa_v2_client_create("databroker.local:55555", &opts);
```

### Per-call deadlines and auth metadata (`kuksa_v2_call_options_t`)

Every RPC accepts an optional `const kuksa_v2_call_options_t *call_options` (`NULL` = no deadline, no extra metadata):

```c
kuksa_v2_metadata_entry_t metadata[] = {
    { "authorization", "Bearer <jwt-token>" }
};
kuksa_v2_call_options_t call_opts = {
    .timeout_ms = 5000, /* <= 0 means no deadline */
    .metadata = metadata,
    .metadata_count = 1
};
```

---

## 3. Error Handling & Memory Rules

### Status handling

All unary RPCs and stream `*_finish()` calls return `bool` (`true` on gRPC `OK`, `false` otherwise). When `status != NULL`, it is populated with:

```c
typedef struct kuksa_v2_status {
    kuksa_v2_grpc_status_code_t code;
    char *message; /* Heap-allocated when non-NULL */
} kuksa_v2_status_t;
```

Always clear a `kuksa_v2_status_t` after checking it (and safe to call multiple times):

```c
const char *name = kuksa_v2_grpc_status_code_name(status.code);
kuksa_v2_status_clear(&status);
```

### Ownership rules

- **Create / Destroy:** Every `kuksa_v2_<msg>_create()` must be paired with `kuksa_v2_<msg>_destroy()`. Destroying `NULL` is a safe no-op.
- **Clear:** `kuksa_v2_<msg>_clear(msg)` resets all fields so you can reuse the message object across calls.
- **Borrowed pointers:** Strings (`const char *`), submessage pointers (`const kuksa_v2_*_t *`), and numeric array pointers returned by getters are owned by the parent message. They become invalid if the parent is modified, cleared, or destroyed.
- **Copied inputs:** Setters copy input strings, arrays, and submessages into the destination message, so you may free/modify your source objects immediately after calling the setter.
- **Wire serialization buffers:** `kuksa_v2_<msg>_serialize(msg, &buf)` allocates `buf.data` on the heap (for empty messages, `buf.data == NULL` and `buf.size == 0` and it returns `true`). Free with `kuksa_v2_buffer_free(&buf)`.

```c
kuksa_v2_buffer_t buf = { NULL, 0 };
if (kuksa_v2_datapoint_serialize(dp, &buf)) {
    kuksa_v2_datapoint_t *copy = kuksa_v2_datapoint_create();
    kuksa_v2_datapoint_deserialize(copy, buf.data, buf.size);
    kuksa_v2_datapoint_destroy(copy);
    kuksa_v2_buffer_free(&buf);
}
```

---

## 4. Enums & Discriminants

All enum values are `static_assert`-checked against the generated Protobuf and gRPC headers at compile time:

- `kuksa_v2_grpc_status_code_t`: `KUKSA_V2_GRPC_OK` .. `KUKSA_V2_GRPC_UNAUTHENTICATED`
- `kuksa_v2_filter_error_t`: `KUKSA_V2_FILTER_ERROR_CODE_UNSPECIFIED`, `KUKSA_V2_FILTER_ERROR_CODE_UNKNOWN_SINGAL_ID` *(matches exact spelling in `types.proto`)*
- `kuksa_v2_provider_error_t`: `KUKSA_V2_PROVIDER_ERROR_CODE_UNSPECIFIED`, `KUKSA_V2_PROVIDER_ERROR_CODE_NETWORK_ERROR`, `KUKSA_V2_PROVIDER_ERROR_CODE_OVERLOAD`
- `kuksa_v2_error_code_t`: `KUKSA_V2_ERROR_CODE_UNSPECIFIED`, `KUKSA_V2_ERROR_CODE_OK`, `KUKSA_V2_ERROR_CODE_INVALID_ARGUMENT`, `KUKSA_V2_ERROR_CODE_NOT_FOUND`, `KUKSA_V2_ERROR_CODE_PERMISSION_DENIED`
- `kuksa_v2_data_type_t`: `KUKSA_V2_DATA_TYPE_UNSPECIFIED`, scalar types (`STRING`, `BOOLEAN`, `INT8`..`INT64`, `UINT8`..`UINT64`, `FLOAT`, `DOUBLE`, `TIMESTAMP`), and matching `*_ARRAY` types
- `kuksa_v2_entry_type_t`: `KUKSA_V2_ENTRY_TYPE_UNSPECIFIED`, `KUKSA_V2_ENTRY_TYPE_ATTRIBUTE`, `KUKSA_V2_ENTRY_TYPE_SENSOR`, `KUKSA_V2_ENTRY_TYPE_ACTUATOR`
- `oneof` discriminants:
  - `kuksa_v2_value_case_t` (`KUKSA_V2_VALUE_NOT_SET`, `KUKSA_V2_VALUE_STRING`, ..., `KUKSA_V2_VALUE_DOUBLE_ARRAY`)
  - `kuksa_v2_signal_id_case_t` (`KUKSA_V2_SIGNAL_ID_NOT_SET`, `KUKSA_V2_SIGNAL_ID_ID`, `KUKSA_V2_SIGNAL_ID_PATH`)
  - `kuksa_v2_provider_stream_request_case_t`
  - `kuksa_v2_provider_stream_response_case_t`

---

## 5. Core Message APIs (`types.proto`)

Every message supports `*_create()`, `*_destroy()`, `*_clear()`, `*_serialize()`, and `*_deserialize()`.

### `SignalID` (`kuksa_v2_signal_id_t`)
Identify a signal by numeric ID or VSS path (`oneof signal`).
- `kuksa_v2_signal_id_get_case(msg)`
- `kuksa_v2_signal_id_set_id(msg, int32_t)` / `kuksa_v2_signal_id_get_id(msg)`
- `kuksa_v2_signal_id_set_path(msg, const char *)` / `kuksa_v2_signal_id_get_path(msg)`

### `Value` (`kuksa_v2_value_t`)
Check the active variant with `kuksa_v2_value_get_case(msg)`.

- **Scalars:**
  - `set_string` / `get_string` (`const char *`)
  - `set_bool` / `get_bool` (`bool`)
  - `set_int32` / `get_int32` (`int32_t`)
  - `set_int64` / `get_int64` (`int64_t`)
  - `set_uint32` / `get_uint32` (`uint32_t`)
  - `set_uint64` / `get_uint64` (`uint64_t`)
  - `set_float` / `get_float` (`float`)
  - `set_double` / `get_double` (`double`)
- **Arrays:**
  - `set_string_array(msg, const char *const *, size_t)` / `get_string_array_size(msg)` / `get_string_array_at(msg, size_t)`
  - `set_bool_array(msg, const bool *, size_t)` / `get_bool_array_size(msg)` / `get_bool_array_at(msg, size_t)`
  - `set_<type>_array(msg, const T *, size_t)` / `get_<type>_array(msg, size_t *out_count)` for `int32`, `int64`, `uint32`, `uint64`, `float`, `double`

### `Datapoint` (`kuksa_v2_datapoint_t`)
- Timestamp: `has_timestamp`, `get_timestamp` (returns `kuksa_v2_timestamp_t { seconds, nanos }`), `set_timestamp`, `clear_timestamp`
- Value: `has_value`, `get_value`, `set_value` (passing `NULL` clears it), `clear_value`

### `SampleInterval` (`kuksa_v2_sample_interval_t`)
- `get_interval_ms` / `set_interval_ms` (`uint32_t`)

### `Filter` (`kuksa_v2_filter_t`)
- `get_duration_ms` / `set_duration_ms` (`uint32_t`)
- `has_min_sample_interval` / `get_min_sample_interval` / `set_min_sample_interval`

### `Error` (`kuksa_v2_error_t`)
- `get_code` / `set_code` (`kuksa_v2_error_code_t`)
- `get_message` / `set_message` (`const char *`)

### `Metadata` (`kuksa_v2_metadata_t`)
- String fields: `path`, `description`, `comment`, `deprecation`, `unit` (`get_*` / `set_*`)
- Scalar/enum fields: `id` (`int32_t`), `data_type` (`kuksa_v2_data_type_t`), `entry_type` (`kuksa_v2_entry_type_t`)
- Submessages (`has_*` / `get_*` / `set_*`): `allowed_values`, `min`, `max` (`kuksa_v2_value_t`), `min_sample_interval` (`kuksa_v2_sample_interval_t`)

---

## 6. Request/Response Message APIs (`val.proto`)

All map fields provide the same 5 operations: `*_size()`, `*_find_*()`, `*_set_*()`, `*_erase_*()`, and `*_foreach_*(msg, cb, user_data)` (returning `false` from `cb` stops iteration early).

| Message | Key accessors |
| --- | --- |
| `GetValueRequest` / `Response` | `has/get/set_signal_id`; `has/get/set_data_point` |
| `GetValuesRequest` / `Response` | `signal_ids_size`, `get_signal_id`, `add_signal_id`; `data_points_size`, `get_data_point`, `add_data_point` |
| `SubscribeRequest` / `Response` | `signal_paths_size`, `get_signal_path`, `add_signal_path`, `buffer_size`, `filter`; `entries` map (`const char *` → `Datapoint`) |
| `SubscribeByIdRequest` / `Response` | `signal_ids_size`, `get_signal_ids`, `add_signal_id`, `buffer_size`, `filter`; `entries` map (`int32_t` → `Datapoint`) |
| `ActuateRequest` | `has/get/set_signal_id`, `has/get/set_value` |
| `BatchActuateRequest` | `actuate_requests_size`, `get_actuate_request`, `add_actuate_request` |
| `ListMetadataRequest` / `Response` | `root`, `filter`; `metadata_size`, `get_metadata`, `add_metadata` |
| `PublishValueRequest` | `has/get/set_signal_id`, `has/get/set_data_point` |
| `PublishValuesRequest` / `Response` | `request_id`, `data_points` map (`int32_t` → `Datapoint`); `request_id`, `status` map (`int32_t` → `Error`) |
| `ProvideActuationRequest` | `actuator_identifiers_size`, `get_actuator_identifier`, `add_actuator_identifier` |
| `ProvideSignalRequest` | `signals_sample_intervals` map (`int32_t` → `SampleInterval`) |
| `BatchActuateStreamRequest` / `Response` | `actuate_requests` repeated; `has/get/set_signal_id`, `has/get/set_error` |
| `UpdateFilterRequest` / `Response` | `request_id`, `filters_update` map (`int32_t` → `Filter`; `NULL` inserts default `Filter`); `request_id`, `filter_error` |
| `ProviderErrorIndication` | `get/set_provider_error` (`kuksa_v2_provider_error_t`) |
| `GetProviderValueRequest` / `Response` | `request_id`, `signal_ids` repeated; `request_id`, `entries` map (`int32_t` → `Datapoint`) |
| `OpenProviderStreamRequest` | `get_case` + `get/set_*` for each of the 7 `action` oneof variants |
| `OpenProviderStreamResponse` | `get_case` + `get/set_*` for each of the 6 `action` oneof variants |
| `GetServerInfoResponse` | `get/set_name`, `get/set_version`, `get/set_commit_hash` |

---

## 7. gRPC Client RPC APIs (All 11 `VAL` RPCs)

### Unary RPCs

All unary RPCs follow the same signature pattern:

```c
bool kuksa_v2_client_<rpc>(
    kuksa_v2_client_t *client,
    const kuksa_v2_<rpc>_request_t *request,
    kuksa_v2_<rpc>_response_t *response,
    const kuksa_v2_call_options_t *call_options,
    kuksa_v2_status_t *status);
```

- `kuksa_v2_client_get_value` — read latest value of a single signal
- `kuksa_v2_client_get_values` — read latest values of multiple signals
- `kuksa_v2_client_actuate` — actuate a single actuator
- `kuksa_v2_client_batch_actuate` — atomically actuate multiple actuators
- `kuksa_v2_client_list_metadata` — list signal metadata under a VSS branch
- `kuksa_v2_client_publish_value` — publish a single low-frequency signal value
- `kuksa_v2_client_get_server_info` — query server name, version, and commit hash

#### Example: `PublishValue` & `GetValue`

```c
kuksa_v2_signal_id_t *sid = kuksa_v2_signal_id_create();
kuksa_v2_signal_id_set_path(sid, "Vehicle.Speed");

kuksa_v2_value_t *val = kuksa_v2_value_create();
kuksa_v2_value_set_float(val, 64.25f);

kuksa_v2_datapoint_t *dp = kuksa_v2_datapoint_create();
kuksa_v2_datapoint_set_timestamp(dp, (kuksa_v2_timestamp_t){ 1735050000LL, 0 });
kuksa_v2_datapoint_set_value(dp, val);

kuksa_v2_publish_value_request_t *pub_req = kuksa_v2_publish_value_request_create();
kuksa_v2_publish_value_response_t *pub_resp = kuksa_v2_publish_value_response_create();
kuksa_v2_publish_value_request_set_signal_id(pub_req, sid);
kuksa_v2_publish_value_request_set_data_point(pub_req, dp);

kuksa_v2_status_t status = { KUKSA_V2_GRPC_OK, NULL };
kuksa_v2_client_publish_value(client, pub_req, pub_resp, &call_opts, &status);

/* Read back */
kuksa_v2_get_value_request_t *gv_req = kuksa_v2_get_value_request_create();
kuksa_v2_get_value_response_t *gv_resp = kuksa_v2_get_value_response_create();
kuksa_v2_get_value_request_set_signal_id(gv_req, sid);
if (kuksa_v2_client_get_value(client, gv_req, gv_resp, &call_opts, &status)) {
    const kuksa_v2_datapoint_t *out = kuksa_v2_get_value_response_get_data_point(gv_resp);
    if (kuksa_v2_datapoint_has_value(out)) {
        printf("Speed = %.2f\n", kuksa_v2_value_get_float(kuksa_v2_datapoint_get_value(out)));
    }
}
```

### Server-streaming RPCs: `Subscribe` & `SubscribeById`

- `kuksa_v2_client_subscribe(client, req, call_options)` → `kuksa_v2_subscribe_stream_t *`
  - `kuksa_v2_subscribe_stream_read(stream, resp)` — returns `false` on EOF/error
  - `kuksa_v2_subscribe_stream_try_cancel(stream)` — cancel from another thread
  - `kuksa_v2_subscribe_stream_finish(stream, &status)` — collect final gRPC status
  - `kuksa_v2_subscribe_stream_destroy(stream)`
- `kuksa_v2_client_subscribe_by_id(client, req, call_options)` → `kuksa_v2_subscribe_by_id_stream_t *`
  - Same lifecycle: `*_read`, `*_try_cancel`, `*_finish`, `*_destroy`

```c
static bool on_update(const char *path, const kuksa_v2_datapoint_t *dp, void *user) {
    (void)user;
    if (kuksa_v2_datapoint_has_value(dp)) {
        sd_journal_print(LOG_INFO, "%s = %.2f", path,
                         kuksa_v2_value_get_float(kuksa_v2_datapoint_get_value(dp)));
    }
    return true; /* return false to stop iterating this batch */
}

kuksa_v2_subscribe_request_t *req = kuksa_v2_subscribe_request_create();
kuksa_v2_subscribe_request_add_signal_path(req, "Vehicle.Speed");

kuksa_v2_subscribe_stream_t *stream = kuksa_v2_client_subscribe(client, req, NULL);
kuksa_v2_subscribe_response_t *resp = kuksa_v2_subscribe_response_create();
while (kuksa_v2_subscribe_stream_read(stream, resp)) {
    kuksa_v2_subscribe_response_foreach_entry(resp, on_update, NULL);
}
kuksa_v2_status_t status = { KUKSA_V2_GRPC_OK, NULL };
kuksa_v2_subscribe_stream_finish(stream, &status);
kuksa_v2_status_clear(&status);
kuksa_v2_subscribe_response_destroy(resp);
kuksa_v2_subscribe_stream_destroy(stream);
kuksa_v2_subscribe_request_destroy(req);
```

### Client-streaming RPC: `ActuateStream`

```c
kuksa_v2_actuate_stream_t *stream = kuksa_v2_client_actuate_stream(client, &call_opts);
kuksa_v2_actuate_stream_write(stream, act_req_1);
kuksa_v2_actuate_stream_write(stream, act_req_2);
kuksa_v2_actuate_stream_writes_done(stream);

kuksa_v2_actuate_response_t *resp = kuksa_v2_actuate_response_create();
kuksa_v2_status_t status = { KUKSA_V2_GRPC_OK, NULL };
kuksa_v2_actuate_stream_finish(stream, resp, &status);

kuksa_v2_status_clear(&status);
kuksa_v2_actuate_response_destroy(resp);
kuksa_v2_actuate_stream_destroy(stream);
```

### Bidirectional-streaming RPC: `OpenProviderStream`

```c
kuksa_v2_provider_stream_t *stream = kuksa_v2_client_open_provider_stream(client, &call_opts);

/* 1. Register actuator ownership */
kuksa_v2_provide_actuation_request_t *pa = kuksa_v2_provide_actuation_request_create();
kuksa_v2_provide_actuation_request_add_actuator_identifier(pa, sid);

kuksa_v2_open_provider_stream_request_t *sreq = kuksa_v2_open_provider_stream_request_create();
kuksa_v2_open_provider_stream_request_set_provide_actuation_request(sreq, pa);
kuksa_v2_provider_stream_write(stream, sreq);

/* 2. Read server messages (responses, actuation requests, filter updates, etc.) */
kuksa_v2_open_provider_stream_response_t *sresp = kuksa_v2_open_provider_stream_response_create();
if (kuksa_v2_provider_stream_read(stream, sresp)) {
    if (kuksa_v2_open_provider_stream_response_get_case(sresp) ==
        KUKSA_V2_PROVIDER_RESP_PROVIDE_ACTUATION) {
        /* Actuator ownership acknowledged */
    }
}

/* 3. Close gracefully */
kuksa_v2_provider_stream_writes_done(stream);
kuksa_v2_status_t status = { KUKSA_V2_GRPC_OK, NULL };
kuksa_v2_provider_stream_finish(stream, &status);

kuksa_v2_status_clear(&status);
kuksa_v2_open_provider_stream_response_destroy(sresp);
kuksa_v2_open_provider_stream_request_destroy(sreq);
kuksa_v2_provide_actuation_request_destroy(pa);
kuksa_v2_provider_stream_destroy(stream);
```

---

## 8. Concurrency & Threading Notes

- **Multiple processes / binaries:** Fully safe. The wrapper has no global mutable state; each binary creates its own `kuksa_v2_client_t` (gRPC channel) and message handles. Note that Databroker rejects a second provider claiming ownership of the same signal/actuator over `OpenProviderStream` with `ALREADY_EXISTS`.
- **Blocking calls:** All C-ABI RPC and stream calls are synchronous (blocking). Use `call_options->timeout_ms` or call `*_try_cancel()` from another thread to abort an in-flight stream.
- **Message handles:** Do not mutate the same message handle from two threads simultaneously.
