# Wired Quickstart

## Goal

Provide a PC-heavy deployment path for users who want to keep more hand-bridge logic on the workstation.

The control semantics should match the wireless mode.

## 1. When To Choose This Mode

Choose this mode if:

- your PC already has a usable robot-facing DDS route,
- you prefer to keep the hand bridge on the PC,
- you understand that this layout is more network-specific than the onboard-heavy mode.

If your PC does **not** have a clean robot-facing DDS path, use the wireless/onboard-heavy hand mode instead.

## 2. The Most Important Network Fact

The crucial interface on the PC is not just "some wired NIC".

It is the NIC that actually reaches the robot-facing DDS path.

That is why these are not automatically the same:

- `PC_WIRED_NIC`
- `PC_ROBOT_DDS_NIC`

Example roles from one validated environment:

- `PC_WIFI_NIC=wlp6s0`
- `PC_WIRED_NIC=eno1`
- `PC_ROBOT_DDS_NIC=enxc8a362b326c9`
- `G1_DDS_NIC=enP8p1s0`

## 3. Discover Your Actual Values

On the PC:

```bash
ip -br -4 addr
ip route
nmcli device status
```

On G1:

```bash
ip -br -4 addr
ip route
```

If you are unsure which PC NIC is the robot-facing DDS path, do not guess.
Work it out before trying the bridge.

## 4. Process Placement In This Mode

| Machine | Typical process |
|---|---|
| G1 | `brainco_hand_server` |
| PC | `pico_manager_thread_server.py --manager` |
| PC | PC-side hand bridge script |
| PC | SONIC deploy / policy |

## 5. One-Time Preparation

Read first:

- [prerequisites.md](prerequisites.md)
- [networking.md](networking.md)

Then do the fast-path setup:

```bash
bash scripts/configure.sh
bash scripts/doctor.sh
bash scripts/bootstrap_all_wired.sh
```

Make sure you have:

- the upstream SONIC / GR00T workspace on the PC,
- the hand-service workspace or installation on G1,
- a built copy of this overlay repo on the PC.

## 6. Build The Bridge On The PC

On the PC:

```bash
cd ~/robotics/g1-sonic-revo-teleop
rm -rf build
bash scripts/build.sh
```

If you copied the workspace from another machine and hit a stale CMake cache error, deleting `build/` first is the correct fix.

## 7. Daily Startup Order

### Terminal 1 on G1: hand service

```bash
ssh <G1_USER>@<G1_WIFI_IP>
cd <G1_PROJECT_DIR>
bash scripts/start_g1_hand_service.sh
```

### Terminal 2 on the PC: PICO manager

```bash
cd <YOUR_CLONED_REPO_DIR>
bash scripts/start_pc_manager.sh
```

Expected lines include:

- `ZMQ socket bound to port 5556`
- `ZMQ publisher started on port 5560`

### Terminal 3 on the PC: PC-side hand bridge

```bash
cd <YOUR_CLONED_REPO_DIR>
bash scripts/start_pc_hand_bridge.sh
```

This is the key wired-mode step.
The bridge is told which PC NIC should be used for the robot-facing DDS path.

### Terminal 4 on the PC: SONIC deploy / policy

```bash
cd <YOUR_CLONED_REPO_DIR>
bash scripts/start_pc_deploy.sh
```

Keep the upstream body command that already works in your environment if it must differ, but use this wrapper as the main entry point whenever possible.

## 8. Verification Order

Check in this order:

1. `brainco_hand_server` on G1 stays alive
2. PC manager publishes `5556` and `5560`
3. PC-side hand bridge stays alive
4. body path enters planner and pose normally
5. hand mode can be toggled and gestures reach the hands

## 9. Honest Warning About This Mode

The wired hand path is valid, but it is not the best default for every reader.

Why:

- interface names differ widely,
- DDS reachability from the PC is environment-specific,
- the wireless/onboard-heavy hand mode often has cleaner ownership boundaries.

That is why this repo keeps both modes but usually treats the wireless hand path as the more generally reproducible story.

If something feels unclear, print the exact terminal flow with:

```bash
bash scripts/print_wired_startup.sh
```
