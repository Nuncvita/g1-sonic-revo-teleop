#!/usr/bin/env bash

set -euo pipefail

ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"

sudo apt update
sudo apt install -y \
  git \
  rsync \
  tmux \
  python3 \
  python3-venv \
  python3-pip \
  build-essential \
  cmake \
  python3-zmq \
  python3-msgpack

if [[ ! -f "${ROOT_DIR}/configs/network.env" ]]; then
  cp "${ROOT_DIR}/configs/network.env.example" "${ROOT_DIR}/configs/network.env"
  echo "Created ${ROOT_DIR}/configs/network.env from the example file."
  echo "Edit it before running the start or sync scripts."
fi

echo
echo "PC bootstrap complete."
echo "Next recommended steps:"
echo "  1. Edit configs/network.env"
echo "  2. Obtain the upstream GR00T / SONIC workspace"
echo "  3. Run: bash scripts/verify_pc_stack.sh"
echo "  4. Run: bash scripts/doctor.sh"
