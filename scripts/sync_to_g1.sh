#!/usr/bin/env bash

set -euo pipefail

ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
# shellcheck source=./load_env.sh
source "${ROOT_DIR}/scripts/load_env.sh"

require_var G1_USER
require_var G1_WIFI_IP
require_var G1_PROJECT_DIR

ssh "${G1_USER}@${G1_WIFI_IP}" "mkdir -p ${G1_PROJECT_DIR}"

rsync -av \
  --delete \
  --exclude '.git' \
  --exclude 'build' \
  --exclude 'logs' \
  --exclude '__pycache__' \
  --exclude '*.pyc' \
  "${ROOT_DIR}/" \
  "${G1_USER}@${G1_WIFI_IP}:${G1_PROJECT_DIR}/"

echo
echo "Sync complete:"
echo "  ${G1_USER}@${G1_WIFI_IP}:${G1_PROJECT_DIR}"
