#!/usr/bin/env bash
# PC-heavy hand bridge launcher.
# Uses a FIFO so the mapper and hand bridge can stay decoupled.

set -euo pipefail

ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
cd "$ROOT_DIR"

# 自动清理旧进程（每次启动前）
echo "=== 清理旧进程 ==="
pkill -9 -f "pico_revos_mapper" 2>/dev/null || true
pkill -9 -f "hand_bridge_stdin" 2>/dev/null || true
sleep 1
echo "✓ 旧进程已清理"
echo ""

# 检查环境变量
if [ -z "$PC_REAL_NIC" ]; then
    echo "Error: PC_REAL_NIC not set"
    echo "Usage: PC_REAL_NIC=<PC_ROBOT_DDS_NIC> bash $0"
    exit 1
fi

# 创建日志目录
TIMESTAMP=$(date +%Y-%m-%d_%H-%M-%S)
LOG_DIR="$ROOT_DIR/logs/${TIMESTAMP}_pico_revos"
mkdir -p "$LOG_DIR"

echo "=== PICO Revo Hand Control Bridge ==="
echo "network: $PC_REAL_NIC"
echo "ZMQ port: 5560"
echo ""
echo "log dir: $LOG_DIR"

# 创建命名管道
FIFO_PATH="$LOG_DIR/hand_commands.fifo"
mkfifo "$FIFO_PATH"

# 清理函数
cleanup() {
    echo ""
    echo "shutting down..."
    if [ -n "$STDIN_PID" ]; then
        kill $STDIN_PID 2>/dev/null || true
    fi
    if [ -n "$MAPPER_PID" ]; then
        kill $MAPPER_PID 2>/dev/null || true
    fi
    rm -f "$FIFO_PATH"
    echo "done."
}

trap cleanup EXIT INT TERM

# 启动hand_bridge_stdin（后台，从FIFO读取）
echo "starting hand_bridge_stdin..."
"$ROOT_DIR/build/hand_bridge_stdin" \
    --network "$PC_REAL_NIC" \
    --csv "$LOG_DIR/hand_commands.csv" \
    < "$FIFO_PATH" \
    > "$LOG_DIR/hand_bridge_stdin.log" 2>&1 &
STDIN_PID=$!
echo "hand_bridge_stdin started (PID: $STDIN_PID)"

# 等待DDS连接建立
sleep 2

# 检查hand_bridge_stdin是否还在运行
if ! kill -0 $STDIN_PID 2>/dev/null; then
    echo "Error: hand_bridge_stdin failed to start"
    echo "Check log: $LOG_DIR/hand_bridge_stdin.log"
    cat "$LOG_DIR/hand_bridge_stdin.log"
    exit 1
fi

# 启动pico_revos_mapper（前台，输出到FIFO）
echo ""
echo "starting pico_revos_mapper..."
echo "waiting for PICO button messages on ZMQ port 5560..."
echo ""

# mapper输出到FIFO
python3 "$ROOT_DIR/tools/pico_revos_mapper.py" > "$FIFO_PATH" &
MAPPER_PID=$!

# 等待mapper或stdin退出
wait $MAPPER_PID 2>/dev/null || wait $STDIN_PID 2>/dev/null

cleanup
