# 有线 / PC-heavy 快速开始

## 目标

这条路线让更多手部 bridge 逻辑留在大电脑上。

按键语义与无线模式保持一致。

## 1. 什么时候选择这条路线

选择这条路线，如果：

- PC 已经有可用的机器人 DDS 路径
- 你希望手部 bridge 跑在 PC
- 你理解这条路线更依赖现场网卡和 DDS 可达性

如果 PC 没有干净的机器人 DDS 路径，优先用无线 / onboard-heavy。

## 2. 最重要的网络事实

PC 上关键网卡不是随便一块有线网卡，而是真正能到机器人 DDS 路径的网卡。

所以这两个概念不一定相同：

- `PC_WIRED_NIC`
- `PC_ROBOT_DDS_NIC`

已验证环境示例：

- `PC_WIFI_NIC=wlp6s0`
- `PC_WIRED_NIC=eno1`
- `PC_ROBOT_DDS_NIC=enxc8a362b326c9`
- `G1_DDS_NIC=enP8p1s0`

## 3. 查询自己的值

大电脑：

```bash
ip -br -4 addr
ip route
nmcli device status
```

G1：

```bash
ip -br -4 addr
ip route
```

不确定哪块 PC 网卡能到机器人 DDS 时，不要猜。

## 4. 进程部署位置

| 机器 | 常见进程 |
|---|---|
| G1 | `brainco_hand_server` |
| PC | `pico_manager_thread_server.py --manager` |
| PC | PC 侧 hand bridge |
| PC | SONIC deploy / policy |

## 5. 一次性准备

先读：

- [prerequisites.zh-CN.md](prerequisites.zh-CN.md)
- [networking.zh-CN.md](networking.zh-CN.md)

快速路径：

```bash
bash scripts/configure.sh
bash scripts/doctor.sh
bash scripts/bootstrap_all_wired.sh
```

确认你有：

- PC 上的 SONIC / GR00T 上游工作区
- G1 上的 hand-service
- PC 上已经能构建本 overlay 仓库

## 6. 在 PC 上构建 bridge

```bash
cd ~/robotics/g1-sonic-revo-teleop
rm -rf build
bash scripts/build.sh
```

如果 CMake 报旧路径 cache，删除 `build/` 是正确处理方式。

## 7. 每日启动顺序

### 终端 1，G1：手部服务

```bash
ssh <G1_USER>@<G1_WIFI_IP>
cd <G1_PROJECT_DIR>
bash scripts/start_g1_hand_service.sh
```

### 终端 2，大电脑：PICO manager

```bash
cd <YOUR_CLONED_REPO_DIR>
bash scripts/start_pc_manager.sh
```

期望看到：

- `ZMQ socket bound to port 5556`
- `ZMQ publisher started on port 5560`

### 终端 3，大电脑：PC 侧手部 bridge

```bash
cd <YOUR_CLONED_REPO_DIR>
bash scripts/start_pc_hand_bridge.sh
```

这一步会使用 `PC_ROBOT_DDS_NIC` 作为 PC 到机器人 DDS 路径。

### 终端 4，大电脑：SONIC deploy / policy

```bash
cd <YOUR_CLONED_REPO_DIR>
bash scripts/start_pc_deploy.sh
```

如果你的上游 deploy 命令必须不同，把这个 wrapper 当成默认模板。

## 8. 验证顺序

1. G1 上 `brainco_hand_server` 常驻
2. PC manager 发布 `5556` 和 `5560`
3. PC 侧 hand bridge 常驻
4. 身体链路能正常进入 planner 和 pose
5. 手部模式能开启，手势能到 Revo 手

## 9. 重要提醒

有线手部路径是有效路线，但不是所有新用户的默认最佳路线。

原因：

- 网卡名差异很大
- PC 到 DDS 的可达性依赖现场
- 无线 / onboard-heavy 的手部路径边界通常更清楚

如果不清楚每天启动命令，执行：

```bash
bash scripts/print_wired_startup.sh
```
