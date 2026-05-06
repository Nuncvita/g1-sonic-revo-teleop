# 网络说明

这份文档解释 IP、网卡、端口、ZMQ、DDS 在本项目里各自是什么。

## 1. 公开文档规则

本仓库使用：

- 占位符写通用说明
- 真实值只作为已验证示例
- 不公开密码
- 不假设每个人的网卡名都和维护者一样

## 2. 通用占位符

- `<PC_WIFI_IP>`
- `<G1_WIFI_IP>`
- `<PC_WIFI_NIC>`
- `<PC_WIRED_NIC>`
- `<PC_ROBOT_DDS_NIC>`
- `<G1_DDS_NIC>`

## 3. 已验证示例环境

以下只是一个验证过的示例：

- `PC_WIFI_NIC=wlp6s0`
- `PC_WIRED_NIC=eno1`
- `PC_ROBOT_DDS_NIC=enxc8a362b326c9`
- `PC_WIFI_IP=192.168.2.6`
- `G1_WIFI_IP=192.168.2.47`
- `G1_DDS_NIC=enP8p1s0`

不要直接假设你的机器也是这些值。

## 4. 网卡角色很重要

同样是有线网卡，角色可能完全不同。

| 示例网卡 | 角色 | 含义 |
|---|---|---|
| `wlp6s0` | PC WiFi 网卡 | 用于 WiFi 可达性和无线 ZMQ |
| `eno1` | PC 普通有线网卡 | 普通有线网络，不一定是机器人 DDS 网卡 |
| `enxc8a362b326c9` | PC 机器人侧 DDS 网卡 | 旧有线手部路径里用于机器人 DDS |
| `enP8p1s0` | G1 DDS 网卡 | G1 本机手部 DDS / 手部服务路径 |

写文档和配置时要写角色，不只写网卡名。

## 5. 查询自己的网络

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

如果走有线 / PC-heavy 手部模式，还要确认 PC 哪块网卡能到机器人 DDS 路径。

## 6. 端口

| 端口 | 含义 | 常见方向 |
|---|---|---|
| `5556` | 身体遥操 ZMQ | PC manager -> 身体侧 consumer |
| `5557` | 反馈 ZMQ | G1 侧进程 -> PC |
| `5560` | 手部按钮 ZMQ | PC hand publisher -> 手部 mapper |

## 7. ZMQ 和 DDS 的区别

| 层 | 本项目里的用途 |
|---|---|
| ZMQ | 跨机器的高层消息，比如身体遥操和手部按钮 |
| DDS | 机器人侧实时 topic，比如身体命令、身体状态、手部命令、手部状态 |

无线手部布局里：

- `5560` 走 WiFi
- 手部 DDS topic 留在 G1 本机

这是设计选择，不是偶然。

## 8. 如何读 ZMQ 命令

看到：

```text
python3 tools/pico_revos_mapper.py --host <PC_WIFI_IP> --port 5560
```

意思是：

- 在 G1 上运行 mapper
- 连接大电脑的手部按钮发布端
- 通过 TCP 订阅手部按钮消息
- 跨机器时不能把 `localhost` 当成对方机器

## 9. 如何读 DDS topic

看到：

```text
rt/brainco/left/cmd
```

意思是：

- `rt`：实时 topic 命名空间
- `brainco`：手部子系统
- `left`：左手
- `cmd`：命令消息

看到：

```text
rt/brainco/*/*
```

这里的 `*` 是文档简写，不是命令里真的输入星号。

## 10. 密码规则

公开文档应该写：

```text
如果 SSH 提示密码，请使用你自己机器人配置的账号密码。
```

公开文档不应该写：

- 任何默认密码
- 维护者真实密码

## 11. 系统规则

本仓库真实部署默认 Linux-first。

Windows 可以看文档和编辑文件，但真实部署建议使用原生 Ubuntu。
