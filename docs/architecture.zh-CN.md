# 架构说明

## 系统目标

保留 SONIC 身体遥操，同时加入兼容的 Revo 手部控制。

同一套手部按键语义应该同时适用于：

- 有线 / PC-heavy
- 无线 / onboard-heavy

## 1. 机器和角色

| 机器 / 部件 | 角色 |
|---|---|
| PICO 头显和手柄 | 产生身体追踪和按键输入 |
| 大电脑 | 运行 PICO manager，发布 ZMQ |
| G1 onboard Linux | 无线手部路径里运行 bridge 和服务 |
| G1 控制侧 | 参与身体控制和实时 topic |
| Revo 手 | 物理手部执行器 |

## 1.5 系统框图

如果你在找“系统框图”，当前有两个位置：

- 本节下面的 Mermaid 图：可以直接在 GitHub Markdown 中渲染。
- 未来正式图片位置：`../media/architecture.png`。这个 PNG 目前还是待补素材，可以从下面这张图导出。

```mermaid
flowchart LR
  subgraph Operator["Operator side / 大电脑"]
    PICO["PICO headset + controllers"]
    Manager["PICO manager\nbody ZMQ 5556\nhand-button ZMQ 5560"]
    Deploy["SONIC / GR00T deploy\npolicy / planner"]
    PCBridge["PC hand bridge\nwired mode only"]
  end

  subgraph G1["Unitree G1"]
    Body["G1 body control chain"]
    Mapper["pico_revos_mapper.py\nwireless mode"]
    Bridge["hand_bridge_stdin\nlocal hand bridge"]
    DDS["local DDS\nrt/brainco/*/*"]
    Service["brainco_hand_server"]
    Hands["BrainCo Revo hands"]
  end

  PICO --> Manager
  Manager -->|"body ZMQ 5556"| Deploy
  Deploy --> Body

  Manager -->|"wireless hand-button ZMQ 5560"| Mapper
  Mapper --> Bridge
  Bridge --> DDS
  DDS --> Service
  Service --> Hands

  Manager -->|"wired / PC-heavy hand path"| PCBridge
  PCBridge -->|"robot-facing DDS path"| Service
```

## 2. 共享身体路径

两种模式共享身体路径：

```text
PICO
  -> pico_manager_thread_server.py
  -> ZMQ 5556
  -> SONIC deploy / policy
  -> G1 body control chain
```

本仓库不替代上游身体栈，而是保证手部路径和身体路径兼容。

## 3. 无线 / onboard-heavy 手部路径

```text
PICO buttons
  -> PC hand publisher
  -> ZMQ 5560 over WiFi
  -> G1 pico_revos_mapper.py
  -> FIFO / stdin
  -> hand_bridge_stdin
  -> local DDS rt/brainco/*/*
  -> brainco_hand_server
  -> USB serial / RS485 / Modbus RTU
  -> Revo hands
```

含义：

- PC 发布按钮级消息
- G1 接收按钮消息
- DDS 手部 bridge 留在 G1
- 真实手部服务留在 G1

这条路线的关键是避免让高频手部 DDS 跨 WiFi。

## 4. 有线 / PC-heavy 手部路径

```text
PICO buttons
  -> PC hand publisher
  -> PC-side mapper / bridge path
  -> PC robot-facing DDS NIC
  -> robot-side hand service path
  -> Revo hands
```

含义：

- 更多手部 bridge 留在 PC
- PC 必须有可用的机器人 DDS 路径
- 这条路线更依赖现场网络

## 5. 总信号视图

```text
body tracking
  -> body ZMQ
  -> body deploy
  -> body DDS / robot control

button input
  -> hand-button ZMQ
  -> hand bridge
  -> hand DDS
  -> hand service
  -> physical hand bus
```

## 6. 终端视图

无线手部布局：

| 终端 | 机器 | 进程 |
|---|---|---|
| 终端 1 | G1 | `brainco_hand_server` |
| 终端 2 | G1 | `run_pico_revos_onboard.sh` |
| 终端 3 | PC | `pico_manager_thread_server.py --manager` |
| 终端 4 | PC | SONIC deploy / policy |

有线手部布局：

| 终端 | 机器 | 进程 |
|---|---|---|
| 终端 1 | G1 | `brainco_hand_server` |
| 终端 2 | PC | `pico_manager_thread_server.py --manager` |
| 终端 3 | PC | PC 侧 hand bridge |
| 终端 4 | PC | SONIC deploy / policy |

## 7. 设计规则

- 身体组合键优先于手势
- 两种部署共享同一张按键表
- `5556` 是身体 ZMQ
- `5557` 是反馈 ZMQ
- `5560` 是手部按钮 ZMQ
- 无线手部模式下，手部 DDS 留在 G1

## 8. 接下来读什么

1. [networking.zh-CN.md](networking.zh-CN.md)
2. [controls.zh-CN.md](controls.zh-CN.md)
3. [mode_comparison.zh-CN.md](mode_comparison.zh-CN.md)
