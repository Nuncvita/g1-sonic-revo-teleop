#!/usr/bin/env bash

set -euo pipefail

ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
# shellcheck source=./load_env.sh
source "${ROOT_DIR}/scripts/load_env.sh"

require_var GR00T_ROOT
require_var PC_WIFI_IP
require_var BODY_ZMQ_PORT

cd "${GR00T_ROOT}/gear_sonic_deploy"
source scripts/setup_env.sh
exec ./deploy.sh --input-type zmq_manager --zmq-host "${PC_WIFI_IP}" --zmq-port "${BODY_ZMQ_PORT}" real "$@"
