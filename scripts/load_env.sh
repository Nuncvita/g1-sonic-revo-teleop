#!/usr/bin/env bash

set -euo pipefail

ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
EXAMPLE_ENV_FILE="${ROOT_DIR}/configs/network.env.example"
LEGACY_EXAMPLE_ENV_FILE="${ROOT_DIR}/configs/network_example.env"
ENV_FILE="${G1_SONIC_REVO_ENV:-${ROOT_DIR}/configs/network.env}"

die() {
  echo "Error: $*" >&2
  return 1 2>/dev/null || exit 1
}

if [[ ! -f "${ENV_FILE}" ]]; then
  cat >&2 <<EOF
Error: ${ENV_FILE} not found.

Create it first:
  cp ${EXAMPLE_ENV_FILE} ${ROOT_DIR}/configs/network.env

If you prefer the legacy example filename:
  cp ${LEGACY_EXAMPLE_ENV_FILE} ${ROOT_DIR}/configs/network.env
EOF
  return 1 2>/dev/null || exit 1
fi

set -a
# shellcheck source=/dev/null
source "${ENV_FILE}"
set +a

require_var() {
  local name="$1"
  if [[ -z "${!name:-}" ]]; then
    die "required variable '${name}' is empty in ${ENV_FILE}"
  fi
}

export ROOT_DIR
export EXAMPLE_ENV_FILE
export LEGACY_EXAMPLE_ENV_FILE
export ENV_FILE
