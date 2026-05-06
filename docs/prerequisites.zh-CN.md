# 前置准备

这份文档假设读者可能只有一台新的 Linux 机器、一台已经装好的 G1，以及不太确定软件应该放在哪里。

目标是让你在进入有线或无线 quickstart 前，先把系统要求、目录、上游依赖和本地配置弄清楚。

## 1. 推荐系统

真实机器人部署推荐：

- 大电脑：Ubuntu Linux，apt 包管理
- G1 onboard：厂商支持的 Linux / JetPack 镜像
- shell：`bash`
- 常用工具：`ssh`、`rsync`、`ip`、`cmake`、`python3`

当前不承诺支持：

- Windows 原生端到端部署
- WSL2 实机遥操部署
- Windows 下 PICO、GPU、机器人网络完全等价
- Windows 下 USB、DDS、ZMQ 机器人部署完全等价

现实建议：

- Windows 可以用来看文档、编辑文件、剪视频
- 真正部署时准备一台原生 Ubuntu
- 不要默认 WSL2 和原生 Linux 等价，除非你已经自己验证网络、USB、DDS、GPU 和厂商 SDK

## 2. 需要哪些硬件

完整流程至少需要：

- Unitree G1
- PICO 头显和手柄
- BrainCo Revo 灵巧手
- 一台 Linux 工作站
- 大电脑和 G1 之间网络可达

无线 / onboard-heavy 手部模式还需要：

- 能 SSH 到 G1 onboard 机器

有线 / PC-heavy 手部模式还需要：

- PC 到机器人 DDS 路径可用
- PC 上有一块真正能到机器人控制网的网卡

## 3. 本仓库包含什么

本仓库是一个薄仓库，应该包含：

- 集成文档
- 可再分发的桥接代码
- 部署脚本和 patch 说明
- 可复现的启动流程

本仓库不应该假装包含：

- 完整 SONIC / GR00T 上游工程
- 完整厂商手部服务源码
- 所有二进制依赖
- 维护者本机的私有环境状态

## 4. 需要单独获取的上游软件

你需要自己合法获取或已经拥有：

- SONIC / GR00T whole-body control 工作区
- BrainCo / Unitree hand-service 工作区或安装包
- Unitree SDK 相关依赖
- PICO 侧软件和 PC 侧 XR / teleop 服务

本仓库默认不镜像第三方完整工程。公开依赖应该让读者从上游仓库自己 clone；厂商或私有依赖应该让读者从自己有授权的来源获取。不要因为你本机有某个依赖目录，就把它直接复制进这个公开仓库。

已知公开上游命令：

```bash
git clone https://github.com/NVlabs/GR00T-WholeBodyControl.git GR00T-WholeBodyControl
git clone https://github.com/unitreerobotics/brainco_hand_service.git brainco_hand_service
git clone https://github.com/unitreerobotics/unitree_sdk2.git unitree_sdk2
```

更多信息见 [../upstream/clone_instructions.md](../upstream/clone_instructions.md)。

## 5. 推荐目录布局

大电脑推荐：

```text
~/robotics/
├── g1-sonic-revo-teleop/
├── GR00T-WholeBodyControl/
└── brainco_hand_service/
```

G1 推荐：

```text
/home/unitree/project/g1-sonic-revo-teleop/
/home/unitree/brainco_hand_service/
```

目录名不是必须完全一样。关键是你要知道：

- 哪个目录是这个 overlay 仓库
- 哪个目录是上游身体控制栈
- 哪个目录是手部服务

## 6. 新 Ubuntu 先装的基础包

在大电脑上：

```bash
sudo apt update
sudo apt install -y \
  git \
  rsync \
  python3 \
  python3-venv \
  python3-pip \
  build-essential \
  cmake \
  python3-zmq \
  python3-msgpack
```

注意：

- SONIC / GR00T 可能还需要 CUDA、TensorRT、厂商 SDK 等额外环境
- G1 onboard 可能已经带了一部分依赖
- `python3-zmq` 和 `python3-msgpack` 对手部按钮桥接很关键

## 7. 下载顺序

建议顺序：

1. clone 本 overlay 仓库
2. 获取 SONIC / GR00T 上游工作区
3. 获取 BrainCo / Unitree hand-service
4. 按上游文档先验证身体链路
5. 再接入本仓库的手部 overlay

示例：

```bash
mkdir -p ~/robotics
cd ~/robotics

git clone https://github.com/Nuncvita/g1-sonic-revo-teleop.git g1-sonic-revo-teleop
git clone https://github.com/NVlabs/GR00T-WholeBodyControl.git GR00T-WholeBodyControl
git clone https://github.com/unitreerobotics/brainco_hand_service.git brainco_hand_service
git clone https://github.com/unitreerobotics/unitree_sdk2.git unitree_sdk2
```

手部服务请使用你能合法获取的厂商来源，不要随便使用不明来源镜像。

## 8. 生成本地配置

clone 后执行：

```bash
cd g1-sonic-revo-teleop
bash scripts/configure.sh
```

它会生成：

```text
configs/network.env
```

真机运行前重点检查：

- `GR00T_ROOT`
- `G1_USER`
- `PC_WIFI_IP`
- `G1_WIFI_IP`
- `G1_DDS_NIC`
- `PC_ROBOT_DDS_NIC`

所有 helper 脚本都会读取这个文件。

## 9. 网络检查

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

不要在确认 IP 和网卡前直接复制别人的命令。

## 10. 先决定模式

选择无线 / onboard-heavy，如果：

- 你只想让按钮级手部数据走 WiFi
- 你希望手部 DDS 留在 G1 本机
- 你不想依赖 PC 到机器人 DDS 的路径

选择有线 / PC-heavy，如果：

- PC 已经能到机器人 DDS 路径
- 你想让更多手部桥接逻辑留在 PC
- 你理解这个路径更依赖现场网络

下一步读：

1. [foundations.zh-CN.md](foundations.zh-CN.md)
2. [networking.zh-CN.md](networking.zh-CN.md)
3. [controls.zh-CN.md](controls.zh-CN.md)
4. 选择 [wireless_quickstart.zh-CN.md](wireless_quickstart.zh-CN.md) 或 [wired_quickstart.zh-CN.md](wired_quickstart.zh-CN.md)
