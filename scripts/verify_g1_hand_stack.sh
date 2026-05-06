#!/usr/bin/env bash

set -euo pipefail

ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
# shellcheck source=./load_env.sh
source "${ROOT_DIR}/scripts/load_env.sh"

require_var G1_USER
require_var G1_WIFI_IP
require_var G1_PROJECT_DIR
require_var G1_HAND_SERVICE_DIR

BUILD_AFTER=0

while [[ $# -gt 0 ]]; do
  case "$1" in
    --build)
      BUILD_AFTER=1
      shift
      ;;
    *)
      echo "Unknown argument: $1" >&2
      exit 1
      ;;
  esac
done

if [[ "${BUILD_AFTER}" -eq 1 ]]; then
  ssh -t "${G1_USER}@${G1_WIFI_IP}" \
    "cd ${G1_PROJECT_DIR} && rm -rf build && bash scripts/build.sh"
fi

ssh -t "${G1_USER}@${G1_WIFI_IP}" "
  python3 -c 'import zmq, msgpack; print(\"[ok] python3-zmq/python3-msgpack\")' &&
  test -d ${G1_HAND_SERVICE_DIR}/bin &&
  echo '[ok] hand service directory present' &&
  test -x ${G1_PROJECT_DIR}/build/hand_bridge_state_probe &&
  echo '[ok] hand_bridge_state_probe present' &&
  test -x ${G1_PROJECT_DIR}/build/hand_bridge_stdin &&
  echo '[ok] hand_bridge_stdin present'
"

echo
echo "G1-side verification passed."
