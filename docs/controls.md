# Controls

## Shared Truth

The controls below are intended to stay the same in both wired and wireless deployment modes.

## Body Mode Entry Flow

The recommended entry order is:

1. start the processes
2. wait for the PC manager to publish body and hand-button ZMQ
3. press `A + B + X + Y` to enter planner
4. release all four buttons
5. press `A + X` to enter pose
6. release both buttons
7. press `Left Grip + Right Grip` to toggle hand mode
8. release both grips

The release steps matter.

If you slide directly from one combination to another, the system may sample a transitional combo that you did not intend.

## Body Mode Table

| Current mode | Input | Result | Why it matters |
|---|---|---|---|
| `OFF` | `A + B + X + Y` | `OFF -> PLANNER` | starts the planner/policy path |
| `PLANNER` | `A + X` | `PLANNER -> POSE` | enters pose teleoperation |
| `POSE` | `A + X` | `POSE -> PLANNER` | returns to planner |
| `POSE` | hold `Left Menu` | `POSE -> POSE_PAUSE` | temporarily pause pose input |
| `POSE_PAUSE` | release `Left Menu` | `POSE_PAUSE -> POSE` | resume pose teleoperation |

`POSE_PAUSE` is useful when the human operator needs to re-position physically without immediately sending new pose frames.

## Hand Mode

| Input | Action | Notes |
|---|---|---|
| `Left Grip + Right Grip` | Toggle hand mode | Release both grips after entering |
| `Left Stick Click` | Cycle target hand | `left -> right -> both -> left`; best used outside planner-side stick-click body logic |
| `Right Stick Click` | Cycle showcase actions | Not used for continuous mode |

## Practical Gestures

| Input | Gesture | Purpose |
|---|---|---|
| `A` | `open_release` | Open / release |
| `B` | `power_wrap` | Power grasp / wrap grasp |
| `X` | `precision_tip_pinch` | Thumb-index precision pinch |
| `Y` | `key_lateral_pinch` | Lateral pinch |
| `Left Trigger` | `tripod_pick` | Thumb-index-middle grasp |
| `Right Trigger` | `point_press` | Point / press |
| `Left Grip` | `hook_pull` | Hook / pull |
| `Right Grip` | `thumbs_up` | Thumbs-up |

## Showcase Cycle

1. `thumbs_up`
2. `peace`
3. `heart_single`
4. `heart_pair`
5. `middle_finger`
6. `pinky_up`

## Body Priority

Body-mode combinations should always have priority over hand gestures.

That means body combinations such as planner / pose transitions should not be stolen by the hand path.

## Conflict Rules

- hand mode does not override body emergency or body mode-switch combinations
- if the runtime marks the current frame as body-combo-active, the hand path should ignore that frame
- entering hand mode should not immediately fire a grip gesture; release the grips first
- single-button gestures are the normal hand-command path; combined face-button input belongs to body logic

## Practical Usage Notes

- use `A` as the safest way to release after a grasp
- use `B` for cups, handles, and larger objects
- use `X` for small precise objects
- use `Y` for card-like or key-like lateral pinch tasks
- use `Left Trigger` when two-finger pinch feels too weak or unstable
- use `Right Trigger` for pointing or button pressing

The design goal is:

- body first,
- practical daily hand actions first,
- showcase gestures on a separate cycle instead of taking over the main action buttons.
