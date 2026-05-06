# 故障排查

## 1. `5556` 或 `5560` 报 `Address already in use`

含义：

- 旧的 manager 还占着端口
- 或者你启动了两个 publisher

检查：

- 关闭旧 manager
- 确认只有一个进程占用 `5556`
- 确认只有一个进程占用 `5560`

典型日志：

```text
zmq.error.ZMQError: Address already in use
```

## 2. 无线 bridge 启动后立刻退出

含义：

- onboard 脚本启动了
- 但 `hand_bridge_stdin` 或 mapper 其中一个退出了
- cleanup 被触发，所以脚本自己关掉

检查：

- G1 上有没有 `python3-zmq`
- G1 上有没有 `python3-msgpack`
- G1 上有没有 `build/hand_bridge_stdin`
- `hand_bridge_stdin` 日志里第一条 error 是什么
- `--host` 是否指向真正的大电脑发布端

## 3. `ModuleNotFoundError: No module named 'zmq'`

含义：

- 当前机器缺 Python ZMQ 依赖

Ubuntu 修复：

```bash
sudo apt update
sudo apt install -y python3-zmq python3-msgpack
```

## 4. CMake cache 提到错误源码目录

含义：

- 你从另一台机器或另一个路径复制了 `build/`
- CMake 缓存路径不匹配

修复：

```bash
rm -rf build
bash scripts/build.sh
```

## 5. 身体模式误切

含义：

- 组合键释放时被采到中间态
- 或者你从一个组合键太快滑到另一个组合键

处理：

- `A + B + X + Y` 后完全松开
- 再按 `A + X`
- `A + X` 后完全松开
- 再开启手部模式

## 6. 身体能动，手不能动

检查：

- 是否真的开启手部模式
- 是否混淆了 `5556` 和 `5560`
- 选择的 hand bridge 模式是否在运行
- `brainco_hand_server` 是否活着
- 目标手是不是你以为的那只

## 7. 手能动，身体模式不对

检查：

- 身体组合键是否仍然优先
- 运行时是否把 body-combo 帧过滤给手部路径
- 文档按键表是否和实际代码一致

## 8. 无线模式失败

检查：

- PC 是否能路由到 `<G1_WIFI_IP>`
- G1 是否能 ping `<PC_WIFI_IP>`
- onboard bridge 是否真的跑在 G1
- PC publisher 是否绑定了 `5560`

## 9. 有线模式失败

检查：

- `PC_ROBOT_DDS_NIC` 是否正确
- PC 是否真的能到机器人 DDS 路径
- 是否误用了普通有线网卡

如果 PC 侧 DDS 路径一直不清楚，优先使用无线 / onboard-heavy。

## 10. `DISPLAY` 或 GUI 警告

含义：

- 你在无显示器 shell 或 SSH 环境里
- 可视化窗口可能打不开

关键问题是：

- manager 是否还在发布
- deploy 是否还在运行
- 手部服务是否还在收命令

## 11. Windows 或 WSL2

如果你不是原生 Linux，且行为和文档不同，先把系统差异当成主要变量。

本仓库真实部署是 Linux-first。

## 12. 文档不匹配

如果多个用户反复问同一个问题，说明文档还不够清楚。

先修文档，再加功能。
