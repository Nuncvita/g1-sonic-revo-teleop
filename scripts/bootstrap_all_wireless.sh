#!/usr/bin/env bash

set -euo pipefail

ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"

cd "${ROOT_DIR}"

bash scripts/bootstrap_pc_ubuntu.sh
bash scripts/verify_pc_stack.sh
bash scripts/sync_to_g1.sh
bash scripts/bootstrap_g1_ubuntu.sh --build
bash scripts/verify_g1_hand_stack.sh

echo
echo "Wireless bootstrap flow completed."
echo "Next:"
echo "  bash scripts/print_wireless_startup.sh"
