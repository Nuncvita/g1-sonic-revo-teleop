# 按键和模式

有线和无线两种部署方式共享同一套按键语义。

## 1. 身体模式进入顺序

推荐顺序：

1. 启动所有进程
2. 等 PC manager 发布身体和手部按钮 ZMQ
3. 按 `A + B + X + Y` 进入 planner
4. 松开四个按键
5. 按 `A + X` 进入 pose
6. 松开两个按键
7. 按 `Left Grip + Right Grip` 开启手部模式
8. 松开两个 grip

“松开”这一步很重要。连续滑动组合键容易被系统采到中间态，导致误切模式。

## 2. 身体模式表

| 当前模式 | 输入 | 结果 | 用途 |
|---|---|---|---|
| `OFF` | `A + B + X + Y` | `OFF -> PLANNER` | 启动 planner / policy |
| `PLANNER` | `A + X` | `PLANNER -> POSE` | 进入姿态遥操 |
| `POSE` | `A + X` | `POSE -> PLANNER` | 回到 planner |
| `POSE` | 按住 `Left Menu` | `POSE -> POSE_PAUSE` | 暂停 POSE 输入 |
| `POSE_PAUSE` | 松开 `Left Menu` | `POSE_PAUSE -> POSE` | 继续 POSE 遥操 |

`POSE_PAUSE` 用于真人操作者需要重新站位，但不想马上发送新的 pose 帧。

## 3. 手部模式

| 输入 | 动作 | 说明 |
|---|---|---|
| `Left Grip + Right Grip` | 开关手部控制模式 | 进入后先松开两个 grip |
| `Left Stick Click` | 切目标手 | `left -> right -> both -> left` |
| `Right Stick Click` | 轮换展示动作 | 不用于 continuous mode |

## 4. 实用手势

| 输入 | 手势 | 目的 |
|---|---|---|
| `A` | `open_release` | 张开 / 释放 |
| `B` | `power_wrap` | 包覆抓握 |
| `X` | `precision_tip_pinch` | 拇指 + 食指精细夹 |
| `Y` | `key_lateral_pinch` | 侧捏，适合卡片 / 钥匙 |
| `Left Trigger` | `tripod_pick` | 拇指 + 食指 + 中指三指捏 |
| `Right Trigger` | `point_press` | 指向 / 按按钮 |
| `Left Grip` | `hook_pull` | 勾拉 |
| `Right Grip` | `thumbs_up` | 竖大拇指 |

## 5. 展示动作轮换

顺序：

1. `thumbs_up`
2. `peace`
3. `heart_single`
4. `heart_pair`
5. `middle_finger`
6. `pinky_up`

## 6. 身体优先

身体模式组合键永远优先于手势。

也就是说，planner / pose 切换等身体组合键不能被手部路径抢走。

## 7. 冲突规则

- 手部模式不覆盖身体急停或身体模式切换组合键
- 如果运行时标记当前帧是身体组合键，手部路径应该忽略这一帧
- 进入手部模式后先松开 grip，避免立即触发 grip 手势
- 单键是手势入口，面键组合属于身体逻辑

## 8. 使用建议

- `A` 用于释放和回到准备态
- `B` 用于杯子、瓶子、把手等大物体
- `X` 用于小物件和精细夹取
- `Y` 用于卡片、钥匙、薄片
- `Left Trigger` 用于比两指夹更稳定的小物体抓取
- `Right Trigger` 用于指向和按按钮

设计目标是身体优先、实用动作优先，展示动作放到单独轮换入口。
