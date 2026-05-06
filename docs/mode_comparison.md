# Mode Comparison

This project keeps one shared control table while supporting two deployment layouts.

## 1. Quick Summary

| Question | Wired / PC-heavy | Wireless / onboard-heavy |
|---|---|---|
| where does more hand bridge logic run? | PC | G1 |
| what crosses WiFi for the hand path? | may depend on your environment | button-level ZMQ only |
| does hand DDS stay on G1? | not necessarily | yes |
| does the PC need a robot-facing DDS path? | yes, usually | not for the hand path |
| best for | legacy PC-centric setups | cleaner hand path on real G1 deployments |

## 2. What Stays The Same

Across both modes:

- the PICO buttons mean the same thing,
- the hand-mode toggle stays the same,
- the target-hand cycle stays the same,
- the body-priority rule stays the same,
- the operator should not have to learn two different control maps.

See [controls.md](controls.md).

## 3. What Actually Changes

Only these things should change between modes:

- process placement,
- network endpoints,
- whether the hand bridge talks to DDS locally on G1 or from the PC side,
- which NIC matters most.

## 4. Which Mode Should Most New Users Start With

If you have a G1 and can SSH into the onboard machine, the more robust starting point is usually:

- **wireless / onboard-heavy for the hand path**

because:

- only button messages cross WiFi,
- hand DDS stays local,
- the robot-side service remains where it naturally belongs.

## 5. When Wired Still Makes Sense

Wired still makes sense if:

- your PC already has a clean robot-facing DDS route,
- you do not want to move the hand bridge onto G1 yet,
- you are deliberately maintaining a PC-centric deployment.

## 6. One Honest Warning

Do not confuse:

- "wireless body teleop"
- with "every control message should go over WiFi"

This repo's design argues the opposite for the hand path:

- high-level button messages can cross WiFi,
- robot-side hand DDS is better kept local when possible.
