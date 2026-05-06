# Architecture

## System Goal

Preserve SONIC body teleoperation while adding compatible Revo hand control.

The same hand-control semantics should work in both deployment modes:

- wired / PC-heavy
- wireless / onboard-heavy for the hand path

## 1. Machines And Roles

| Machine / component | Main role in this project |
|---|---|
| PICO headset + controllers | produce body tracking and button input |
| PC workstation | runs the PICO manager and publishes ZMQ streams |
| G1 onboard Linux machine | runs robot-side bridge and services in the wireless hand path |
| G1 control side | participates in the body-control chain and robot-side realtime topics |
| Revo hands | physical hand actuators |

## 1.5 System Diagram

If you are looking for the system block diagram, there are two places:

- the Mermaid diagram below, which GitHub can render directly in Markdown,
- the future image slot: `../media/architecture.png`.

The PNG is still a media TODO. It can be exported from the diagram below.

```mermaid
flowchart LR
  subgraph Operator["Operator side / PC workstation"]
    PICO["PICO headset + controllers"]
    Manager["PICO manager\nbody ZMQ 5556\nhand-button ZMQ 5560"]
    Deploy["SONIC / GR00T deploy\npolicy / planner"]
    PCBridge["PC hand bridge\nwired mode only"]
  end

  subgraph G1["Unitree G1"]
    Body["G1 body control chain"]
    Mapper["pico_revos_mapper.py\nwireless mode"]
    Bridge["hand_bridge_stdin\nlocal hand bridge"]
    DDS["local DDS\nrt/brainco/*/*"]
    Service["brainco_hand_server"]
    Hands["BrainCo Revo hands"]
  end

  PICO --> Manager
  Manager -->|"body ZMQ 5556"| Deploy
  Deploy --> Body

  Manager -->|"wireless hand-button ZMQ 5560"| Mapper
  Mapper --> Bridge
  Bridge --> DDS
  DDS --> Service
  Service --> Hands

  Manager -->|"wired / PC-heavy hand path"| PCBridge
  PCBridge -->|"robot-facing DDS path"| Service
```

## 2. Shared Body Path

The body path is conceptually shared across both modes:

```text
PICO
  -> pico_manager_thread_server.py
  -> ZMQ 5556
  -> SONIC deploy / policy
  -> G1 body control chain
```

Important point:

- this repo does not claim to replace the upstream body stack,
- it documents how to keep the hand path compatible with it.

## 3. Wireless / Onboard-Heavy Hand Topology

This is the currently preferred hand topology when you want WiFi to carry hand-button messages only.

```text
PICO buttons
  -> PC hand publisher
  -> ZMQ 5560 over WiFi
  -> G1 pico_revos_mapper.py
  -> FIFO / stdin
  -> hand_bridge_stdin
  -> local DDS rt/brainco/*/*
  -> brainco_hand_server
  -> USB serial / RS485 / Modbus RTU
  -> Revo hands
```

Meaning:

- the PC publishes button-level messages,
- G1 receives them,
- the DDS hand bridge stays local on G1,
- the physical hand service stays on G1.

This is the key reason the wireless mode is robust:

- it avoids shipping high-frequency hand DDS over WiFi.

## 4. Wired / PC-Heavy Hand Topology

This is the legacy-compatible PC-centric hand topology.

```text
PICO buttons
  -> PC hand publisher
  -> PC-side mapper / bridge path
  -> PC robot-facing DDS NIC
  -> robot-side hand service path
  -> Revo hands
```

Meaning:

- more of the hand bridge remains PC-side,
- the PC must have a usable route into the robot-facing DDS path,
- this mode is often more environment-specific than the onboard-heavy path.

## 5. Full Signal View

One useful way to read the whole system is:

```text
body tracking
  -> body ZMQ
  -> body deploy
  -> body DDS / robot control

button input
  -> hand-button ZMQ
  -> hand bridge
  -> hand DDS
  -> hand service
  -> physical hand bus
```

## 6. Terminal-Level Mental Model

In the validated wireless hand layout:

| Terminal | Machine | Typical process |
|---|---|---|
| terminal 1 | G1 | `brainco_hand_server` |
| terminal 2 | G1 | `run_pico_revos_onboard.sh` |
| terminal 3 | PC | `pico_manager_thread_server.py --manager` |
| terminal 4 | PC | SONIC deploy / policy |

In the wired hand layout:

| Terminal | Machine | Typical process |
|---|---|---|
| terminal 1 | G1 | `brainco_hand_server` |
| terminal 2 | PC | `pico_manager_thread_server.py --manager` |
| terminal 3 | PC | PC-side hand bridge |
| terminal 4 | PC | SONIC deploy / policy |

## 7. Key Design Rules

- body-mode combinations have priority over hand gestures
- one shared control table should survive both deployment modes
- `5556` is the body ZMQ path
- `5557` is the feedback path
- `5560` is the hand-button path
- in the wireless hand mode, hand DDS stays local to G1

## 8. Read This With Networking

Architecture tells you the logical path.
Networking tells you how the NICs, IPs, and ports map onto it.

Read next:

1. [networking.md](networking.md)
2. [controls.md](controls.md)
3. [mode_comparison.md](mode_comparison.md)
