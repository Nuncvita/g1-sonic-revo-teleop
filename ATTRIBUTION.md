# Attribution

## Positioning

This repository is an **unofficial integration overlay** for Unitree G1 teleoperation with:

- SONIC / GR00T body teleoperation
- PICO VR input
- BrainCo Revo dexterous hands

It does not claim ownership of the full upstream stack.

## Upstream / External Components

### NVIDIA SONIC / GR00T

Used for:

- body teleoperation flow
- deploy path
- PICO manager ecosystem
- large parts of the whole-body control stack

### BrainCo / Unitree Hand-Service Ecosystem

Used for:

- robot-side hand service path
- DDS topic conventions for Revo control
- serial / RS485 hand actuation path

## Redistribution Boundary

This public repository should not be read as redistributing the full upstream codebases. Public upstream projects should be cloned from their own GitHub repositories, for example:

- `https://github.com/NVlabs/GR00T-WholeBodyControl`
- `https://github.com/unitreerobotics/brainco_hand_service`
- `https://github.com/unitreerobotics/unitree_sdk2`

If a dependency is provided through a vendor package, private repository, or robot image, users should obtain it through their own authorized access path.

## This Repository's Claimed Contribution

This repository should be understood as contributing:

- hand bridge integration logic
- staged gesture mapping
- body/hand control compatibility behavior
- wired and wireless deployment packaging
- network / DDS / ZMQ documentation
- real-robot troubleshooting and startup guidance

## What Is Not Claimed

This repository does not claim:

- authorship of SONIC / GR00T body policies
- authorship of BrainCo or Unitree official hand services
- official endorsement by NVIDIA, BrainCo, or Unitree
