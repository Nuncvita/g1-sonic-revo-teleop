# Scripts

This directory contains the main entry scripts for the hand bridge.

Typical usage:

- `bootstrap_pc_ubuntu.sh`: baseline packages for a fresh Ubuntu PC
- `bootstrap_g1_ubuntu.sh`: baseline packages for G1 plus optional build
- `bootstrap_all_wireless.sh`: first-time helper for the wireless hand path
- `configure.sh`: interactive helper that writes `configs/network.env`
- `sync_to_g1.sh`: sync this repo to G1
- `doctor.sh`: quick local sanity checks
- `verify_pc_stack.sh`: verify the upstream PC stack exists
- `verify_g1_hand_stack.sh`: verify the G1-side hand stack exists
- `build.sh`: build the bridge binaries
- `run_pico_revos_fixed.sh`: wired / PC-heavy hand bridge path
- `run_pico_revos_onboard.sh`: wireless / onboard-heavy hand bridge path
- `start_pc_manager.sh`: start the PC manager with env-based paths
- `start_pc_deploy.sh`: start the PC deploy command with env-based paths
- `start_pc_hand_bridge.sh`: start the wired PC-side hand bridge
- `start_g1_hand_service.sh`: start the hand service on G1
- `start_g1_hand_bridge.sh`: start the onboard-heavy hand bridge on G1
- `print_wireless_startup.sh`: print the four-terminal wireless startup flow
- `print_wired_startup.sh`: print the four-terminal wired startup flow

These scripts are intentionally kept small so readers can inspect and modify them easily.
