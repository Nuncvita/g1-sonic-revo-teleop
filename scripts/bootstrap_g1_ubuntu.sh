#!/usr/bin/env bash

set -euo pipefail

ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
# shellcheck source=./load_env.sh
source "${ROOT_DIR}/scripts/load_env.sh"

require_var G1_USER
require_var G1_WIFI_IP
require_var G1_PROJECT_DIR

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

ssh "${G1_USER}@${G1_WIFI_IP}" "mkdir -p ${G1_PROJECT_DIR}"
ssh -t "${G1_USER}@${G1_WIFI_IP}" \
  "sudo apt update && sudo apt install -y python3-zmq python3-msgpack build-essential cmake"

if [[ "${BUILD_AFTER}" -eq 1 ]]; then
  ssh -t "${G1_USER}@${G1_WIFI_IP}" \
    "cd ${G1_PROJECT_DIR} && rm -rf build && bash scripts/build.sh"
fi

echo
echo "G1 bootstrap complete."
if [[ "${BUILD_AFTER}" -eq 0 ]]; then
  echo "If the repo is already synced, you can now run:"
  echo "  bash scripts/verify_g1_hand_stack.sh --build"
fi
