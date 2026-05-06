# Prerequisites

This page is for the reader who may be starting from:

- one fresh Linux machine,
- a robot that is already physically assembled,
- little confidence about which software belongs where.

The goal is to make the setup path readable before the mode-specific quickstarts begin.

## 1. Recommended Host OS

Recommended for actual real-robot work:

- PC workstation: Ubuntu Linux, apt-based environment
- G1 onboard computer: vendor-supported Linux / JetPack image
- shell: `bash`
- common tools: `ssh`, `rsync`, `ip`, `cmake`, `python3`

Not currently claimed as validated:

- native Windows end-to-end deployment,
- WSL2-based real-robot teleoperation,
- generic Windows parity for PICO + GPU + robot networking,
- Windows parity for USB / DDS / ZMQ robot deployment.

Practical advice:

- if you only have Windows, use it for browsing the repo if needed,
- but prepare a native Ubuntu machine for the real deployment work,
- do not treat WSL2 as equivalent to native Linux for real robot control unless you have independently validated the networking, USB, DDS, GPU, and vendor SDK layers.

## 2. What You Need Physically

Minimum for the full workflow:

- Unitree G1
- PICO headset and controllers
- BrainCo Revo hands
- one Linux workstation
- network connectivity between the PC and G1

For the wireless/onboard-heavy hand mode you also need:

- SSH access to the G1 onboard machine

For the wired/PC-heavy hand mode you also need:

- a usable PC-to-robot DDS path
- a robot-facing PC NIC that reaches the correct subnet

## 3. What This Repository Does And Does Not Include

This repo is intentionally thin.

It should include:

- integration documentation,
- bridge logic you are allowed to redistribute,
- scripts and patches for your overlay,
- media and reproducible startup guidance.

It should not be expected to include:

- every upstream SONIC / GR00T file,
- every vendor hand-service file,
- every binary dependency,
- private environment state from the maintainer's lab.

## 4. Upstream Software You Must Obtain Separately

You should expect to obtain or already have access to:

- the upstream SONIC / GR00T whole-body control workspace,
- the BrainCo / Unitree hand-service workspace or installation,
- Unitree SDK dependencies required by your robot-side stack,
- the PICO-side software and PC-side XR / teleop service used by your upstream workflow.

This repo does not mirror third-party trees by default. Public dependencies should be cloned from their upstream repositories, and vendor or private dependencies should be obtained from the source you are authorized to use. Do not copy a dependency into this repo just because it exists on your workstation.

Known public upstream commands:

```bash
git clone https://github.com/NVlabs/GR00T-WholeBodyControl.git GR00T-WholeBodyControl
git clone https://github.com/unitreerobotics/brainco_hand_service.git brainco_hand_service
git clone https://github.com/unitreerobotics/unitree_sdk2.git unitree_sdk2
```

See [../upstream/clone_instructions.md](../upstream/clone_instructions.md).

## 5. Suggested Directory Layout

One clean layout on the PC is:

```text
~/robotics/
├── g1-sonic-revo-teleop/
├── GR00T-WholeBodyControl/
└── brainco_hand_service/
```

If you also keep a copy on G1, a common layout is:

```text
~/project/
└── g1-sonic-revo-teleop/
```

The exact names do not matter.
What matters is:

- you know which directory is the thin public overlay,
- you know which directory is the upstream body stack,
- you know which directory holds the robot-side hand service.

## 6. Linux Packages Worth Installing First

On a fresh Ubuntu workstation, these are reasonable baseline packages:

```bash
sudo apt update
sudo apt install -y \
  git \
  rsync \
  python3 \
  python3-venv \
  python3-pip \
  build-essential \
  cmake \
  python3-zmq \
  python3-msgpack
```

Notes:

- the upstream SONIC / GR00T stack may require additional GPU, CUDA, TensorRT, or SDK setup beyond this page,
- the onboard G1 environment may already ship with some dependencies,
- `python3-zmq` and `python3-msgpack` are especially relevant for the hand-button bridge path.

## 7. What To Clone Or Download First

Suggested order:

1. clone this overlay repo,
2. obtain the upstream SONIC / GR00T workspace,
3. obtain the BrainCo / Unitree hand-service workspace or installation,
4. build or verify the body stack using upstream instructions,
5. then add this repo's hand overlay.

Example commands with placeholders:

```bash
mkdir -p ~/robotics
cd ~/robotics

git clone https://github.com/Nuncvita/g1-sonic-revo-teleop.git g1-sonic-revo-teleop
git clone https://github.com/NVlabs/GR00T-WholeBodyControl.git GR00T-WholeBodyControl
git clone https://github.com/unitreerobotics/brainco_hand_service.git brainco_hand_service
git clone https://github.com/unitreerobotics/unitree_sdk2.git unitree_sdk2
```

For the hand-service side, use the vendor-authorized source available to you.
Do not assume a random mirrored fork is safe or correct.

## 7.5 Create Your Local Config Once

After cloning this repo:

```bash
cd g1-sonic-revo-teleop
bash scripts/configure.sh
```

This writes `configs/network.env`.
Check these values before running the real robot:

- `GR00T_ROOT`
- `G1_USER`
- `PC_WIFI_IP`
- `G1_WIFI_IP`
- `G1_DDS_NIC`
- `PC_ROBOT_DDS_NIC` if you want the wired mode

That single file is what the helper scripts use.

## 8. Network Discovery Before You Touch Any Quickstart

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

Do this before copying any command with an IP.

## 9. Decide Your Mode Early

Choose **wireless/onboard-heavy** if:

- you want only button-level hand data over WiFi,
- you want hand DDS to stay local on G1,
- you do not want to depend on a PC-side DDS route for the hand path.

Choose **wired/PC-heavy** if:

- your PC can already reach the robot-facing DDS path,
- you want to keep more of the hand bridge on the PC,
- you understand that this path is more environment-specific.

See [mode_comparison.md](mode_comparison.md).

## 10. Read These Next

After this page, read:

1. `bash scripts/bootstrap_pc_ubuntu.sh` if this is a fresh Ubuntu PC
2. [foundations.md](foundations.md)
3. [networking.md](networking.md)
4. [controls.md](controls.md)
5. your chosen mode quickstart
