#!/usr/bin/env bash

set -euo pipefail

ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
# shellcheck source=./load_env.sh
source "${ROOT_DIR}/scripts/load_env.sh"

require_var PC_ROBOT_DDS_NIC

cd "${ROOT_DIR}"
PC_REAL_NIC="${PC_ROBOT_DDS_NIC}" exec bash scripts/run_pico_revos_fixed.sh "$@"
