# Upstream Versions

Record the exact upstream revisions validated for a public release.

Do not leave this file vague after the first real demo release. Without version records, readers cannot tell whether they are reproducing your setup or mixing incompatible upstream revisions.

## Validated Components

| Component | Source URL | Branch / tag | Commit | Notes |
|---|---|---|---|---|
| This overlay repo | `https://github.com/Nuncvita/g1-sonic-revo-teleop` | `<record release branch or tag>` | `<record commit after first push>` | public integration layer |
| SONIC / GR00T Whole-Body Control | `https://github.com/NVlabs/GR00T-WholeBodyControl` | `<record branch or tag>` | `<record validated commit>` | body teleop stack; pull Git LFS assets as required by upstream |
| BrainCo / Unitree hand service | `https://github.com/unitreerobotics/brainco_hand_service` | `<record branch or tag>` | `<record validated commit>` | robot-side Revo2 serial-to-DDS service |
| Unitree SDK2 | `https://github.com/unitreerobotics/unitree_sdk2` | `<record branch or tag>` | `<record validated commit>` | dependency for Unitree DDS / hand-service builds |
| PICO / XR runtime | `<record official or vendor source>` | `<record branch, tag, or package version>` | `<record commit if Git-based>` | do not redistribute private runtime assets here |

## Release Checklist

Before tagging a release:

1. Run `git rev-parse HEAD` in each Git checkout and paste the commit above.
2. Record any model checkpoint or Git LFS pull date required by the upstream stack.
3. Record whether the demo used wired / PC-heavy or wireless / onboard-heavy mode.
4. Confirm that no private credentials, robot passwords, or lab-only network files were committed.

## Why This Matters

Version recording makes the public repo easier to trust because readers can separate:

- this overlay's behavior,
- upstream changes,
- local lab configuration,
- and robot-specific vendor installation differences.
