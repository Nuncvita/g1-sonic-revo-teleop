# g1-sonic-revo-teleop 中文说明

这是一个面向 Unitree G1 的非官方公开集成仓库，用来把 PICO + SONIC / GR00T 全身遥操和 BrainCo Revo 灵巧手控制整理成一套更容易部署、调试和复现的工程流程。

如果你只想照着一步一步部署，请直接看：

- [保姆级全流程部署教程](docs/full_deployment.zh-CN.md)
- [无线 / onboard-heavy 快速开始](docs/wireless_quickstart.zh-CN.md)
- [有线 / PC-heavy 快速开始](docs/wired_quickstart.zh-CN.md)
- [常见故障排查](docs/troubleshooting.zh-CN.md)

## 先给结论

本仓库可以公开，但它不是把所有第三方源码打包进来的“大仓库”。它应该是 thin overlay：

- 本仓库放你的桥接代码、部署脚本、配置示例、patch notes、架构说明和排障教程。
- SONIC / GR00T、BrainCo / Unitree hand service、Unitree SDK 等上游依赖，让读者从对应 GitHub 或合法授权来源自行 clone / 获取。
- 所有上游版本写在 [upstream/versions.md](upstream/versions.md)，这样别人能复现你验证过的组合。

## 新读者应该怎么走

| 你现在的目标 | 下一步 |
|---|---|
| 先看这是什么 | 继续读本 README |
| 我想从零部署 | 打开 [docs/full_deployment.zh-CN.md](docs/full_deployment.zh-CN.md) |
| 我只想知道要 clone 什么 | 打开 [upstream/clone_instructions.md](upstream/clone_instructions.md) |
| 我要无线部署 | 打开 [docs/wireless_quickstart.zh-CN.md](docs/wireless_quickstart.zh-CN.md) |
| 我要有线部署 | 打开 [docs/wired_quickstart.zh-CN.md](docs/wired_quickstart.zh-CN.md) |
| 我已经报错了 | 打开 [docs/troubleshooting.zh-CN.md](docs/troubleshooting.zh-CN.md) |

它的定位不是新的全身控制模型，也不是 NVIDIA、BrainCo 或 Unitree 官方 SDK。它的价值是把真实机器人现场最容易混乱的部分整理清楚：

- 哪个进程跑在哪台机器上
- 哪条链路走 ZMQ
- 哪条链路走 Unitree DDS
- 哪些消息可以走 WiFi
- 哪些控制应该留在 G1 本机
- 身体遥操按键和手部手势如何不互相抢
- 有线和无线两种部署方式如何共享同一套按键语义

## 0. 系统要求先看

这套真实机器人部署流程是 **Linux-first**。

推荐环境：

| 位置 | 推荐系统 |
|---|---|
| 大电脑 / 工作站 | Ubuntu Linux，apt 包管理 |
| G1 onboard 机器 | 厂商支持的 Linux / JetPack 环境 |
| shell | `bash` |
| 常用工具 | `ssh`、`rsync`、`ip`、`cmake`、`python3` |

当前不承诺支持：

- Windows 原生真实机器人部署
- WSL2 真实机器人部署
- Windows 下 USB、DDS、ZMQ、GPU、PICO 服务与 Linux 完全等价

Windows 可以用来看文档、编辑文件、剪 demo 视频。但真正运行 PICO + SONIC + Revo 实机链路时，建议使用原生 Ubuntu。这个要求要提前说明清楚，否则读者照着 Windows 跑到网络、DDS、USB 或 GPU 环境时会很难排查。

## 1. 你需要先有什么

完整实机流程需要：

- Unitree G1
- PICO 头显和手柄
- BrainCo Revo 灵巧手
- 一台 Ubuntu Linux 大电脑
- 能 SSH 到 G1 onboard 机器
- 可合法获取或已经安装的 SONIC / GR00T 全身遥操上游环境
- 可合法获取或已经安装的 BrainCo / Unitree 手部服务

Windows 目前不作为主部署环境。可以用 Windows 看文档或编辑文件，但真实遥操建议使用原生 Ubuntu。

## 1.5 公开仓库和上游代码边界

这个仓库可以公开，但定位要保持为 thin overlay，不要把所有第三方工程都复制进来。

本仓库应该包含：

- 你自己整理的可公开桥接代码
- 部署脚本和配置示例
- patch 说明
- README、教程、架构、网络、故障排查和 attribution 文档

本仓库不应该直接包含：

- 完整 NVIDIA SONIC / GR00T 上游工程
- 完整 BrainCo / Unitree hand-service 上游工程
- 私有账号密码、现场网络状态、机器人内部配置或厂商二进制资产

