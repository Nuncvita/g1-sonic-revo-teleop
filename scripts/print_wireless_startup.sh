#!/usr/bin/env bash

set -euo pipefail

ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
# shellcheck source=./load_env.sh
source "${ROOT_DIR}/scripts/load_env.sh"

cat <<EOF
Wireless / onboard-heavy startup

Terminal 1 on G1:
  cd ${G1_PROJECT_DIR}
  bash scripts/start_g1_hand_service.sh

Terminal 2 on G1:
  cd ${G1_PROJECT_DIR}
  bash scripts/start_g1_hand_bridge.sh

Terminal 3 on the PC:
  cd ${ROOT_DIR}
  bash scripts/start_pc_manager.sh

Terminal 4 on the PC:
  cd ${ROOT_DIR}
  bash scripts/start_pc_deploy.sh
EOF
