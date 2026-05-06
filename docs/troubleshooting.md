# Troubleshooting

## 1. `Address already in use` On `5556` Or `5560`

Meaning:

- an older manager instance is still holding the port,
- or you accidentally started two publishers.

Check:

- kill the previous manager process
- confirm only one publisher owns `5556`
- confirm only one publisher owns `5560`

Typical symptom:

```text
zmq.error.ZMQError: Address already in use
```

## 2. Wireless Bridge Starts And Immediately Exits

Meaning:

- the onboard script started,
- but either `hand_bridge_stdin` or the mapper died,
- so cleanup ran and the script shut itself down.

Check:

- `python3-zmq` exists on G1
- `python3-msgpack` exists on G1
- `build/hand_bridge_stdin` exists on G1
- the log for `hand_bridge_stdin` contains a useful error
- the `--host` IP really points to the PC publisher

## 3. `ModuleNotFoundError: No module named 'zmq'`

Meaning:

- the Python bridge dependencies are missing on that machine.

Fix on Ubuntu:

```bash
sudo apt update
sudo apt install -y python3-zmq python3-msgpack
```

## 4. CMake Cache Mentions The Wrong Source Directory

Meaning:

- you copied a `build/` directory from another machine or path,
- the cached CMake source path no longer matches.

Fix:

```bash
rm -rf build
bash scripts/build.sh
```

## 5. Body Enters The Wrong Mode After A Combo

Meaning:

- button combinations overlapped during release,
- or you transitioned too quickly from one combo to the next.

Fix:

- fully release `A + B + X + Y` before pressing `A + X`
- fully release `A + X` before entering hand mode
- keep body combos as the first thing to debug

## 6. Body Works But Hand Does Not

Check:

- hand mode is actually enabled
- `5556` and `5560` are not confused
- the correct hand bridge mode is running
- `brainco_hand_server` is alive
- the target hand is what you think it is

## 7. Hand Works But Body Mode Switching Feels Wrong

Check:

- body combinations still have priority
- the runtime is still filtering body-combo frames away from the hand path
- the docs and the real mapping still match

## 8. Wireless Mode Fails

Check:

- the PC can route to `<G1_WIFI_IP>`
- G1 can reach `<PC_WIFI_IP>`
- the onboard bridge is actually running on G1
- the PC publisher bound to `5560`

## 9. Wired Mode Fails

Check:

- you identified the correct `PC_ROBOT_DDS_NIC`
- the PC truly reaches the robot-facing DDS path
- you did not accidentally use a generic wired NIC instead of the robot-facing one

If you cannot establish the PC-side DDS route cleanly, prefer the wireless/onboard-heavy hand mode.

## 10. `DISPLAY` Warnings Or Missing GUI

Meaning:

- you are in a headless shell or SSH session,
- visualization may not open even if the teleop logic is fine.

The core questions are:

- does the manager still publish?
- does the deploy process still run?
- do the hand services still receive commands?

## 11. Windows Or WSL2

If the behavior differs from these docs and you are not on native Linux, treat that as a major variable first.

This repo's validated deployment story is Linux-first.

## 12. Documentation Mismatch

If multiple users keep asking the same question:

- the docs are not clear enough yet
- fix the docs before adding more features
