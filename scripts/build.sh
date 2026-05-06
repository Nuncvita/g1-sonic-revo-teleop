#!/usr/bin/env bash
set -euo pipefail

ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
BUILD_DIR="${ROOT_DIR}/build"
CACHE_FILE="${BUILD_DIR}/CMakeCache.txt"

echo "root dir: ${ROOT_DIR}"
mkdir -p "${BUILD_DIR}"

if [[ -f "${CACHE_FILE}" ]]; then
  CACHED_ROOT="$(sed -n 's/^CMAKE_HOME_DIRECTORY:INTERNAL=//p' "${CACHE_FILE}" | head -n 1)"
  if [[ -n "${CACHED_ROOT}" && "${CACHED_ROOT}" != "${ROOT_DIR}" ]]; then
    echo "stale cmake cache detected:"
    echo "  cached source dir: ${CACHED_ROOT}"
    echo "  current source dir: ${ROOT_DIR}"
    echo "cleaning ${BUILD_DIR}/CMakeCache.txt and ${BUILD_DIR}/CMakeFiles ..."
    rm -f "${BUILD_DIR}/CMakeCache.txt"
    rm -rf "${BUILD_DIR}/CMakeFiles"
  fi
fi

cd "${BUILD_DIR}"

cmake ..
make -j"$(nproc)"

echo
echo "build finished:"
echo "  ${BUILD_DIR}/hand_bridge_cli"
echo "  ${BUILD_DIR}/hand_bridge_keyboard"
echo "  ${BUILD_DIR}/hand_bridge_state_probe"
echo "  ${BUILD_DIR}/hand_bridge_stdin"
echo
echo "next:"
echo "  wired mode:    PC_REAL_NIC=<PC_ROBOT_DDS_NIC> bash scripts/run_pico_revos_fixed.sh"
echo "  wireless mode: bash scripts/run_pico_revos_onboard.sh --host <PC_WIFI_IP> --port 5560"
