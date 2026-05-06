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

Start on the Ubuntu workstation:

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
