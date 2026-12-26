# `kuksa.val.v2` C++ Bindings & C-ABI Wrapper

Generated C++ Protobuf and gRPC bindings for `kuksa/val/v2/types.proto` and
`kuksa/val/v2/val.proto`, together with an ISO C11-compatible `extern "C"` ABI
wrapper.

## Why a C-ABI wrapper?

Standard `protoc --cpp_out` and `grpc_cpp_plugin` outputs (`*.pb.h`,
`*.grpc.pb.h`) rely on C++ namespaces, classes, templates, and `std::string`, so
they cannot be included from C code directly. `include/kuksa_val_v2_c.h` exposes
an opaque-handle C ABI backed by the generated C++ bindings, allowing C11+ and
C++17+ consumers to share the exact same wire format and gRPC client stack.

## Layout

- `generate.sh` — regenerates `kuksa/val/v2/*.{pb,grpc.pb}.{h,cc}` using
  `protoc` and `grpc_cpp_plugin`
- `kuksa/val/v2/` — generated C++ bindings (Protobuf `3.21.12`, gRPC `1.51.1`)
- `include/kuksa_val_v2_c.h` — C11-compatible public `extern "C"` header
- `C_API.md` — quick start, session setup, and usage guide for every C API
- `src/kuksa_val_v2_c.cpp` — C-ABI wrapper implementation covering all V2
  enums, messages, maps, oneofs, wire serialization, and all 11 `VAL` RPCs
- `CMakeLists.txt` — builds `kuksa_val_v2_cpp`, `kuksa_val_v2_c`, and tests
- `tests/` — standalone C11 API test (`test_c_api.c`), C11 gRPC client test
  (`test_c_grpc_client.c`), and C++ wire-interop + mock gRPC server harness
  (`test_cpp_api.cpp`)

## Regenerating

```bash
./generated/cpp/generate.sh
```

Override tool paths with `PROTOC=/path/to/protoc` and
`GRPC_CPP_PLUGIN=/path/to/grpc_cpp_plugin` if needed.

## Building and testing

Static build (default):

```bash
cmake -S generated/cpp -B build-v2-cpp
cmake --build build-v2-cpp
ctest --test-dir build-v2-cpp --output-on-failure
```

Shared library build:

```bash
cmake -S generated/cpp -B build-v2-cpp-shared -DBUILD_SHARED_LIBS=ON
cmake --build build-v2-cpp-shared
ctest --test-dir build-v2-cpp-shared --output-on-failure
```

## Notes

- `KUKSA_V2_FILTER_ERROR_CODE_UNKNOWN_SINGAL_ID` preserves the exact spelling of
  `FILTER_ERROR_CODE_UNKNOWN_SINGAL_ID` in `kuksa/val/v2/types.proto`.
- Returned pointers from message getters (`const char *`, submessage pointers,
  and numeric array pointers) are borrowed from the parent message and become
  invalid if the parent is modified or destroyed.
- Release buffers from `*_serialize()` with `kuksa_v2_buffer_free()`, and
  release error strings from `kuksa_v2_status_t` with `kuksa_v2_status_clear()`.
