#!/usr/bin/env bash

set -euo pipefail

ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
# shellcheck source=./load_env.sh
source "${ROOT_DIR}/scripts/load_env.sh"

require_var GR00T_ROOT

cd "${GR00T_ROOT}"
source .venv_teleop/bin/activate
exec python gear_sonic/scripts/pico_manager_thread_server.py --manager --vis_vr3pt "$@"
