# Copyright (c) 2026 Contributors to the Eclipse Foundation
#
# See the NOTICE file(s) distributed with this work for additional
# information regarding copyright ownership.
#
# This program and the accompanying materials are made available under the
# terms of the Apache License 2.0 which is available at
# http://www.apache.org/licenses/LICENSE-2.0
#
# SPDX-License-Identifier: Apache-2.0

cmake_minimum_required(VERSION 3.16)
project(kuksa_val_v2_bindings LANGUAGES C CXX)

option(KUKSA_V2_BUILD_TESTS "Build C and C++ verification tests" ON)
option(BUILD_SHARED_LIBS "Build shared libraries instead of static" OFF)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_POSITION_INDEPENDENT_CODE ON)

find_package(PkgConfig REQUIRED)
pkg_check_modules(PROTOBUF REQUIRED IMPORTED_TARGET protobuf)
pkg_check_modules(GRPCPP REQUIRED IMPORTED_TARGET grpc++)

# Generated C++ Protobuf and gRPC bindings for kuksa.val.v2
add_library(kuksa_val_v2_cpp
    kuksa/val/v2/types.pb.cc
    kuksa/val/v2/val.pb.cc
    kuksa/val/v2/val.grpc.pb.cc
)
target_include_directories(kuksa_val_v2_cpp
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>
        $<INSTALL_INTERFACE:include>
)
target_link_libraries(kuksa_val_v2_cpp
    PUBLIC
        PkgConfig::PROTOBUF
        PkgConfig::GRPCPP
)

# C-ABI (extern "C") wrapper library usable from ISO C11+ and C++17+
add_library(kuksa_val_v2_c
    src/kuksa_val_v2_c.cpp
)
target_include_directories(kuksa_val_v2_c
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>
)
target_link_libraries(kuksa_val_v2_c
    PRIVATE
        kuksa_val_v2_cpp
)
set_target_properties(kuksa_val_v2_c PROPERTIES
    C_VISIBILITY_PRESET hidden
    CXX_VISIBILITY_PRESET hidden
    VISIBILITY_INLINES_HIDDEN ON
)
if(BUILD_SHARED_LIBS)
    target_compile_definitions(kuksa_val_v2_c
        PRIVATE KUKSA_V2_C_BUILDING_SHARED
        INTERFACE KUKSA_V2_C_USE_SHARED
    )
endif()
if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(kuksa_val_v2_c PRIVATE -Wall -Wextra -Werror)
endif()

if(KUKSA_V2_BUILD_TESTS)
    enable_testing()

    add_executable(test_c_api tests/test_c_api.c)
    target_link_libraries(test_c_api PRIVATE kuksa_val_v2_c)
    if(CMAKE_C_COMPILER_ID MATCHES "GNU|Clang")
        target_compile_options(test_c_api PRIVATE -Wall -Wextra -Werror -Wpedantic)
    endif()
    add_test(NAME test_c_api COMMAND test_c_api)

    add_executable(test_cpp_interop
        tests/test_c_grpc_client.c
        tests/test_cpp_api.cpp
    )
    target_link_libraries(test_cpp_interop PRIVATE kuksa_val_v2_c kuksa_val_v2_cpp)
    if(CMAKE_C_COMPILER_ID MATCHES "GNU|Clang")
        set_source_files_properties(tests/test_c_grpc_client.c PROPERTIES
            COMPILE_OPTIONS "-Wall;-Wextra;-Werror;-Wpedantic"
        )
    endif()
    if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
        set_source_files_properties(tests/test_cpp_api.cpp PROPERTIES
            COMPILE_OPTIONS "-Wall;-Wextra;-Werror"
        )
    endif()
    add_test(NAME test_cpp_interop COMMAND test_cpp_interop)
endif()
