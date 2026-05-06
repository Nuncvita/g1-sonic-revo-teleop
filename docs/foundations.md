# Foundations

This page is for readers who do **not** already understand the whole robotics/software stack.

The goal is simple:

- explain the repeated terms,
- explain the layers in the system,
- and make the later quickstarts readable without asking the same questions again.

## 1. Signal, Message, Process, Service

| Term | Plain meaning | Example in this project |
|---|---|---|
| signal | some information produced by one part of the system | body pose, button press, finger target |
| message | a structured packet carrying a signal | msgpack over ZMQ, DDS motor command |
| process | a running program | `pico_manager_thread_server.py`, `brainco_hand_server` |
| service | a long-running process that provides functionality | XRoboToolkit PC service, hand service |
| terminal | the shell window where you launch a process | a G1 terminal running `brainco_hand_server` |

Short version:

```text
terminal launches a process
process may provide a service
service sends or receives messages
messages carry signals
```

## 2. NIC, IP, Port, Host

| Term | Plain meaning | Example |
|---|---|---|
| NIC | a network interface on a machine | `wlp6s0`, `eno1`, `enP8p1s0` |
| IP | the network address of that interface | `192.168.2.6`, `192.168.2.47` |
| port | a service number on an IP | `5556`, `5557`, `5560` |
| host | the machine you want to connect to | `--host <PC_WIFI_IP>` |
| localhost | this machine itself | on PC it means PC; on G1 it means G1 |

Important rule:

```text
localhost on the PC is not localhost on G1
```

If two machines communicate across the network, do not write `localhost`.
Write the actual target IP.

## 3. `bind` and `connect`

You will repeatedly see these words in ZMQ-based tools.

| Term | Meaning | Example |
|---|---|---|
| `bind` | open a port here and wait for others | PC manager binds `*:5556` |
| `connect` | actively connect to someone else's port | G1 mapper connects `<PC_WIFI_IP>:5560` |

Typical body path:

```text
PC binds 5556
consumer connects to PC:5556
```

Typical hand-button path:

```text
PC binds 5560
G1 mapper connects to PC:5560
```

## 4. What ZMQ Is

In this project, ZMQ is the practical network message pipe used across machines.

It is good for:

- body teleoperation messages
- feedback messages
- hand button streams

It is **not** the same thing as:

- low-level motor DDS
- serial control
- direct electrical control of the hand

You can treat it as:

```text
"send higher-level software messages over TCP"
```

Typical examples in this repo:

- body teleoperation stream on `5556`
- feedback stream on `5557`
- hand-button stream on `5560`

## 5. What DDS Is

DDS is the robot-side real-time message bus used by the Unitree ecosystem.

Examples:

- body state / body command topics
- hand command / hand state topics

In this project:

- ZMQ is used for higher-level cross-machine messages
- DDS is used for robot-side control messages

This distinction is one of the most important things to understand.

## 6. DDS Topic

A DDS topic is a named channel.

Examples:

- `rt/lowstate`
- `rt/lowcmd`
- `rt/brainco/left/cmd`
- `rt/brainco/right/state`

You can read a name like `rt/brainco/left/cmd` as:

- `rt`: realtime topic namespace
- `brainco`: hand subsystem
- `left`: left hand
- `cmd`: command going to the hand

## 7. Serial, USB, RS485, Modbus

The Revo hand is not controlled directly by ZMQ and not directly by DDS.

The physical path is roughly:

```text
DDS hand command
  -> hand service
  -> USB serial device
  -> RS485 / Modbus RTU
  -> Revo hand
```

So the robot-side hand service is effectively a translator between:

- robot software messages
- and physical hand communication

## 8. FIFO and `stdin`

`stdin` is a program's standard input.

A FIFO is a named pipe on Linux.

In the wireless/onboard hand path, the mapper prints text commands like:

```text
left power_wrap
```

That text is piped into `hand_bridge_stdin`, which converts it into DDS hand commands.

## 9. Orin / G1 Dev Machine vs RockChip / Control Side

The robot is not "just one computer" in the simple sense.

| Part | Plain meaning | Role |
|---|---|---|
| G1 Orin / dev machine | the Linux machine you SSH into | runs deploy tools, bridge tools, hand service |
| RockChip / control side | internal control-side compute | participates in the robot control path |

This matters because:

```text
the fact that the PC can reach G1 WiFi
does not mean the PC is directly inside the robot's internal control bus
```

## 9.5 Upstream Stack vs Overlay Repo

Readers often confuse:

- the upstream body-control workspace,
- the robot-side hand-service workspace,
- and this thin integration repo.

Use this mental model:

```text
upstream body stack = where most whole-body teleop logic already lives
vendor hand stack    = where the robot-side hand service already lives
this repo            = the glue, deployment rules, bridge logic, and docs
```

That distinction is important for both:

- technical understanding,
- and honest public attribution.

## 10. The Three Important TCP Ports

| Port | Role | Direction |
|---|---|---|
| `5556` | body teleoperation ZMQ path | usually PC -> body-side consumer |
| `5557` | feedback path | usually G1 -> PC |
| `5560` | hand button stream | PC -> hand-side mapper |

Easy memory aid:

```text
5556 = body path
5557 = feedback path
5560 = hand button path
```

## 11. How To Read the Architecture Diagrams

When you see a line like:

```text
G1 pico_revos_mapper.py connect tcp://<PC_WIFI_IP>:5560
```

read it step by step:

- `G1`: the machine
- `pico_revos_mapper.py`: the process
- `connect`: it actively connects to another machine
- `tcp://<PC_WIFI_IP>:5560`: target network endpoint

When you see something like:

```text
rt/brainco/left/cmd
```

read it step by step:

- it is a DDS topic
- it belongs to the hand subsystem
- it is for the left hand
- it carries command messages

## 12. The Layered View of the Whole Project

One clean way to understand the project is this:

```text
human input layer
  -> transport layer
  -> bridge / translation layer
  -> robot-side control layer
  -> physical actuator layer
```

In this project:

- human input layer = PICO body tracking and buttons
- transport layer = ZMQ, network sockets, FIFO
- bridge layer = mapper and hand bridge
- robot-side control layer = DDS and robot-side services
- physical actuator layer = robot body + Revo hands

If something breaks, always ask:

1. which layer failed?
2. on which machine?
3. over which protocol?
4. at which named channel / port / device?

## 13. Why Two Modes Can Share One Control Table

The controls can stay the same because the operator-facing layer is stable:

```text
PICO buttons -> logical hand action names
```

The mode only changes the transport and bridge placement:

- wired mode: more bridge logic stays on the PC
- wireless mode: the mapper and DDS hand bridge move to G1

That is why this repo treats:

- `controls.md` as shared truth
- `wired_quickstart.md` and `wireless_quickstart.md` as deployment variants

That is the fastest way to stop guessing.
