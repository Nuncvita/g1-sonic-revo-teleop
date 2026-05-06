#!/usr/bin/env python3
"""
PICO按键到Revo手势的映射器（重写版）

订阅PICO按钮ZMQ消息，解析按键状态，转换成手势命令，通过stdin发送给hand_bridge_stdin

关键改进：
1. 分离组合键和单键的边缘检测状态，避免状态污染
2. 优先检测组合键，检测到后立即返回
3. 切换目标手时清空所有按键状态
4. 参考SONIC的组合键检测实现
"""

import sys
import time


def require_module(module_name, apt_package):
    try:
        return __import__(module_name)
    except ModuleNotFoundError as exc:
        print(f"[mapper] missing python module: {module_name}", file=sys.stderr)
        print("[mapper] install it on G1 with:", file=sys.stderr)
        print(f"  sudo apt update && sudo apt install -y {apt_package}", file=sys.stderr)
        raise SystemExit(1) from exc


zmq = require_module("zmq", "python3-zmq")
msgpack = require_module("msgpack", "python3-msgpack")


class PicoRevosMapper:
    def __init__(self, zmq_host="localhost", zmq_port=5560, debug=False):
        self.zmq_host = zmq_host
        self.zmq_port = zmq_port
        self.debug = debug
        self.context = zmq.Context()
        self.socket = self.context.socket(zmq.SUB)
        self.socket.connect(f"tcp://{zmq_host}:{zmq_port}")
        self.socket.setsockopt(zmq.SUBSCRIBE, b"")

        # 状态跟踪
        self.hand_control_mode = False
        self.target_hand = "left"
        self.continuous_mode = False
        self.suppress_until_release = False
        self.showcase_index = 0
        self.showcase_actions = [
            ("thumbs_up", None),
            ("peace", None),
            ("heart_single", None),
            ("heart_pair", "both"),
            ("middle_finger", None),
            ("pinky_up", None),
        ]

        # 分离的按键状态（避免状态污染）
        self.prev_single_keys = {}  # 单键状态：A, B, X, Y
        self.prev_triggers = {}     # Trigger/Grip状态
        self.prev_clicks = {}       # Click状态：Right Stick Click等

        print(f"[mapper] connected to ZMQ tcp://{zmq_host}:{zmq_port}", file=sys.stderr)
        print("[mapper] waiting for PICO button messages...", file=sys.stderr)
        if self.debug:
            print("[mapper] DEBUG MODE ENABLED", file=sys.stderr)

    def detect_edge(self, key_name, current_state, state_dict):
        """
        检测按键上升沿（从未按下到按下）
        使用独立的状态字典，避免不同类型按键之间的状态污染
        """
        prev = state_dict.get(key_name, False)
        state_dict[key_name] = current_state
        edge = current_state and not prev

        if self.debug and edge:
            print(f"[DEBUG] Edge detected: {key_name}", file=sys.stderr)

        return edge

    def send_command(self, side, gesture):
        """发送命令到hand_bridge_stdin"""
        cmd = f"{side} {gesture}\n"
        print(cmd, end='', flush=True)
        print(f"[mapper] sent: {side} {gesture}", file=sys.stderr)

    def send_custom(self, side, finger_values):
        """发送自定义手指值"""
        values_str = " ".join(f"{v:.2f}" for v in finger_values)
        cmd = f"{side} custom {values_str}\n"
        print(cmd, end='', flush=True)
        print(f"[mapper] sent: {side} custom {values_str}", file=sys.stderr)

    def send_next_showcase(self):
        gesture, forced_side = self.showcase_actions[self.showcase_index]
        self.showcase_index = (self.showcase_index + 1) % len(self.showcase_actions)
        side = forced_side or self.target_hand
        self.send_command(side, gesture)
        print(
            f"[mapper] showcase next: {self.showcase_actions[self.showcase_index][0]}",
            file=sys.stderr,
        )

    def clear_all_button_states(self):
        """清空所有按键状态，用于切换目标手时重置"""
        self.prev_single_keys.clear()
        self.prev_triggers.clear()
        self.prev_clicks.clear()
        if self.debug:
            print("[DEBUG] All button states cleared", file=sys.stderr)

    @staticmethod
    def controls_active(buttons, triggers):
        face_active = any(bool(buttons.get(name, False)) for name in ("A", "B", "X", "Y"))
        click_active = bool(buttons.get("right_stick_click", False))
        trigger_active = (
            triggers.get("left_trigger", 0.0) > 0.05
            or triggers.get("right_trigger", 0.0) > 0.05
            or triggers.get("left_grip", 0.0) > 0.05
            or triggers.get("right_grip", 0.0) > 0.05
        )
        return face_active or click_active or trigger_active

    def process_message(self, msg):
        """处理PICO按钮消息"""
        # 检查是否进入/退出手部控制模式（只在状态变化时打印）
        if 'hand_control_mode' in msg:
            new_mode = msg['hand_control_mode']
            if new_mode != self.hand_control_mode:  # 只在状态变化时处理
                self.hand_control_mode = new_mode
                self.suppress_until_release = True
                if self.hand_control_mode:
                    print("\n" + "="*60, file=sys.stderr)
                    print("🤖 [HAND CONTROL MODE ACTIVATED] 🤖", file=sys.stderr)
                    print("="*60 + "\n", file=sys.stderr)
                    # 进入手部控制模式时清空所有状态
                    self.clear_all_button_states()
                else:
                    print("\n" + "="*60, file=sys.stderr)
                    print("🔴 [HAND CONTROL MODE DEACTIVATED] 🔴", file=sys.stderr)
                    print("="*60 + "\n", file=sys.stderr)
                    return

        if not self.hand_control_mode:
            return

        # 更新目标手
        if 'target_hand' in msg:
            old_target = self.target_hand
            self.target_hand = msg['target_hand']
            if old_target != self.target_hand:
                # 切换目标手时，清空所有按键状态
                self.clear_all_button_states()
                print(f"[mapper] target hand: {old_target} → {self.target_hand}", file=sys.stderr)

        # 更新连续控制模式（只在状态变化时打印）
        if 'continuous_mode' in msg:
            new_continuous = msg['continuous_mode']
            if new_continuous != self.continuous_mode:  # 只在状态变化时处理
                self.continuous_mode = new_continuous
                if self.continuous_mode:
                    print("[mapper] entered continuous control mode", file=sys.stderr)
                else:
                    print("[mapper] exited continuous control mode", file=sys.stderr)

        buttons = msg.get('buttons', {})
        triggers = msg.get('triggers', {})

        if msg.get('input_locked', False) or msg.get('body_combo_active', False):
            self.clear_all_button_states()
            if self.debug:
                print(
                    f"[DEBUG] input locked by body mode: {msg.get('body_stream_mode', 'unknown')}",
                    file=sys.stderr,
                )
            return

        if self.suppress_until_release:
            if self.controls_active(buttons, triggers):
                return
            self.suppress_until_release = False
            self.clear_all_button_states()

        # 连续控制模式：Right Trigger控制手指开合
        if self.continuous_mode:
            right_trigger = triggers.get('right_trigger', 0.0)
            if right_trigger > 0.01:
                finger_values = [right_trigger] * 6
                self.send_custom(self.target_hand, finger_values)
            return

        # 获取所有按键状态
        a_pressed = buttons.get('A', False)
        b_pressed = buttons.get('B', False)
        x_pressed = buttons.get('X', False)
        y_pressed = buttons.get('Y', False)
        right_stick_click = buttons.get('right_stick_click', False)
        left_trigger = triggers.get('left_trigger', 0.0)
        right_trigger = triggers.get('right_trigger', 0.0)
        left_grip = triggers.get('left_grip', 0.0)
        right_grip = triggers.get('right_grip', 0.0)

        if self.debug:
            print(f"[DEBUG] Buttons: A={a_pressed} B={b_pressed} X={x_pressed} Y={y_pressed}", file=sys.stderr)
            print(
                f"[DEBUG] Triggers: LT={left_trigger:.2f} RT={right_trigger:.2f} "
                f"LG={left_grip:.2f} RG={right_grip:.2f}",
                file=sys.stderr,
            )

        # 右摇杆点击不占用 SONIC 的左摇杆点击，用作展示动作入口。
        if self.detect_edge('right_stick_click', right_stick_click, self.prev_clicks):
            self.send_next_showcase()
            return

        # ===== 单键和模拟量手势映射 =====
        if self.detect_edge('A', a_pressed, self.prev_single_keys):
            self.send_command(self.target_hand, 'open_release')
            return

        if self.detect_edge('B', b_pressed, self.prev_single_keys):
            self.send_command(self.target_hand, 'power_wrap')
            return

        if self.detect_edge('X', x_pressed, self.prev_single_keys):
            self.send_command(self.target_hand, 'precision_tip_pinch')
            return

        if self.detect_edge('Y', y_pressed, self.prev_single_keys):
            self.send_command(self.target_hand, 'key_lateral_pinch')
            return

        lt_pressed = left_trigger > 0.5
        if self.detect_edge('left_trigger', lt_pressed, self.prev_triggers):
            self.send_command(self.target_hand, 'tripod_pick')
            return

        rt_pressed = right_trigger > 0.5
        if self.detect_edge('right_trigger', rt_pressed, self.prev_triggers):
            self.send_command(self.target_hand, 'point_press')
            return

        lg_pressed = left_grip > 0.95
        if self.detect_edge('left_grip', lg_pressed, self.prev_triggers):
            self.send_command(self.target_hand, 'hook_pull')
            return

        rg_pressed = right_grip > 0.95
        if self.detect_edge('right_grip', rg_pressed, self.prev_triggers):
            self.send_command(self.target_hand, 'thumbs_up')
            return

    def run(self):
        """主循环"""
        try:
            while True:
                try:
                    raw_msg = self.socket.recv(flags=zmq.NOBLOCK)
                    msg = msgpack.unpackb(raw_msg, raw=False)
                    self.process_message(msg)
                except zmq.Again:
                    time.sleep(0.01)
                except Exception as e:
                    print(f"[mapper] error processing message: {e}", file=sys.stderr)
                    if self.debug:
                        import traceback
                        traceback.print_exc(file=sys.stderr)
        except KeyboardInterrupt:
            print("\n[mapper] shutting down...", file=sys.stderr)
        finally:
            self.socket.close()
            self.context.term()


if __name__ == '__main__':
    import argparse
    parser = argparse.ArgumentParser(description='PICO to Revo hand gesture mapper')
    parser.add_argument('--debug', action='store_true', help='Enable debug output')
    parser.add_argument('--host', default='localhost', help='ZMQ host (default: localhost)')
    parser.add_argument('--port', type=int, default=5560, help='ZMQ port (default: 5560)')
    args = parser.parse_args()

    mapper = PicoRevosMapper(zmq_host=args.host, zmq_port=args.port, debug=args.debug)
    mapper.run()
