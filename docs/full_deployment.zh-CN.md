# 全流程部署教程：Unitree G1 + PICO + SONIC / GR00T + Revo

这份教程按“第一次接手这个仓库的人”来写。目标不是解释所有原理，而是让你知道每一步在哪台机器上做、要输入什么命令、成功后应该看到什么、失败后先查哪里。

## 0. 先确认你要部署哪条路线

推荐优先选择无线 / onboard-heavy：

- 大电脑运行 PICO manager 和 SONIC body deploy
- G1 onboard 运行 hand service 和 hand bridge
- WiFi 只传按钮级 ZMQ 消息
- 手部 DDS 留在 G1 本机

如果你已经确认 PC 到机器人 DDS 路径稳定，可以选择有线 / PC-heavy。

更详细的差异见 [mode_comparison.zh-CN.md](mode_comparison.zh-CN.md)。

## 1. 你需要准备什么

硬件：

- Unitree G1
- PICO 头显和手柄
- BrainCo Revo 灵巧手
- Ubuntu Linux 大电脑
- 能 SSH 到 G1 onboard

软件：

- 本仓库：`g1-sonic-revo-teleop`
- SONIC / GR00T whole-body control 上游仓库
- BrainCo / Unitree hand-service
- Unitree SDK 依赖

Windows 可以用来读文档、改文件、剪视频；真实部署建议用原生 Ubuntu。

## 2. 推荐目录结构

在大电脑上：

```bash
mkdir -p ~/robotics
cd ~/robotics
```

推荐最终长这样：

```text
~/robotics/
├── g1-sonic-revo-teleop/
├── GR00T-WholeBodyControl/
├── brainco_hand_service/
└── unitree_sdk2/
```

G1 上常见结构：

```text
/home/unitree/project/g1-sonic-revo-teleop/
/home/unitree/brainco_hand_service/
```

目录不一定必须完全一样，但你需要知道哪个目录是 overlay，哪个目录是上游身体控制栈，哪个目录是手部服务。

## 3. Clone 本仓库和上游依赖

不要把下面几个仓库理解成“clone 完就自动能跑”。它们各自都有官方安装和验证流程。推荐原则是：**先把上游官方流程跑通，再接入本仓库 overlay**。

### 3.1 官方入口和应该先读什么

| 组件 | 官方入口 | 先读 / 先做什么 | 你需要确认什么 |
|---|---|---|---|
| SONIC / GR00T whole-body control | https://github.com/NVlabs/GR00T-WholeBodyControl | 先看官方 docs 的 Installation (Deployment)、Downloading Model Checkpoints、Quick Start、VR Teleop Setup (PICO)、PICO VR Whole-body Teleop | 上游身体链路能在你的 PC / G1 环境中按官方流程启动 |
| BrainCo Revo2 手 | https://www.brainco-hz.com/docs/revolimb-hand-dev/en/revo2/parameters.html | 先看 Revo2 硬件参数、通信接口、SDK / protocol 说明 | 手的供电、串口 / 485 / CAN FD / EtherCAT 版本和设备 ID 是清楚的 |
| Unitree BrainCo hand service | https://github.com/unitreerobotics/brainco_hand_service | 先按 README 编译并运行 `brainco_hand_server`，再跑 `test_brainco_hand_server` | G1 onboard 能看到 Revo 手并能单独执行开合测试 |
| Unitree SDK2 | https://github.com/unitreerobotics/unitree_sdk2 | 先按 README 安装依赖、编译、必要时 `sudo make install` | `brainco_hand_service` 编译时能找到 Unitree SDK2 头文件和库 |
| 本仓库 overlay | https://github.com/Nuncvita/g1-sonic-revo-teleop | 等上面基础链路至少单独验证过，再运行本仓库的 `configure.sh`、`doctor.sh`、`print_*_startup.sh` | 身体链路和手部链路可以按同一套按键语义组合起来 |

### 3.2 推荐先后顺序

建议按这个顺序，不要跳着做：

1. 按 NVIDIA 官方 GR00T / SONIC deployment 文档准备 Ubuntu、CUDA、TensorRT、Git LFS、模型 checkpoint 和 PICO teleop 环境。
2. 在 GR00T / SONIC 上游仓库里，先按官方 Quick Start / PICO VR teleop / real robot 文档确认身体遥操链路能单独工作。
3. 按 Unitree SDK2 README 编译并安装 SDK2。
4. 按 `brainco_hand_service` README 在 G1 onboard 上编译 `brainco_hand_server`，并用它自己的测试程序确认 Revo 手能单独开合。
5. 再回到本仓库，生成 `configs/network.env`，检查网络、ZMQ、DDS 和四终端启动顺序。
6. 最后选择无线 / onboard-heavy 或有线 / PC-heavy，把身体链路和手部链路接起来。

### 3.3 常见 clone 命令

在 Ubuntu 大电脑上：

```bash
cd ~/robotics

git clone https://github.com/Nuncvita/g1-sonic-revo-teleop.git g1-sonic-revo-teleop
git clone https://github.com/NVlabs/GR00T-WholeBodyControl.git GR00T-WholeBodyControl
git clone https://github.com/unitreerobotics/brainco_hand_service.git brainco_hand_service
git clone https://github.com/unitreerobotics/unitree_sdk2.git unitree_sdk2
```

