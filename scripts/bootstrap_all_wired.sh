#!/usr/bin/env bash

set -euo pipefail

ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"

cd "${ROOT_DIR}"

bash scripts/bootstrap_pc_ubuntu.sh
bash scripts/verify_pc_stack.sh

echo
echo "Wired bootstrap flow completed."
echo "Before first run, make sure:"
echo "  1. the robot-side hand service exists on G1"
echo "  2. PC_ROBOT_DDS_NIC in configs/network.env is correct"
echo "Then print the startup steps with:"
echo "  bash scripts/print_wired_startup.sh"
