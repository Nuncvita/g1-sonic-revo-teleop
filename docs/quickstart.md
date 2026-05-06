# Quickstart

Start here if you want the shortest safe reading order.

This quickstart assumes a native Ubuntu Linux workstation for real deployment.
Windows and WSL2 are not treated as validated deployment targets.

This repository supports:

- one shared control truth,
- two deployment layouts,
- and a clear split between upstream body control and this repo's hand overlay.

## 1. Fastest Practical Path

If you want the most "official quickstart"-like path, do this:

```bash
git clone https://github.com/Nuncvita/g1-sonic-revo-teleop.git g1-sonic-revo-teleop
cd g1-sonic-revo-teleop
bash scripts/configure.sh
bash scripts/doctor.sh
```

Then:

1. check `configs/network.env`
2. choose a mode
3. run:
   - `bash scripts/bootstrap_all_wired.sh`
   - or `bash scripts/bootstrap_all_wireless.sh`
4. print the exact terminal commands with:
   - `bash scripts/print_wired_startup.sh`
   - `bash scripts/print_wireless_startup.sh`

## 2. Explanation-First Read Order

If you are new to the stack and want the conceptual path first, use this order:

1. [prerequisites.md](prerequisites.md)
2. [foundations.md](foundations.md)
3. [networking.md](networking.md)
4. [mode_comparison.md](mode_comparison.md)
5. [controls.md](controls.md)
6. choose either:
   - [wired_quickstart.md](wired_quickstart.md)
   - [wireless_quickstart.md](wireless_quickstart.md)

## 3. What Changes Between Modes

The mode changes:

- where processes run,
- which NIC matters,
- whether the hand bridge is PC-side or G1-side,
- what crosses WiFi.

The mode should **not** change:

- what the buttons mean,
- what the gestures mean,
- how the operator enters hand mode,
- the rule that body-mode combinations have priority.

## 4. Recommended First Validation Order

Do not try to debug the whole stack at once.

Validate in this order:

1. body-only path,
2. hand service availability,
3. hand-button message path,
4. bridge-to-hand actuation,
5. combined body + hand workflow.

## 5. Choose A Mode

### Choose Wired If

- you already have a usable robot-facing DDS route from the PC,
- you want a PC-heavy bridge layout,
- you accept that this path is more environment-specific.

### Choose Wireless If

- you want the validated onboard hand-bridge route,
- you want hand DDS local on G1,
- you want WiFi to carry button-level hand messages only.

## 6. One Honest Rule

This repo is intentionally thin.

That means:

- you will still need upstream software,
- you may still need vendor-provided hand-service components,
- and the quickstarts assume you are integrating with those stacks rather than replacing them.

See [what_changed_vs_upstream.md](what_changed_vs_upstream.md).
