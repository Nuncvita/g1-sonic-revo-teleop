#!/usr/bin/env bash

set -euo pipefail

ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
# shellcheck source=./load_env.sh
source "${ROOT_DIR}/scripts/load_env.sh"

require_var GR00T_ROOT

check_file() {
  local path="$1"
  if [[ -e "${path}" ]]; then
    echo "[ok] ${path}"
  else
    echo "[missing] ${path}" >&2
    return 1
  fi
}

echo "Verifying PC-side upstream stack..."

check_file "${GR00T_ROOT}"
check_file "${GR00T_ROOT}/.venv_teleop"
check_file "${GR00T_ROOT}/gear_sonic/scripts/pico_manager_thread_server.py"
check_file "${GR00T_ROOT}/gear_sonic_deploy/scripts/setup_env.sh"

python3 -m py_compile "${ROOT_DIR}/tools/pico_revos_mapper.py"

echo
echo "PC-side verification passed."
