# g1-sonic-revo-teleop

Unofficial wired and wireless PICO + SONIC + Revo teleoperation overlay for Unitree G1.

This repository is a public, thin integration overlay. It does not mirror the full SONIC / GR00T, BrainCo, Unitree, or PICO upstream stacks. Instead, it documents how to connect them into a reproducible real-robot teleoperation workflow.

中文说明见 [README.zh-CN.md](README.zh-CN.md)。中文保姆级部署入口见 [docs/full_deployment.zh-CN.md](docs/full_deployment.zh-CN.md)。

This repository packages the integration layer needed to keep **SONIC whole-body teleoperation** while adding **compatible Revo hand control** with one shared control truth and two deployment layouts.

## Start Here

| Goal | Read this |
|---|---|
| Understand what this repo is | [What This Repo Contributes](#what-this-repo-contributes) |
| Deploy from zero, step by step | [Full deployment guide 中文](docs/full_deployment.zh-CN.md) |
| Check required upstream repositories | [upstream/clone_instructions.md](upstream/clone_instructions.md) |
| Choose wired or wireless mode | [docs/mode_comparison.md](docs/mode_comparison.md) |
| Run the wireless path | [docs/wireless_quickstart.md](docs/wireless_quickstart.md) |
| Run the wired path | [docs/wired_quickstart.md](docs/wired_quickstart.md) |
| Fix common failures | [docs/troubleshooting.md](docs/troubleshooting.md) |

## What This Is

This is an unofficial deployment and compatibility layer for:

- Unitree G1,
- PICO input,
- NVIDIA SONIC / GR00T whole-body teleoperation,
- BrainCo Revo hand control.

It focuses on the engineering glue that is usually missing from upstream examples:

- which process runs on which machine,
- what crosses WiFi and what should stay local,
- how body mode switching and hand gestures avoid conflict,
- how to keep one shared control mapping across wired and wireless deployments.

## What This Is Not

This is not:

- a new whole-body foundation model,
- an official NVIDIA / BrainCo / Unitree release,
- a replacement for the upstream body-control stack,
- a mirror of all third-party source trees.

## System Requirements, Read First

The deployment flow in this repo is **Linux-first**.

Recommended:

- PC workstation: Ubuntu Linux, apt-based environment
- G1 onboard machine: vendor-supported Linux / JetPack environment
- shell: `bash`
- package manager: `apt`
- network tools: `ip`, `ssh`, `rsync`

Not claimed as supported:

- native Windows real-robot deployment
- WSL2 real-robot deployment
- Windows USB / DDS / ZMQ / GPU parity with the Linux workflow

Windows is fine for reading docs, editing files, and preparing media. For actual PICO + SONIC + Revo real-robot deployment, use native Linux unless you have independently validated a Windows-specific workflow.

## What This Repo Contributes

The value of this repo is the overlay:

- preserve the upstream SONIC body path,
- add a compatible hand-control bridge,
- support both **wired** and **wireless/onboard-heavy** hand deployment modes,
- document which process runs on which machine,
- explain the real `5556` / `5557` / `5560`, DDS, NIC, and topic boundaries.

This is the part that usually costs days of real-robot debugging if it is not written down clearly.

## Audience

This repo is for people who already have, or can legitimately obtain, the upstream dependencies for:

- Unitree G1,
- SONIC / GR00T whole-body teleoperation,
- PICO input,
- BrainCo Revo hand service.

It is especially intended for readers who ask:

- which machine should run which service,
- what may cross WiFi and what should stay local,
- how to keep body mode switching and hand gestures from fighting each other,
- how to get from a fresh Linux machine to a working real-robot demo.

## Public Release / Upstream Dependency Policy

This repository is intended to be public, but it is not a mirror of every dependency it uses.

Included here:

- redistributable overlay source code owned or prepared for this repo,
- deployment scripts,
- configuration examples,
- patch notes,
- documentation, attribution, and troubleshooting notes.

Not included here:

- the full NVIDIA SONIC / GR00T upstream tree,
- the full BrainCo / Unitree hand-service tree,
- private robot credentials, lab-specific network state, or binary vendor assets.

Readers should clone public upstream projects separately and follow their own licenses and setup guides:

```bash
mkdir -p ~/robotics
cd ~/robotics

git clone https://github.com/Nuncvita/g1-sonic-revo-teleop.git g1-sonic-revo-teleop
git clone https://github.com/NVlabs/GR00T-WholeBodyControl.git GR00T-WholeBodyControl
git clone https://github.com/unitreerobotics/brainco_hand_service.git brainco_hand_service
git clone https://github.com/unitreerobotics/unitree_sdk2.git unitree_sdk2
```

If a dependency is supplied through a vendor portal, private GitHub repository, robot image, or internal installation, use that authorized source instead of copying it into this repository. Record the exact URLs, branches, tags, and commits you validated in [upstream/versions.md](upstream/versions.md).

See [upstream/clone_instructions.md](upstream/clone_instructions.md) for the full dependency layout.

## Core Idea

One shared control interface:

- same hand gestures,
- same hand-mode toggle,
- same body-priority rule,
- same operator mental model.

Two deployment backends:

- **wired / PC-heavy**
- **wireless / onboard-heavy for the hand path**

The controls stay the same.
The process placement and communication path change.

## Deployment Modes

| Mode | Best for | Main tradeoff |
|---|---|---|
| wired / PC-heavy | users who have a usable PC-to-robot DDS path and want the bridge to stay PC-side | depends more on a robot-facing PC NIC and local wired reachability |
| wireless / onboard-heavy | users who want only button-level hand messages over WiFi and want hand DDS to stay local on G1 | requires building and running the hand bridge on G1 |

See [docs/mode_comparison.md](docs/mode_comparison.md).

## Shared Controls

Both modes share the same latest mapping:

- `Left Grip + Right Grip`: toggle hand mode
- `Left Stick Click`: cycle target hand
- `Right Stick Click`: cycle showcase actions
- `A`: `open_release`
- `B`: `power_wrap`
- `X`: `precision_tip_pinch`
- `Y`: `key_lateral_pinch`
- `Left Trigger`: `tripod_pick`
- `Right Trigger`: `point_press`
- `Left Grip`: `hook_pull`
- `Right Grip`: `thumbs_up`

See [docs/controls.md](docs/controls.md).

## Architecture At A Glance

### Shared Body Path

```text
PICO
  -> pico_manager_thread_server.py
  -> ZMQ 5556
  -> SONIC deploy / policy
  -> G1 body control chain
```

### Wireless / Onboard Hand Path

```text
PICO buttons
  -> PC hand publisher
  -> ZMQ 5560 over WiFi
  -> G1 pico_revos_mapper.py
  -> FIFO / stdin
  -> hand_bridge_stdin
  -> local DDS rt/brainco/*/*
  -> brainco_hand_server
  -> USB serial / RS485 / Revo hands
```

### Wired / PC-heavy Hand Path

```text
PICO buttons
  -> PC hand publisher
  -> PC-side hand bridge
  -> robot-facing DDS path
  -> robot-side hand service
  -> Revo hands
```

See [docs/architecture.md](docs/architecture.md) and [docs/networking.md](docs/networking.md).

## From Zero To First Run

If you are starting from a fresh machine and want every step in order, use the full deployment guide:

- [docs/full_deployment.zh-CN.md](docs/full_deployment.zh-CN.md)

The short command-first route is:

1. clone this repo
2. clone or obtain the upstream dependencies listed in [upstream/clone_instructions.md](upstream/clone_instructions.md)
3. run `bash scripts/configure.sh`
4. run `bash scripts/doctor.sh`
5. read [docs/prerequisites.md](docs/prerequisites.md)
6. choose either:
   - `bash scripts/bootstrap_all_wired.sh`
   - `bash scripts/bootstrap_all_wireless.sh`
7. print the exact terminal commands with:
   - `bash scripts/print_wired_startup.sh`
   - `bash scripts/print_wireless_startup.sh`

If you want the explanation-first route instead of the command-first route, read:

1. [docs/foundations.md](docs/foundations.md)
2. [docs/networking.md](docs/networking.md)
3. [docs/mode_comparison.md](docs/mode_comparison.md)
4. [docs/controls.md](docs/controls.md)

## Documentation

- [docs/prerequisites.md](docs/prerequisites.md)
- [docs/full_deployment.zh-CN.md](docs/full_deployment.zh-CN.md)
- [docs/system_requirements.md](docs/system_requirements.md)
- [docs/foundations.md](docs/foundations.md)
- [docs/architecture.md](docs/architecture.md)
- [docs/quickstart.md](docs/quickstart.md)
- [docs/mode_comparison.md](docs/mode_comparison.md)
- [docs/controls.md](docs/controls.md)
- [docs/wired_quickstart.md](docs/wired_quickstart.md)
- [docs/wireless_quickstart.md](docs/wireless_quickstart.md)
- [docs/networking.md](docs/networking.md)
- [docs/what_changed_vs_upstream.md](docs/what_changed_vs_upstream.md)
- [docs/troubleshooting.md](docs/troubleshooting.md)
- [docs/safety.md](docs/safety.md)
- [scripts/README.md](scripts/README.md)
- [docs/README.zh-CN.md](docs/README.zh-CN.md)
- [scripts/README.zh-CN.md](scripts/README.zh-CN.md)
- [configs/README.zh-CN.md](configs/README.zh-CN.md)

## Attribution Boundary

This repository builds on upstream and external ecosystems.

- Body teleoperation depends on NVIDIA SONIC / GR00T.
- Revo hand actuation depends on BrainCo / Unitree hand-service components.
- This repository's claimed contribution is the integration layer, deployment structure, compatibility logic, and documentation.

See:

- [ATTRIBUTION.md](ATTRIBUTION.md)
- [NOTICE.md](NOTICE.md)
- [docs/what_changed_vs_upstream.md](docs/what_changed_vs_upstream.md)

## Networking Policy

Public docs in this repo follow these rules:

- no passwords in tutorials,
- example NICs and IPs are labeled as examples,
- readers are taught how to inspect their own routes and interfaces.

See [docs/networking.md](docs/networking.md).

## Repository Status

This draft repository is intentionally text-complete before media-complete.

Before public launch, add:

- `media/hero.gif`
- `media/social-preview.png`
- `media/architecture.png`
- one 45 to 90 second third-person demo video

## Acknowledgements

Thanks to the upstream projects and ecosystems that make this integration possible, especially the SONIC / GR00T whole-body control stack and the BrainCo / Unitree hand-service path used by Revo hands.
