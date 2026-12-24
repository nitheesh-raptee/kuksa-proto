#!/usr/bin/env bash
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

set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
REPO_ROOT="$(cd "${SCRIPT_DIR}/../.." && pwd)"
OUT_DIR="${SCRIPT_DIR}"

PROTOC="${PROTOC:-protoc}"
GRPC_CPP_PLUGIN="${GRPC_CPP_PLUGIN:-$(command -v grpc_cpp_plugin)}"

if ! command -v "${PROTOC}" >/dev/null 2>&1; then
  echo "error: protoc not found (set PROTOC or install protobuf-compiler)" >&2
  exit 1
fi

if [[ -z "${GRPC_CPP_PLUGIN}" || ! -x "${GRPC_CPP_PLUGIN}" ]]; then
  echo "error: grpc_cpp_plugin not found (set GRPC_CPP_PLUGIN or install protobuf-compiler-grpc)" >&2
  exit 1
fi

rm -rf "${OUT_DIR}/kuksa"
mkdir -p "${OUT_DIR}"

# Generate C++ protobuf message bindings for all V2 protos.
"${PROTOC}" \
  -I "${REPO_ROOT}" \
  --cpp_out="${OUT_DIR}" \
  "${REPO_ROOT}/kuksa/val/v2/types.proto" \
  "${REPO_ROOT}/kuksa/val/v2/val.proto"

# Generate C++ gRPC service bindings for val.proto (defines service VAL).
"${PROTOC}" \
  -I "${REPO_ROOT}" \
  --grpc_out="${OUT_DIR}" \
  --plugin=protoc-gen-grpc="${GRPC_CPP_PLUGIN}" \
  "${REPO_ROOT}/kuksa/val/v2/val.proto"

echo "Generated V2 C++ bindings in ${OUT_DIR}/kuksa/val/v2"