读者需要从公开上游或合法授权来源自己 clone / 获取依赖。常见公开 GitHub 命令如下：

```bash
mkdir -p ~/robotics
cd ~/robotics

git clone https://github.com/Nuncvita/g1-sonic-revo-teleop.git g1-sonic-revo-teleop
git clone https://github.com/NVlabs/GR00T-WholeBodyControl.git GR00T-WholeBodyControl
git clone https://github.com/unitreerobotics/brainco_hand_service.git brainco_hand_service
git clone https://github.com/unitreerobotics/unitree_sdk2.git unitree_sdk2
```

如果某个依赖来自厂商私有仓库、机器人系统镜像或内部授权安装，就让读者使用自己的合法来源，不要把那部分源码复制进本仓库。最终验证过的 URL、分支、tag 和 commit 写到 [upstream/versions.md](upstream/versions.md)。

## 2. 推荐仓库布局

大电脑上建议这样放：

```text
~/robotics/
├── g1-sonic-revo-teleop/
├── GR00T-WholeBodyControl/
└── brainco_hand_service/
```

G1 上建议这样放：

```text
/home/unitree/project/g1-sonic-revo-teleop/
/home/unitree/brainco_hand_service/
```

如果你的目录不同，后面通过 `configs/network.env` 改掉即可。

## 3. 最快开始

先 clone 本仓库：

```bash
git clone https://github.com/Nuncvita/g1-sonic-revo-teleop.git g1-sonic-revo-teleop
cd g1-sonic-revo-teleop
```

生成本机配置：

```bash
bash scripts/configure.sh
```

检查配置和基础环境：

```bash
bash scripts/doctor.sh
```

如果你准备走无线 / G1 onboard 手部桥接：

```bash
bash scripts/bootstrap_all_wireless.sh
bash scripts/print_wireless_startup.sh
```

如果你准备走有线 / PC-heavy 手部桥接：

```bash
bash scripts/bootstrap_all_wired.sh
bash scripts/print_wired_startup.sh
```

`print_*_startup.sh` 会打印每天真正启动时四个终端分别要跑的命令。

## 4. 两种部署模式

### 无线 / onboard-heavy

推荐给大多数能 SSH 到 G1 的用户。

核心思路：

```text
PICO 按键
  -> 大电脑 PICO manager
  -> WiFi / ZMQ 5560
  -> G1 pico_revos_mapper.py
  -> FIFO / stdin
  -> hand_bridge_stdin
  -> G1 本机 DDS
  -> brainco_hand_server
  -> Revo 手
```

这条路线只让按钮级消息跨 WiFi，手部 DDS 留在 G1 本机。

### 有线 / PC-heavy

适合已经有 PC 到机器人 DDS 网络路径的用户。

核心思路：

```text
PICO 按键
  -> 大电脑 PICO manager
  -> PC 侧 hand bridge
  -> PC_ROBOT_DDS_NIC
  -> 机器人手部服务路径
  -> Revo 手
```

这条路线对 PC 侧网卡和 DDS 可达性要求更高。

## 5. 统一按键表

两种部署方式共享同一套手部按键语义。

| 输入 | 动作 |
|---|---|
| `Left Grip + Right Grip` | 开关手部控制模式 |
| `Left Stick Click` | 切换目标手：`left -> right -> both` |
| `Right Stick Click` | 轮换展示动作 |
| `A` | `open_release`，张开 / 释放 |
| `B` | `power_wrap`，包覆抓握 |
| `X` | `precision_tip_pinch`，拇指 + 食指精细夹 |
| `Y` | `key_lateral_pinch`，侧捏 / 夹卡片 |
| `Left Trigger` | `tripod_pick`，三指捏取 |
| `Right Trigger` | `point_press`，指向 / 按按钮 |
| `Left Grip` | `hook_pull`，勾拉 |
| `Right Grip` | `thumbs_up`，竖大拇指 |

展示动作轮换：

```text
thumbs_up -> peace -> heart_single -> heart_pair -> middle_finger -> pinky_up
```

身体模式组合键优先于手部动作。也就是说，身体的 `A+B+X+Y`、`A+X` 等组合不应该被手部桥接抢走。

## 6. 推荐操作顺序

第一次联调时按这个顺序：

1. 确认 PICO manager 能启动
2. 确认 SONIC 身体链路能进入 planner / pose
3. 确认 G1 上 `brainco_hand_server` 能启动
4. 确认手部 bridge 能常驻
5. 先单独测试手部按钮流
6. 最后测试身体 + 手同时工作

PICO 上推荐进入顺序：

```text
1. 等 manager 打印 5556 和 5560 都已启动
2. 按 A+B+X+Y
3. 松开四个按键
4. 按 A+X
5. 松开 A+X
6. 按 Left Grip + Right Grip
7. 松开两个 grip
8. 开始用单键控制手势
```

