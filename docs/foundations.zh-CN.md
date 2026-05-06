# 基础概念

这份文档给不熟悉机器人软件栈的读者做缓冲。

目标是先看懂名词，再看 quickstart。

## 1. 信号、消息、进程、服务

| 名词 | 白话解释 | 本项目例子 |
|---|---|---|
| 信号 | 系统里产生的信息 | 身体姿态、按键、手指目标 |
| 消息 | 携带信号的一包结构化数据 | ZMQ msgpack、DDS 命令 |
| 进程 | 正在运行的程序 | `pico_manager_thread_server.py` |
| 服务 | 常驻提供能力的进程 | `brainco_hand_server` |
| 终端 | 启动进程的 shell 窗口 | G1 终端跑手部服务 |

可以理解成：

```text
终端启动进程
进程提供服务
服务收发消息
消息承载信号
```

## 2. 网卡、IP、端口、host

| 名词 | 白话解释 | 例子 |
|---|---|---|
| 网卡 | 一台机器的网络接口 | `wlp6s0`、`eno1` |
| IP | 这块网卡的地址 | `192.168.2.6` |
| 端口 | 同一个 IP 上的服务编号 | `5556`、`5560` |
| host | 要连接的目标机器 | `--host <PC_WIFI_IP>` |
| localhost | 当前这台机器自己 | G1 上的 localhost 是 G1 |

关键规则：

```text
PC 的 localhost 不是 G1 的 localhost
```

跨机器通信时要写对方 IP。

## 3. bind 和 connect

| 动作 | 含义 | 本项目例子 |
|---|---|---|
| `bind` | 在本机开端口等别人连 | PC manager bind `*:5556` |
| `connect` | 主动连别人开的端口 | G1 mapper connect `<PC_WIFI_IP>:5560` |

身体路径：

```text
PC bind 5556
consumer connect PC:5556
```

手部按钮路径：

```text
PC bind 5560
G1 mapper connect PC:5560
```

## 4. ZMQ 是什么

ZMQ 在这里可以理解成跨进程、跨机器的软件消息管道。

本项目用它传：

- `5556` 身体遥操消息
- `5557` 反馈消息
- `5560` 手部按钮消息

ZMQ 不是电机底层控制，也不是串口。

## 5. DDS 是什么

DDS 是机器人侧实时消息总线。

例子：

- `rt/lowstate`
- `rt/lowcmd`
- `rt/brainco/left/cmd`
- `rt/brainco/right/state`

本项目里：

- ZMQ 用于跨机器高层消息
- DDS 用于机器人侧控制消息

## 6. DDS topic

DDS topic 是 DDS 里的频道名。

例如：

```text
rt/brainco/left/cmd
```

可以读成：

- `rt`：实时命名空间
- `brainco`：手部子系统
- `left`：左手
- `cmd`：命令消息

## 7. 串口、USB、RS485、Modbus

Revo 手不是直接被 ZMQ 或 DDS 控制。

大致路径是：

```text
DDS 手部命令
  -> hand service
  -> USB 串口
  -> RS485 / Modbus RTU
  -> Revo 手
```

`brainco_hand_server` 就是软件消息和真实手之间的翻译器。

## 8. FIFO 和 stdin

`stdin` 是程序标准输入。

FIFO 是 Linux 命名管道。

无线 hand path 里：

```text
pico_revos_mapper.py 输出文本命令
  -> FIFO
  -> hand_bridge_stdin 读取 stdin
  -> DDS 手部命令
```

## 9. G1 onboard 和控制侧

G1 不是简单的一台电脑。

| 部分 | 作用 |
|---|---|
| G1 onboard / Orin | 你 SSH 进去的 Linux 机器 |
| 控制侧 | 更接近机器人低层控制路径 |

PC 能连上 G1 WiFi，不代表 PC 直接进入了机器人内部控制总线。

## 10. 三个重要端口

| 端口 | 作用 |
|---|---|
| `5556` | 身体 ZMQ |
| `5557` | 反馈 ZMQ |
| `5560` | 手部按钮 ZMQ |

## 11. 分层理解

可以按层理解：

```text
人的输入
  -> 传输层
  -> bridge / 翻译层
  -> 机器人侧控制层
  -> 物理执行层
```

本项目对应：

- 人的输入：PICO 姿态和按键
- 传输层：ZMQ、FIFO
- bridge：mapper、hand bridge
- 机器人侧控制：DDS、robot service
- 物理执行：机器人身体、Revo 手

排障时问四个问题：

1. 哪一层坏了
2. 哪台机器上坏了
3. 哪种协议坏了
4. 哪个端口、topic 或设备坏了
