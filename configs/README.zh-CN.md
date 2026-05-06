# 配置说明

本仓库的本地配置入口是：

```text
configs/network.env
```

生成方式：

```bash
bash scripts/configure.sh
```

也可以手动复制：

```bash
cp configs/network.env.example configs/network.env
```

## 重要变量

| 变量 | 含义 |
|---|---|
| `G1_USER` | G1 onboard 的 SSH 用户名 |
| `PC_WIFI_NIC` | PC 上用于连接 G1 的 WiFi / LAN 网卡 |
| `PC_WIRED_NIC` | PC 普通有线网卡，不一定是机器人 DDS 网卡 |
| `PC_ROBOT_DDS_NIC` | 有线 / PC-heavy 手部路径使用的机器人 DDS 网卡 |
| `PC_WIFI_IP` | G1 连接 PC 的 IP，用于 `5556` / `5560` |
| `G1_WIFI_IP` | G1 onboard 的 SSH / WiFi IP |
| `G1_DDS_NIC` | G1 上手部服务绑定的网卡 |
| `GR00T_ROOT` | PC 上 SONIC / GR00T 上游目录 |
| `G1_PROJECT_DIR` | 本仓库同步到 G1 后的位置 |
| `G1_HAND_SERVICE_DIR` | G1 上 BrainCo / Unitree hand-service 目录 |
| `BODY_ZMQ_PORT` | 身体 ZMQ 端口，通常是 `5556` |
| `BODY_FEEDBACK_ZMQ_PORT` | 反馈 ZMQ 端口，通常是 `5557` |
| `HAND_ZMQ_PORT` | 手部按钮 ZMQ 端口，通常是 `5560` |

## 安全规则

不要提交你自己的：

```text
configs/network.env
```

它已经被 `.gitignore` 排除。

可以提交的是：

```text
configs/network.env.example
```

这个文件只作为示例。
