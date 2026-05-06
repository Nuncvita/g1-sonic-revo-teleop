#!/usr/bin/env bash

set -euo pipefail

ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
# shellcheck source=./load_env.sh
source "${ROOT_DIR}/scripts/load_env.sh"

require_var G1_USER
require_var G1_WIFI_IP
require_var PC_WIFI_IP
require_var GR00T_ROOT
require_var G1_PROJECT_DIR
require_var BODY_ZMQ_PORT
require_var HAND_ZMQ_PORT

echo "=== Repo doctor ==="
echo "env file: ${ENV_FILE}"
echo "repo root: ${ROOT_DIR}"
echo "pc wifi ip: ${PC_WIFI_IP}"
echo "g1 wifi ip: ${G1_WIFI_IP}"
echo "gr00t root: ${GR00T_ROOT}"
echo "g1 repo dir: ${G1_PROJECT_DIR}"
echo "body port: ${BODY_ZMQ_PORT}"
echo "hand port: ${HAND_ZMQ_PORT}"
echo

for cmd in git rsync python3 cmake ip ss; do
  if command -v "${cmd}" >/dev/null 2>&1; then
    echo "[ok] command available: ${cmd}"
  else
    echo "[missing] command not found: ${cmd}" >&2
  fi
done

echo
echo "=== Local upstream checks ==="
for path in \
  "${GR00T_ROOT}" \
  "${GR00T_ROOT}/.venv_teleop" \
  "${GR00T_ROOT}/gear_sonic/scripts/pico_manager_thread_server.py" \
  "${GR00T_ROOT}/gear_sonic_deploy/scripts/setup_env.sh"; do
  if [[ -e "${path}" ]]; then
    echo "[ok] ${path}"
  else
    echo "[missing] ${path}" >&2
  fi
done

echo
echo "=== Network summary ==="
ip -br -4 addr
echo
ip route get "${G1_WIFI_IP}" || true
echo
ping -c 1 "${G1_WIFI_IP}" || true
echo
ss -ltn '( sport = :5556 or sport = :5557 or sport = :5560 )' || true
echo

echo "=== Optional SSH probe ==="
ssh -o BatchMode=yes -o ConnectTimeout=5 "${G1_USER}@${G1_WIFI_IP}" "echo '[ok] ssh reachable'" || \
  echo "[info] passwordless SSH not configured or host not reachable without prompt"

echo
echo "Recommended next steps:"
echo "  bash scripts/verify_pc_stack.sh"
echo "  bash scripts/sync_to_g1.sh"
echo "  bash scripts/bootstrap_g1_ubuntu.sh --build"
echo "  bash scripts/verify_g1_hand_stack.sh"
