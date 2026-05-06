#!/usr/bin/env bash

set -euo pipefail

ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
# shellcheck source=./load_env.sh
source "${ROOT_DIR}/scripts/load_env.sh"

require_var PC_WIFI_IP
require_var HAND_ZMQ_PORT

cd "${ROOT_DIR}"
exec bash scripts/run_pico_revos_onboard.sh --host "${PC_WIFI_IP}" --port "${HAND_ZMQ_PORT}" "$@"
