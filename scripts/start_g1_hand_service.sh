#!/usr/bin/env bash

set -euo pipefail

ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
# shellcheck source=./load_env.sh
source "${ROOT_DIR}/scripts/load_env.sh"

require_var G1_HAND_SERVICE_DIR
require_var G1_DDS_NIC

cd "${G1_HAND_SERVICE_DIR}/bin"
exec ./brainco_hand_server --network "${G1_DDS_NIC}" "$@"
