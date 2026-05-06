#!/usr/bin/env bash
# PICO + Revo 手部控制 - G1 onboard 启动脚本
# 无线只接收大电脑 5560 按钮流，手部桥接在 G1 本机完成

set -euo pipefail

ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
HOST="192.168.2.6"
PORT="5560"

usage() {
    cat <<'EOF'
Usage: bash scripts/run_pico_revos_onboard.sh [--host PC_IP] [--port 5560]

Options:
  --host   PICO 按钮发布端地址，默认 192.168.2.6
  --port   ZMQ 端口，默认 5560
  -h,--help  显示帮助
EOF
}

while [[ $# -gt 0 ]]; do
    case "$1" in
        --host)
            if [[ $# -lt 2 ]]; then
                echo "Error: --host requires a value"
                usage
                exit 1
            fi
            HOST="${2:-}"
            shift 2
            ;;
        --port)
            if [[ $# -lt 2 ]]; then
                echo "Error: --port requires a value"
                usage
                exit 1
            fi
            PORT="${2:-}"
            shift 2
            ;;
        -h|--help)
            usage
            exit 0
            ;;
        *)
            echo "Error: unknown argument: $1"
            usage
            exit 1
            ;;
    esac
done

if [[ -z "$HOST" || -z "$PORT" ]]; then
    echo "Error: --host and --port must not be empty"
    usage
    exit 1
fi

if ! command -v python3 >/dev/null 2>&1; then
    echo "Error: python3 not found"
    exit 1
fi

if ! python3 -c "import zmq, msgpack" >/dev/null 2>&1; then
    echo "Error: python3 is missing zmq or msgpack"
    echo "Install on G1 with:"
    echo "  sudo apt update && sudo apt install -y python3-zmq python3-msgpack"
    exit 1
fi

if [[ ! -x "$ROOT_DIR/build/hand_bridge_stdin" ]]; then
    echo "Error: $ROOT_DIR/build/hand_bridge_stdin not found or not executable"
    echo "Run: bash $ROOT_DIR/scripts/build.sh"
    exit 1
fi

if [[ ! -f "$ROOT_DIR/tools/pico_revos_mapper.py" ]]; then
    echo "Error: $ROOT_DIR/tools/pico_revos_mapper.py not found"
    exit 1
fi

cd "$ROOT_DIR"

echo "=== 清理旧进程 ==="
pkill -f "pico_revos_mapper.py" 2>/dev/null || true
pkill -f "hand_bridge_stdin" 2>/dev/null || true
sleep 1
echo "✓ 旧进程已清理"
echo

TIMESTAMP="$(date +%Y-%m-%d_%H-%M-%S)"
LOG_DIR="$ROOT_DIR/logs/${TIMESTAMP}_pico_revos_onboard"
mkdir -p "$LOG_DIR"

echo "=== PICO Revo Hand Control Bridge (G1 onboard) ==="
echo "pc host: $HOST"
echo "zmq port: $PORT"
echo "log dir: $LOG_DIR"
echo

FIFO_PATH="$LOG_DIR/hand_commands.fifo"
mkfifo "$FIFO_PATH"

CLEANED_UP=0
cleanup() {
    if [[ "$CLEANED_UP" -eq 1 ]]; then
        return
    fi
    CLEANED_UP=1

    echo
    echo "shutting down..."
    if [[ -n "${STDIN_PID:-}" ]]; then
        kill "$STDIN_PID" 2>/dev/null || true
    fi
    if [[ -n "${MAPPER_PID:-}" ]]; then
        kill "$MAPPER_PID" 2>/dev/null || true
    fi
    rm -f "$FIFO_PATH"
    echo "done."
}

trap cleanup EXIT INT TERM

echo "starting hand_bridge_stdin..."
"$ROOT_DIR/build/hand_bridge_stdin" \
    --csv "$LOG_DIR/hand_commands.csv" \
    < "$FIFO_PATH" \
    > "$LOG_DIR/hand_bridge_stdin.log" 2>&1 &
STDIN_PID=$!
echo "hand_bridge_stdin started (PID: $STDIN_PID)"

sleep 2

if ! kill -0 "$STDIN_PID" 2>/dev/null; then
    echo "Error: hand_bridge_stdin failed to start"
    echo "Check log: $LOG_DIR/hand_bridge_stdin.log"
    cat "$LOG_DIR/hand_bridge_stdin.log"
    exit 1
fi

echo
echo "starting pico_revos_mapper..."
echo "waiting for PICO button messages from tcp://$HOST:$PORT ..."
echo

python3 "$ROOT_DIR/tools/pico_revos_mapper.py" \
    --host "$HOST" \
    --port "$PORT" \
    > "$FIFO_PATH" &
MAPPER_PID=$!
echo "pico_revos_mapper started (PID: $MAPPER_PID)"
echo "tip: hand_bridge_stdin log -> $LOG_DIR/hand_bridge_stdin.log"
echo

set +e
while true; do
    if ! kill -0 "$STDIN_PID" 2>/dev/null; then
        wait "$STDIN_PID"
        EXIT_CODE=$?
        echo
        echo "Error: hand_bridge_stdin exited (PID: $STDIN_PID, code: $EXIT_CODE)"
        echo "Check log: $LOG_DIR/hand_bridge_stdin.log"
        echo "---- hand_bridge_stdin.log tail ----"
        tail -n 80 "$LOG_DIR/hand_bridge_stdin.log" 2>/dev/null || true
        echo "------------------------------------"
        exit "$EXIT_CODE"
    fi

    if ! kill -0 "$MAPPER_PID" 2>/dev/null; then
        wait "$MAPPER_PID"
        EXIT_CODE=$?
        echo
        echo "Error: pico_revos_mapper exited (PID: $MAPPER_PID, code: $EXIT_CODE)"
        echo "If hand_bridge_stdin is still running, it will be stopped by cleanup."
        echo "Check whether tcp://$HOST:$PORT is publishing valid msgpack button messages."
        exit "$EXIT_CODE"
    fi

    sleep 0.5
done
