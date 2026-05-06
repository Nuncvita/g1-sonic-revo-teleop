# System Requirements

This project is Linux-first.

## Recommended Deployment Environment

| Component | Recommended environment |
|---|---|
| PC workstation | Ubuntu Linux, apt-based |
| G1 onboard machine | vendor-supported Linux / JetPack |
| shell | `bash` |
| package manager | `apt` |
| common tools | `git`, `ssh`, `rsync`, `ip`, `cmake`, `python3` |

## Windows Status

Windows is not currently a validated real-robot deployment target for this repo.

That means this repo does not claim support for:

- native Windows PICO + SONIC + Revo deployment,
- WSL2 real-robot deployment,
- Windows parity for DDS,
- Windows parity for robot-facing USB / serial paths,
- Windows parity for the full vendor SDK and GPU stack.

Windows can still be useful for:

- reading the documentation,
- editing markdown,
- preparing demo media,
- browsing source code.

For actual robot deployment, use native Ubuntu unless you have independently validated your own Windows-specific workflow.

## Why This Matters

This stack touches:

- ZMQ networking,
- Unitree DDS,
- robot-facing NICs,
- USB / serial devices,
- vendor SDKs,
- GPU / TensorRT / JetPack-adjacent environments.

Those layers are much easier to reproduce on the Linux stack used by the upstream tooling and robot-side workflows.
