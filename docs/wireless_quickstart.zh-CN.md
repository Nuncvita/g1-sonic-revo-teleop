# 无线 / onboard-heavy 快速开始

## 目标

这条路线让手部 DDS 留在 G1 本机，WiFi 只传按钮级 ZMQ 消息。

操作者按键语义与有线模式保持一致。

## 1. 什么时候选择这条路线

选择这条路线，如果：

- 你能 SSH 到 G1 onboard
- 你希望手部 bridge 跑在 G1
- 你不想让手部 DDS 跨 WiFi
- 你希望长期部署边界更清楚

## 2. 机器分工

| 机器 | 本模式运行内容 |
|---|---|
| 大电脑 | PICO manager，SONIC deploy / policy |
| G1 | `brainco_hand_server`、`pico_revos_mapper.py`、`hand_bridge_stdin` |

这叫 onboard-heavy，是指手部路径下沉到 G1，不是说所有身体进程都必须跑到 G1。

## 3. 一次性准备

先读：

- [prerequisites.zh-CN.md](prerequisites.zh-CN.md)
- [networking.zh-CN.md](networking.zh-CN.md)

快速路径：

```bash
bash scripts/configure.sh
bash scripts/doctor.sh
bash scripts/bootstrap_all_wireless.sh
```

这个流程会安装基础包、检查 PC 侧上游环境、同步仓库到 G1、在 G1 编译 bridge，并跑 G1 侧检查。

推荐目录：

```text
PC:
  ~/robotics/GR00T-WholeBodyControl
  ~/robotics/g1-sonic-revo-teleop
  ~/robotics/brainco_hand_service

G1:
  /home/unitree/project/g1-sonic-revo-teleop
  /home/unitree/brainco_hand_service
```

如果目录不同，改 `configs/network.env`。

## 4. 查询网络值

大电脑：

```bash
ip -br -4 addr
ip route
nmcli device status
ip route get <G1_WIFI_IP>
```

G1：

```bash
ip -br -4 addr
ip route
ping -c 3 <PC_WIFI_IP>
```

一个已验证示例：

- `PC_WIFI_NIC=wlp6s0`
- `PC_WIFI_IP=192.168.2.6`
- `G1_WIFI_IP=192.168.2.47`
- `G1_DDS_NIC=enP8p1s0`

这些只是示例，不是所有人都要照抄。

## 5. 同步并在 G1 构建

如果不想用 `bootstrap_all_wireless.sh`，可以手动：

```bash
bash scripts/sync_to_g1.sh
bash scripts/bootstrap_g1_ubuntu.sh --build
bash scripts/verify_g1_hand_stack.sh
```

期望 G1 上有：

- `build/hand_bridge_state_probe`
- `build/hand_bridge_stdin`

如果遇到 CMake cache 路径不一致，删除 `build/` 后重新构建。

## 6. 准备 G1 手部服务

G1 上：

```bash
cd /home/unitree/brainco_hand_service/bin
./brainco_hand_server --network <G1_DDS_NIC>
```

期望：

- 左右手都绑定成功
- 服务常驻不退出
- 串口设备对服务可见

## 7. 每日启动顺序

### 终端 1，G1：手部服务

```bash
ssh <G1_USER>@<G1_WIFI_IP>
cd <G1_PROJECT_DIR>
bash scripts/start_g1_hand_service.sh
```

### 终端 2，G1：onboard 手部桥接

```bash
ssh <G1_USER>@<G1_WIFI_IP>
cd <G1_PROJECT_DIR>
bash scripts/start_g1_hand_bridge.sh
```

你应该看到 mapper 连接：

```text
tcp://<PC_WIFI_IP>:5560
```

### 终端 3，大电脑：PICO manager

```bash
cd <YOUR_CLONED_REPO_DIR>
bash scripts/start_pc_manager.sh
```

期望看到：

- `ZMQ socket bound to port 5556`
- `ZMQ publisher started on port 5560`

### 终端 4，大电脑：SONIC deploy / policy

```bash
cd <YOUR_CLONED_REPO_DIR>
bash scripts/start_pc_deploy.sh
```

如果你的上游 deploy 命令必须不同，把这个 wrapper 当成默认模板，在一处改。

## 8. 第一次验证顺序

1. `brainco_hand_server` 常驻
2. `run_pico_revos_onboard.sh` 常驻
3. PC manager 发布 `5556` 和 `5560`
4. 身体链路能进入 planner 和 pose
5. 手部模式能开启，并且不抢身体组合键

## 9. 第一次组合操作

推荐顺序：

1. 等身体和手部按钮 publisher 都启动
2. 按 `A + B + X + Y`
3. 松开四个按键
4. 按 `A + X`
5. 松开两个按键
6. 按 `Left Grip + Right Grip`
7. 松开两个 grip
8. 使用单键手势

见 [controls.zh-CN.md](controls.zh-CN.md)。

## 10. 这里的无线是什么意思

无线不等于所有消息都跨 WiFi。

本模式里：

- PC 和 G1 之间用 WiFi 传高层 ZMQ
- 手部真正执行路径到 G1 后留在机器人本机

## 11. 出错先看什么

先跑：

```bash
bash scripts/doctor.sh
```

再看：

- [troubleshooting.zh-CN.md](troubleshooting.zh-CN.md)
- G1 是否有 `python3-zmq` 和 `python3-msgpack`
- onboard bridge 是否真的跑在 G1
- `--host` 是否是真正可达的大电脑 WiFi IP
