# Networking

## Public Documentation Policy

This repository uses:

- placeholders for generic instructions
- validated examples for one known working setup

It does **not** publish passwords or assume everyone's NIC names match the maintainer's environment.

## Generic Placeholders

- `<PC_WIFI_IP>`
- `<G1_WIFI_IP>`
- `<PC_WIFI_NIC>`
- `<PC_WIRED_NIC>`
- `<PC_ROBOT_DDS_NIC>`
- `<G1_DDS_NIC>`

## Validated Example Environment

Example only:

- `PC_WIFI_NIC=wlp6s0`
- `PC_WIRED_NIC=eno1`
- `PC_ROBOT_DDS_NIC=enxc8a362b326c9`
- `PC_WIFI_IP=192.168.2.6`
- `G1_WIFI_IP=192.168.2.47`
- `G1_DDS_NIC=enP8p1s0`

These values are examples from one validated setup.
Users should discover their own values before copying commands.

## NIC Roles Matter

Do not assume every wired NIC plays the same role.

Example role split from one validated setup:

| Example NIC | Role | Meaning |
|---|---|---|
| `wlp6s0` | PC WiFi NIC | used for WiFi reachability and wireless ZMQ paths |
| `eno1` | PC general wired NIC | ordinary wired network connectivity, not automatically the robot DDS NIC |
| `enxc8a362b326c9` | PC robot-side wired NIC in a legacy wired path | the NIC historically used for a robot-facing DDS subnet |
| `enP8p1s0` | G1 DDS NIC | robot-side internal hand DDS path |

Public docs should explain the role, not just the interface name.

## Fresh-Machine Network Discovery

Before you run any teleop command, discover:

1. the PC NIC that reaches G1 over WiFi or LAN,
2. the PC NIC that reaches the robot-facing DDS subnet if you use wired mode,
3. the G1 onboard NIC used for robot-side DDS or hand service binding.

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

If you are trying the wired/PC-heavy hand mode, also identify the PC NIC that reaches the robot-side DDS path.

## Ports

| Port | Meaning | Typical direction |
|---|---|---|
| `5556` | body teleoperation ZMQ path | PC manager -> body consumer |
| `5557` | feedback ZMQ path | G1-side process -> PC |
| `5560` | hand-button ZMQ path | PC hand publisher -> hand-side mapper |

## ZMQ vs DDS

Readers often confuse these.

| Layer | Typical use in this project |
|---|---|
| ZMQ | cross-machine higher-level messages such as body teleop and hand buttons |
| DDS | robot-side realtime topics such as body command/state and hand command/state |

In the wireless hand layout:

- `5560` crosses WiFi
- DDS hand topics stay local on G1

That boundary is a deliberate design choice, not an accident.

## Example Wireless Reading

When you see:

```text
python3 tools/pico_revos_mapper.py --host <PC_WIFI_IP> --port 5560
```

read it as:

- run the mapper on G1,
- connect to the PC's hand-button publisher,
- subscribe to hand-button messages over TCP,
- do not expect `localhost` to work across machines.

## Example Topic Reading

When you see:

```text
rt/brainco/left/cmd
```

read it as:

- `rt`: realtime namespace
- `brainco`: hand subsystem
- `left`: left hand
- `cmd`: command message

When you see:

```text
rt/brainco/*/*
```

the `*` characters are documentation shorthand, not something you type literally.

## Password Rule

Public docs should say:

```text
If SSH prompts for a password, use the credentials configured on your own robot.
```

Public docs should not say:

- what a default password might be
- what the maintainer's actual password is

## Practical OS Rule

For real deployment, the networking assumptions in this repo are Linux-first.

If you are on Windows:

- treat these docs as architecture and workflow guidance,
- but plan to do the actual validated teleop workflow on a native Linux machine.