中间的“松开”很重要，可以避免释放过程中被误采样成另一个组合键。

## 7. 关键配置文件

本仓库的本地配置入口是：

```text
configs/network.env
```

它由这个脚本生成：

```bash
bash scripts/configure.sh
```

常见变量：

| 变量 | 含义 |
|---|---|
| `G1_USER` | G1 SSH 用户名 |
| `PC_WIFI_IP` | 大电脑给 G1 连接的 IP |
| `G1_WIFI_IP` | G1 SSH / WiFi IP |
| `G1_DDS_NIC` | G1 上手部服务绑定的网卡 |
| `PC_ROBOT_DDS_NIC` | 有线模式下 PC 侧接机器人 DDS 的网卡 |
| `GR00T_ROOT` | 大电脑上的 SONIC / GR00T 上游目录 |
| `G1_PROJECT_DIR` | 本仓库同步到 G1 后的位置 |
| `G1_HAND_SERVICE_DIR` | G1 上 BrainCo / Unitree 手服务目录 |

`configs/network.env` 已经被 `.gitignore` 排除，不要把自己的真实环境配置提交到 GitHub。

## 8. 端口和协议

| 名称 | 含义 |
|---|---|
| `5556` | 身体遥操 ZMQ 通道 |
| `5557` | 反馈 ZMQ 通道 |
| `5560` | 手部按钮 ZMQ 通道 |
| DDS | Unitree 机器人侧实时消息总线 |
| `rt/brainco/left/cmd` | 左手命令 DDS topic |
| `rt/brainco/right/cmd` | 右手命令 DDS topic |
| USB / RS485 / Modbus RTU | Revo 手真实底层通信路径 |

一句话理解：

```text
ZMQ 负责跨机器的高层消息，DDS 负责机器人侧控制消息，串口总线最终控制真实手。
```

## 9. 常用脚本

| 脚本 | 用途 |
|---|---|
| `scripts/configure.sh` | 生成 `configs/network.env` |
| `scripts/doctor.sh` | 检查本机配置、路径、端口和网络 |
| `scripts/bootstrap_pc_ubuntu.sh` | 给全新 Ubuntu PC 安装基础依赖 |
| `scripts/bootstrap_all_wireless.sh` | 无线 / onboard-heavy 首次准备流程 |
| `scripts/bootstrap_all_wired.sh` | 有线 / PC-heavy 首次准备流程 |
| `scripts/sync_to_g1.sh` | 把本仓库同步到 G1 |
| `scripts/verify_pc_stack.sh` | 检查 PC 侧上游环境是否存在 |
| `scripts/verify_g1_hand_stack.sh` | 检查 G1 侧手部桥接和服务目录 |
| `scripts/print_wireless_startup.sh` | 打印无线模式四终端启动命令 |
| `scripts/print_wired_startup.sh` | 打印有线模式四终端启动命令 |

## 10. 先看哪些文档

如果你是第一次接触这套系统，建议顺序：

1. [docs/system_requirements.zh-CN.md](docs/system_requirements.zh-CN.md)
2. [docs/prerequisites.zh-CN.md](docs/prerequisites.zh-CN.md)
3. [docs/foundations.zh-CN.md](docs/foundations.zh-CN.md)
4. [docs/networking.zh-CN.md](docs/networking.zh-CN.md)
5. [docs/controls.zh-CN.md](docs/controls.zh-CN.md)
6. [docs/wireless_quickstart.zh-CN.md](docs/wireless_quickstart.zh-CN.md) 或 [docs/wired_quickstart.zh-CN.md](docs/wired_quickstart.zh-CN.md)

完整中文文档索引见：

- [docs/README.zh-CN.md](docs/README.zh-CN.md)

脚本和配置的中文说明见：

- [scripts/README.zh-CN.md](scripts/README.zh-CN.md)
- [configs/README.zh-CN.md](configs/README.zh-CN.md)

如果你只想知道本仓库相对上游到底做了什么，看：

- [docs/what_changed_vs_upstream.zh-CN.md](docs/what_changed_vs_upstream.zh-CN.md)
- [ATTRIBUTION.md](ATTRIBUTION.md)
- [NOTICE.md](NOTICE.md)

## 11. 当前边界

这个仓库尽量把能自动化的部署步骤都脚本化，但有三类东西仍然需要用户自己具备或合法获取：

- SONIC / GR00T 上游工程
- BrainCo / Unitree 手部服务
- 真实硬件和对应网络权限

这是为了保持许可和归属边界清楚，也避免把不确定能否再分发的第三方内容直接塞进仓库。
