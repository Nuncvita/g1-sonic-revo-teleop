# Wireless Quickstart

## Goal

This mode keeps the hand DDS path local to G1 while letting WiFi carry button-level hand messages only.

The operator-facing controls stay the same as the wired mode.

## 1. When To Choose This Mode

Choose this mode if:

- you can SSH into the G1 onboard machine,
- you want the hand bridge to run on G1,
- you do not want to send hand DDS across WiFi,
- you want the cleaner long-term deployment split.

## 2. Machine Roles

| Machine | What it runs in this mode |
|---|---|
| PC | PICO manager, body-side SONIC deploy / policy |
| G1 | `brainco_hand_server`, `pico_revos_mapper.py`, `hand_bridge_stdin` |

This is why the mode is called onboard-heavy for the hand path, not because every body process must move to G1.

## 3. One-Time Preparation

Read first:

- [prerequisites.md](prerequisites.md)
- [networking.md](networking.md)

Then do the fast-path setup:

```bash
bash scripts/configure.sh
bash scripts/doctor.sh
bash scripts/bootstrap_all_wireless.sh
```

That flow installs baseline packages, verifies the PC stack, syncs the repo to G1, builds the bridge on G1, and runs the G1-side verification script.

Suggested directory layout:

```text
PC:
  ~/robotics/GR00T-WholeBodyControl
  ~/robotics/g1-sonic-revo-teleop
  ~/robotics/brainco_hand_service

G1:
  ~/project/g1-sonic-revo-teleop
  ~/brainco_hand_service
```

If your layout differs, adjust the commands accordingly.

## 4. Discover Your Actual Network Values

On the PC:

```bash
ip -br -4 addr
ip route
nmcli device status
ip route get <G1_WIFI_IP>
```

On G1:

```bash
ip -br -4 addr
ip route
ping -c 3 <PC_WIFI_IP>
```

Validated example values from one setup:

- `PC_WIFI_NIC=wlp6s0`
- `PC_WIFI_IP=192.168.2.6`
- `G1_WIFI_IP=192.168.2.47`
- `G1_DDS_NIC=enP8p1s0`

Treat these as examples, not universal truth.

## 5. Sync And Build The Hand Overlay On G1

If you want to run the steps manually instead of using `bootstrap_all_wireless.sh`:

From the PC:

```bash
bash scripts/sync_to_g1.sh
```

Then:

```bash
bash scripts/bootstrap_g1_ubuntu.sh --build
bash scripts/verify_g1_hand_stack.sh
```

You want the build to produce:

- `build/hand_bridge_state_probe`
- `build/hand_bridge_stdin`

If you synced an old build cache from another machine, deleting `build/` first is the correct fix.

## 6. Prepare The Robot-Side Hand Service

On G1:

```bash
cd ~/brainco_hand_service/bin
./brainco_hand_server --network <G1_DDS_NIC>
```

Expected result:

- left and right hands bind successfully,
- the service stays alive,
- serial devices for the hands are visible to the service.

## 7. Daily Startup Order

### Terminal 1 on G1: hand service

```bash
ssh <G1_USER>@<G1_WIFI_IP>
cd <G1_PROJECT_DIR>
bash scripts/start_g1_hand_service.sh
```

### Terminal 2 on G1: onboard hand bridge

```bash
ssh <G1_USER>@<G1_WIFI_IP>
cd <G1_PROJECT_DIR>
bash scripts/start_g1_hand_bridge.sh
```

You should see the mapper connect to:

```text
tcp://<PC_WIFI_IP>:5560
```

### Terminal 3 on the PC: PICO manager

```bash
cd <YOUR_CLONED_REPO_DIR>
bash scripts/start_pc_manager.sh
```

Expected lines include:

- `ZMQ socket bound to port 5556`
- `ZMQ publisher started on port 5560`

### Terminal 4 on the PC: SONIC deploy / policy

```bash
cd <YOUR_CLONED_REPO_DIR>
bash scripts/start_pc_deploy.sh
```

If your upstream deploy command must differ in your environment, use this wrapper as the default template and adjust it in one place.

## 8. First Verification Order

Check in this order:

1. `brainco_hand_server` stays alive
2. `run_pico_revos_onboard.sh` stays alive
3. PC manager publishes `5556` and `5560`
4. body path can enter planner and pose
5. hand mode can be toggled without stealing body combos

## 9. First Combined Operator Sequence

Recommended sequence:

1. wait until body and hand-button publishers are live
2. press `A + B + X + Y`
3. release all four buttons
4. press `A + X`
5. release both buttons
6. press `Left Grip + Right Grip`
7. release both grips
8. use the single-button hand gestures

See [controls.md](controls.md).

## 10. What Wireless Means Here

Wireless in this repo does **not** mean every message crosses WiFi.

It means:

- the PC and G1 talk over WiFi for high-level ZMQ,
- the hand actuation path stays robot-local once the button message reaches G1.

## 11. If Something Fails First

Start with:

- `bash scripts/doctor.sh`
- [troubleshooting.md](troubleshooting.md)
- confirm `python3-zmq` and `python3-msgpack` exist on G1
- confirm `run_pico_revos_onboard.sh` is running on G1, not accidentally on the PC
- confirm the PC IP used by `--host` is the real reachable WiFi IP
