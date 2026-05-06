# Upstream Clone Instructions

This repository is intended to stay thin and public.

It should provide overlay code, deployment scripts, patch notes, and documentation. It should not vendor full third-party source trees when those trees can be cloned from their upstream repositories or obtained from a vendor-authorized source.

## 1. Recommended PC Layout

```text
~/robotics/
├── g1-sonic-revo-teleop/
├── GR00T-WholeBodyControl/
├── brainco_hand_service/
└── unitree_sdk2/
```

The exact paths can be changed in `configs/network.env`, but keeping the upstream stacks next to this overlay makes debugging easier.

## 2. Public Upstream Clone Commands

Do not treat these commands as the full setup. They only download source trees. Each upstream project keeps its own installation guide, license, runtime requirements, and verification steps.

Official entry points:

| Component | Official source | Read / verify first |
|---|---|---|
| SONIC / GR00T whole-body control | https://github.com/NVlabs/GR00T-WholeBodyControl and https://nvlabs.github.io/GR00T-WholeBodyControl/ | Installation (Deployment), Downloading Model Checkpoints, Quick Start, VR Teleop Setup (PICO), PICO VR Whole-body Teleop |
| BrainCo Revo2 hand hardware / SDK / protocol | https://www.brainco-hz.com/docs/revolimb-hand-dev/en/revo2/parameters.html | hardware version, communication interface, SDK / protocol, device IDs, power-on calibration behavior |
| Unitree BrainCo hand service | https://github.com/unitreerobotics/brainco_hand_service | build `brainco_hand_server`, then run `test_brainco_hand_server` before using this overlay |
| Unitree SDK2 | https://github.com/unitreerobotics/unitree_sdk2 | install dependencies, build examples, install SDK headers / libraries if required by the hand service |
| This overlay repo | https://github.com/Nuncvita/g1-sonic-revo-teleop | run only after the upstream body path and hand service have each been validated alone |

Recommended setup order:

1. Follow the official SONIC / GR00T deployment docs to prepare Ubuntu, CUDA, TensorRT, Git LFS, model checkpoints, and PICO teleop dependencies.
2. Validate the upstream SONIC body path by itself using the official quickstart / real-robot / PICO teleop documentation.
3. Build and install Unitree SDK2 if the hand-service build needs it.
4. Build and run `brainco_hand_service` on the G1 onboard machine, then verify the Revo hands with its own test program.
5. Clone this overlay repo, run `scripts/configure.sh`, run `scripts/doctor.sh`, and choose wired or wireless mode.

Then clone the source trees. Start on the Ubuntu workstation:

```bash
mkdir -p ~/robotics
cd ~/robotics

git clone https://github.com/Nuncvita/g1-sonic-revo-teleop.git g1-sonic-revo-teleop
git clone https://github.com/NVlabs/GR00T-WholeBodyControl.git GR00T-WholeBodyControl
git clone https://github.com/unitreerobotics/brainco_hand_service.git brainco_hand_service
git clone https://github.com/unitreerobotics/unitree_sdk2.git unitree_sdk2
```

For `GR00T-WholeBodyControl`, install and pull Git LFS assets when following the upstream setup guide:

```bash
sudo apt update
sudo apt install -y git-lfs
git lfs install
cd ~/robotics/GR00T-WholeBodyControl
git lfs pull
```

Then follow the upstream documentation for the body-control, model, checkpoint, PICO, and deployment environment.

## 3. Hand-Service Boundary

The public Unitree serial-to-DDS service for BrainCo Revo2 hands is currently expected at:

```bash
git clone https://github.com/unitreerobotics/brainco_hand_service.git brainco_hand_service
```

If your robot or vendor package provides a different BrainCo / Unitree hand-service source, use the source you are authorized to use and record it in [versions.md](versions.md).

Do not copy a private vendor tree, robot image directory, or local lab checkout into this repository unless its license and redistribution terms are clear.

Before connecting this overlay, first verify the hand service by following its own README:

1. install its dependencies,
2. build it on the G1 onboard machine or the documented target machine,
3. start `brainco_hand_server`,
4. run `test_brainco_hand_server`,
5. confirm the Revo hands can move without the SONIC body path involved.

## 4. Unitree SDK Boundary

The hand service may require Unitree SDK dependencies. A common public source is:

```bash
git clone https://github.com/unitreerobotics/unitree_sdk2.git unitree_sdk2
```

Build and install it according to the upstream README and your robot environment.

## 5. PICO / XR Stack Boundary

PICO / XR teleoperation support may come from the SONIC / GR00T upstream stack, a Unitree XR repository, a vendor package, or a locally validated runtime.

This overlay repository documents how the button stream is consumed by the body and hand bridge. It does not claim to redistribute every PICO or XR runtime component.

## 6. What To Record For Reproducibility

Before publishing a release, fill in [versions.md](versions.md) with:

- exact upstream URLs,
- branch or tag,
- validated commit hashes,
- whether Git LFS assets or model checkpoints were pulled,
- local patches required for the demo.

## 7. Important Boundary

This repository is not a giant mirror of all upstream code.

The intended release shape is:

- upstream code cloned separately,
- this repo providing overlay code, docs, and patch notes,
- readers able to see clearly what came from where.