如果 BrainCo / Unitree hand service 来自厂商私有来源，请用你自己的合法来源，不要用不明镜像，也不要把私有源码复制进这个公开仓库。

上游依赖边界和更详细的官方入口见 [../upstream/clone_instructions.md](../upstream/clone_instructions.md)。

### 3.4 系统框图在哪里

当前仓库有两层表示：

- 可在 GitHub 直接看的文字 / Mermaid 框图：[architecture.zh-CN.md](architecture.zh-CN.md)
- 以后用于 README 首屏展示的图片预留位置：`../media/architecture.png`

目前 `../media/architecture.png` 还是待补素材。你可以先用 [architecture.zh-CN.md](architecture.zh-CN.md) 里的 Mermaid 图作为系统框图来源，后续再导出成 PNG 放到 `media/architecture.png`。

## 4. 安装基础包

在 Ubuntu 大电脑上：

```bash
sudo apt update
sudo apt install -y \
  git \
  git-lfs \
  rsync \
  python3 \
  python3-venv \
  python3-pip \
  build-essential \
  cmake \
  python3-zmq \
  python3-msgpack
git lfs install
```

进入 GR00T / SONIC 上游目录后，根据上游 README 拉取 LFS 和模型文件：

```bash
cd ~/robotics/GR00T-WholeBodyControl
git lfs pull
```

SONIC / GR00T 可能还需要 CUDA、TensorRT、厂商 SDK、模型 checkpoint 或额外 Python 环境。以它自己的上游文档为准。

## 5. 生成本仓库配置

```bash
cd ~/robotics/g1-sonic-revo-teleop
bash scripts/configure.sh
```

它会生成：

```text
configs/network.env
```

真机运行前重点检查这些值：

- `GR00T_ROOT`
- `G1_USER`
- `PC_WIFI_IP`
- `G1_WIFI_IP`
- `G1_DDS_NIC`
- `PC_ROBOT_DDS_NIC`

所有 helper 脚本都会读取这个配置文件。

## 6. 先查网络，不要直接复制 IP

大电脑：

```bash
ip -br -4 addr
ip route
```

G1：

```bash
ssh <G1_USER>@<G1_WIFI_IP>
ip -br -4 addr
ip route
```

把你真实的 IP 和网卡写回 `configs/network.env`。网络细节见 [networking.zh-CN.md](networking.zh-CN.md)。

## 7. 环境自检

```bash
cd ~/robotics/g1-sonic-revo-teleop
bash scripts/doctor.sh
```

如果失败，先看输出里第一条 `[error]`，再去 [troubleshooting.zh-CN.md](troubleshooting.zh-CN.md) 查。

## 8. 无线 / onboard-heavy 部署

第一次准备：

```bash
cd ~/robotics/g1-sonic-revo-teleop
bash scripts/bootstrap_all_wireless.sh
```

打印每天启动时要开的终端：

```bash
bash scripts/print_wireless_startup.sh
```

按脚本打印顺序打开多个终端。一般顺序是：

1. G1 hand service
2. G1 hand bridge
3. PC SONIC deploy / body path
4. PC PICO manager / button publisher

无线模式详细说明见 [wireless_quickstart.zh-CN.md](wireless_quickstart.zh-CN.md)。

## 9. 有线 / PC-heavy 部署

如果你明确要走有线：

```bash
cd ~/robotics/g1-sonic-revo-teleop
bash scripts/bootstrap_all_wired.sh
bash scripts/print_wired_startup.sh
```

确认 PC 侧 DDS 网卡真的能到机器人控制网，否则优先改用无线 / onboard-heavy。

有线模式详细说明见 [wired_quickstart.zh-CN.md](wired_quickstart.zh-CN.md)。

## 10. 第一次联调顺序

1. 确认 PICO manager 能启动。
2. 确认 SONIC 身体链路能进入 planner / pose。
3. 确认 G1 上 `brainco_hand_server` 能启动。
4. 确认 hand bridge 能常驻。
5. 先单独测手部按钮。
6. 最后测试身体 + 手同时工作。

## 11. PICO 按键进入顺序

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

中间的“松开”很重要，可以避免释放过程被误采样成另一个组合键。

完整按键表见 [controls.zh-CN.md](controls.zh-CN.md)。

## 12. 成功标准

你至少应该看到：

- 身体链路能进入目标模式
- 手部服务不退出
- hand bridge 收到按钮事件
- Revo 手能执行 open / grasp / pinch 等动作
- 身体和手同时工作时，身体组合键不会被手部抢走

## 13. 失败时先看哪里

- 网络不通：看 [networking.zh-CN.md](networking.zh-CN.md)
- 模式不知道选哪个：看 [mode_comparison.zh-CN.md](mode_comparison.zh-CN.md)
- 手势不对：看 [controls.zh-CN.md](controls.zh-CN.md)
- 脚本报错：看 [troubleshooting.zh-CN.md](troubleshooting.zh-CN.md)
- 上游依赖没准备好：看 [../upstream/clone_instructions.md](../upstream/clone_instructions.md)

## 14. 公开发布前版本记录

真正公开 demo 前，建议把你验证过的上游版本填到：

```text
upstream/versions.md
```

至少记录：

- 本仓库 commit
- GR00T / SONIC commit
- BrainCo / Unitree hand service commit
- Unitree SDK commit
- demo 用的是 wired 还是 wireless 模式
