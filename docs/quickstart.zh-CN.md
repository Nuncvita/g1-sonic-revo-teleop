# 快速开始

这份文档给最短的部署阅读顺序。

真实部署默认使用原生 Ubuntu Linux。Windows 和 WSL2 当前不作为已验证部署目标。

本仓库支持：

- 同一套手部控制按键
- 两种部署布局
- 上游身体控制和本仓库手部 overlay 的清晰边界

## 1. 最快路径

```bash
git clone https://github.com/Nuncvita/g1-sonic-revo-teleop.git g1-sonic-revo-teleop
cd g1-sonic-revo-teleop
bash scripts/configure.sh
bash scripts/doctor.sh
```

然后：

1. 检查 `configs/network.env`
2. 选择一种模式
3. 执行下面之一：

```bash
bash scripts/bootstrap_all_wireless.sh
```

或：

```bash
bash scripts/bootstrap_all_wired.sh
```

打印每日四终端启动命令：

```bash
bash scripts/print_wireless_startup.sh
```

或：

```bash
bash scripts/print_wired_startup.sh
```

## 2. 先理解再部署

如果你是第一次接触这套系统，推荐顺序：

1. [full_deployment.zh-CN.md](full_deployment.zh-CN.md)
2. [system_requirements.zh-CN.md](system_requirements.zh-CN.md)
3. [prerequisites.zh-CN.md](prerequisites.zh-CN.md)
4. [foundations.zh-CN.md](foundations.zh-CN.md)
5. [networking.zh-CN.md](networking.zh-CN.md)
6. [mode_comparison.zh-CN.md](mode_comparison.zh-CN.md)
7. [controls.zh-CN.md](controls.zh-CN.md)
8. [wireless_quickstart.zh-CN.md](wireless_quickstart.zh-CN.md) 或 [wired_quickstart.zh-CN.md](wired_quickstart.zh-CN.md)

## 3. 两种模式变的是什么

会变化：

- 进程跑在哪台机器
- 哪块网卡重要
- 手部桥接在 PC 还是 G1
- 哪些消息跨 WiFi

不应该变化：

- 按键含义
- 手势含义
- 如何进入手部模式
- 身体组合键优先这条规则

## 4. 第一次验证顺序

不要一上来调整套系统。建议按顺序验证：

1. 只验证身体链路
2. 验证手部服务
3. 验证手部按钮消息
4. 验证 bridge 到 Revo 手
5. 最后验证身体 + 手同时工作

## 5. 选择模式

选择无线 / onboard-heavy，如果：

- 你能 SSH 到 G1
- 你想让手部 DDS 留在 G1
- 你希望 WiFi 只传按钮级手部消息

选择有线 / PC-heavy，如果：

- PC 已经有可用的机器人 DDS 路径
- 你想让手部桥接留在 PC
- 你接受这条路线更依赖现场网络

## 6. 真实边界

本仓库是 overlay，不是完整替代上游。

这意味着：

- 你仍然需要上游 SONIC / GR00T
- 你仍然需要厂商手部服务
- quickstart 假设你是在这些上游基础上集成

更多见 [what_changed_vs_upstream.md](what_changed_vs_upstream.md)。
