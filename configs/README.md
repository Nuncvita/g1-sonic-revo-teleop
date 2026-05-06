# Configs

The main local configuration entry point is:

- `configs/network.env`

Create it by copying:

- `configs/network.env.example`

## Important Variables

| Variable | Meaning |
|---|---|
| `G1_USER` | SSH username for the G1 onboard machine |
| `PC_WIFI_NIC` | PC NIC used to reach G1 over WiFi or LAN |
| `PC_WIRED_NIC` | general wired PC NIC; not automatically the robot DDS NIC |
| `PC_ROBOT_DDS_NIC` | PC NIC used by the wired / PC-heavy hand path |
| `PC_WIFI_IP` | PC IP that G1 should use for `5556` / `5560` connections |
| `G1_WIFI_IP` | SSH / WiFi IP of the G1 onboard machine |
| `G1_DDS_NIC` | robot-side NIC used by the hand service on G1 |
| `GR00T_ROOT` | path to the upstream SONIC / GR00T workspace on the PC |
| `G1_PROJECT_DIR` | where this repo should live on G1 |
| `G1_HAND_SERVICE_DIR` | location of the BrainCo / Unitree hand-service tree on G1 |
| `BODY_ZMQ_PORT` | body teleop ZMQ port, normally `5556` |
| `BODY_FEEDBACK_ZMQ_PORT` | body feedback ZMQ port, normally `5557` |
| `HAND_ZMQ_PORT` | hand-button ZMQ port, normally `5560` |

## Safety Rule

Do not commit your edited `configs/network.env`.

The repository `.gitignore` excludes it on purpose.
