# 系统要求

这套项目是 Linux-first。

## 推荐部署环境

| 组件 | 推荐环境 |
|---|---|
| 大电脑 / 工作站 | Ubuntu Linux，apt 包管理 |
| G1 onboard 机器 | 厂商支持的 Linux / JetPack 环境 |
| shell | `bash` |
| 包管理器 | `apt` |
| 常用工具 | `git`、`ssh`、`rsync`、`ip`、`cmake`、`python3` |

## Windows 状态

当前不把 Windows 作为已验证的真实机器人部署目标。

本仓库不承诺支持：

- Windows 原生 PICO + SONIC + Revo 实机部署
- WSL2 实机部署
- Windows 下 DDS 等价支持
- Windows 下机器人侧 USB / 串口路径等价支持
- Windows 下完整厂商 SDK、GPU、TensorRT 栈等价支持

Windows 可以用于：

- 看文档
- 编辑 markdown
- 整理 demo 视频素材
- 浏览源码

真正部署机器人时，建议使用原生 Ubuntu。除非你已经自己完整验证了 Windows 方案，否则不要把 Windows 或 WSL2 当成和原生 Linux 等价。

## 为什么要这么要求

这套系统同时碰到：

- ZMQ 网络
- Unitree DDS
- 机器人侧网卡
- USB / 串口设备
- 厂商 SDK
- GPU / TensorRT / JetPack 相关环境

这些层在 Linux 上更接近上游工具和机器人侧工作流，也更容易复现。
