# 脚本说明

这个目录放部署和启动相关脚本。

建议先从这几个脚本开始：

| 脚本 | 用途 |
|---|---|
| `configure.sh` | 交互式生成 `configs/network.env` |
| `doctor.sh` | 检查本机配置、路径、网络和端口 |
| `bootstrap_pc_ubuntu.sh` | 给全新 Ubuntu PC 安装基础依赖 |
| `bootstrap_g1_ubuntu.sh` | 给 G1 安装基础依赖，并可选构建 |
| `bootstrap_all_wireless.sh` | 无线 / onboard-heavy 首次准备流程 |
| `bootstrap_all_wired.sh` | 有线 / PC-heavy 首次准备流程 |
| `sync_to_g1.sh` | 把本仓库同步到 G1 |
| `verify_pc_stack.sh` | 检查 PC 侧上游环境是否存在 |
| `verify_g1_hand_stack.sh` | 检查 G1 侧手部 bridge 和服务目录 |
| `build.sh` | 构建 hand bridge 二进制 |
| `print_wireless_startup.sh` | 打印无线模式四终端启动命令 |
| `print_wired_startup.sh` | 打印有线模式四终端启动命令 |

## 推荐首次流程

无线 / onboard-heavy：

```bash
bash scripts/configure.sh
bash scripts/doctor.sh
bash scripts/bootstrap_all_wireless.sh
bash scripts/print_wireless_startup.sh
```

有线 / PC-heavy：

```bash
bash scripts/configure.sh
bash scripts/doctor.sh
bash scripts/bootstrap_all_wired.sh
bash scripts/print_wired_startup.sh
```

## 每日启动脚本

这些脚本由 `print_*_startup.sh` 打印给你：

| 脚本 | 位置 | 用途 |
|---|---|---|
| `start_g1_hand_service.sh` | G1 | 启动 `brainco_hand_server` |
| `start_g1_hand_bridge.sh` | G1 | 启动 onboard 手部 bridge |
| `start_pc_manager.sh` | PC | 启动 PICO manager |
| `start_pc_deploy.sh` | PC | 启动 SONIC deploy / policy |
| `start_pc_hand_bridge.sh` | PC | 启动有线 PC 侧手部 bridge |

## 配置来源

所有脚本默认读取：

```text
configs/network.env
```

这个文件由 `scripts/configure.sh` 生成。

不要把自己的 `configs/network.env` 提交到 GitHub。
