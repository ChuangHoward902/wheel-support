# wheel-support

Steering wheel support for the VIctory Xbox Series compatibility runtime: steering, pedals, wheel buttons and force feedback, plus a small SHVI plugin that switches the wheel off while you are on foot.

> **This repository contains no game files.** You must supply your own copy of the game. Nothing here downloads, extracts or redistributes game content.

> **For GTA VI, story mode only.** Made for the Xbox Series build of Grand Theft Auto VI (version 1.0.2.1) running on PC through a VIctory runtime. Single-player story mode only: do not use it online.

> **Tested on one PC only (mine).** It may not work the same with other wheels, other hardware, other runtime versions or other game builds. Axis numbers and button numbers differ between wheels; see [Find your wheel's axes and buttons](#find-your-wheels-axes-and-buttons).

## What it does

- **Steering** on the left stick, with a sensitivity setting and an anti dead zone, so small corrections get past the game's own stick dead zone.
- **Throttle and brake** on the right and left triggers. In the runtime's PC keyboard-and-mouse mode the wheel is kept apart from the mouse, so the pedals stay pedals in a vehicle.
- **Wheel buttons** mapped to any pad input (for example the shift paddles to the turn signals).
- **Force feedback** through DirectInput: a centering spring (with a share that pulls in full as soon as the wheel leaves the centre), a damper, and the game's controller rumble as a shake on the wheel (impacts, kerbs).
- **On foot, the wheel is off**: no input and no force, so the wheel turns freely. The `wheel_link` plugin asks the game whether the player sits in a vehicle.
- **Live settings**: the runtime reads the settings again every half second, so a menu (for example [control-menu](https://github.com/ChuangHoward902/control-menu)) can change them while you play.

## Contents

| Path | What |
|---|---|
| `runtime-patch/victory-wheel-support.patch` | The runtime change: input from a joystick or wheel (`joyGetPosEx`), DirectInput force feedback, keyboard remapping (`VICTORY_KEYMAP`). Applies to eikkapine/victory-amd v2026.11.30.8 (commit `5d91fde`). |
| `src/main.cpp` | `wheel_link`: an SHVI plugin that sets `VICTORY_IN_VEHICLE` to `1` or `0` whenever the player gets in or out of a vehicle. |

## Tested with

| Component | Version |
|---|---|
| Runtime | [eikkapine/victory-amd](https://github.com/eikkapine/victory-amd) v2026.11.30.8 with this patch and the SHVI hosted-start adapter from [Keel62155/VIctoryTrainer](https://github.com/Keel62155/VIctoryTrainer) |
| Wheel | MOZA R3 base, ES wheel, SR-P Lite pedals (MOZA Pit House 1.4.2.7) |
| PC | Windows 11, AMD Radeon RX 9070 XT, AMD Ryzen 7 7800X3D, 64 GB RAM |

## Build the runtime with the patch

You need the Rust toolchain the runtime pins and Visual Studio with the C++ desktop workload.

```powershell
git clone https://github.com/eikkapine/victory-amd
cd victory-amd
git checkout 5d91fde
git apply ..\wheel-support\runtime-patch\victory-wheel-support.patch
cargo build --release -p victory
```

The runtime's repository has since been renamed and its history rewritten, so that commit may be gone there. The patch was made against the v2026.11.30.8 source; on a later source it may need small changes.

Use the built `target\release\victory.exe` in place of the release's one. The SHVI adapter is a separate change (see VIctoryTrainer); `wheel_link` needs it.

## Build the plugin

```powershell
$env:SHVI_SDK = "D:\src\shvi-sdk"   # your SHVI SDK checkout
cmake -S . -B build -A x64
cmake --build build --config Release
ctest --test-dir build -C Release
```

Copy `build\shvi\plugins\wheel_link.asi` into your `shvi\plugins\` folder. Without it the wheel simply stays on all the time.

## Settings

Put these in the runtime launcher's "Advanced switches" (or the environment), separated by `;`.

| Setting | Default | Meaning |
|---|---|---|
| `VICTORY_WHEEL=1` | off | Turns wheel support on |
| `VICTORY_WHEEL_ID` | first non-Microsoft joystick | Joystick number 0-15 |
| `VICTORY_WHEEL_STEER` | `X` | Steering axis: `X Y Z R U V`, `-` after it to invert, `NONE` for none |
| `VICTORY_WHEEL_THROTTLE` | `Y` | Throttle axis |
| `VICTORY_WHEEL_BRAKE` | `Z` | Brake axis |
| `VICTORY_WHEEL_GAIN` | `2.0` | Stick travel per wheel turn (at 2.0 a wheel reaches full lock at half its rotation) |
| `VICTORY_WHEEL_ANTIDEADZONE` | `0.2` | Where the stick starts once the wheel leaves the centre (0-0.6) |
| `VICTORY_WHEEL_BUTTONS` | `1=A,2=B,3=X,4=Y,5=RB,6=LB,7=VIEW,8=MENU` | Wheel button number = pad input (`A B X Y LB RB LT RT L3 R3 DUP DDOWN DLEFT DRIGHT MENU VIEW NONE`); `none` for no buttons. The wheel's hat is the D-pad |
| `VICTORY_WHEEL_FFB` | on | `0` turns force feedback off |
| `VICTORY_WHEEL_SPRING` | `35` | Centering force, % |
| `VICTORY_WHEEL_SPRING_FLOOR` | `0` | Share of the centering that pulls in full past the centre, % (50: a small turn pulls half of full lock) |
| `VICTORY_WHEEL_DAMPER` | `20` | Damping, % |
| `VICTORY_WHEEL_RUMBLE` | `60` | The game's rumble as a shake, % |
| `VICTORY_WHEEL_PROBE=1` | off | Logs every joystick's raw axes and buttons, and the Xbox pads' buttons, when they change |
| `VICTORY_KEYMAP` | | Keyboard remapping, for example `SHIFT=A,CTRL=L3` |

The force-feedback strengths are shares of the wheel base's own game force-feedback strength.

### Example: MOZA R3 + ES + SR-P Lite

```
VICTORY_WHEEL=1;VICTORY_WHEEL_THROTTLE=Z;VICTORY_WHEEL_BRAKE=R;VICTORY_WHEEL_BUTTONS=1=A,2=B,3=X,4=Y,5=DUP,6=DRIGHT,7=DDOWN,8=DLEFT,13=DLEFT,14=DRIGHT;VICTORY_WHEEL_SPRING=30;VICTORY_WHEEL_SPRING_FLOOR=60;VICTORY_WHEEL_DAMPER=15;VICTORY_WHEEL_RUMBLE=55
```

Here buttons 5-8 are the wheel's D-pad and 13 / 14 the shift paddles, used as the turn signals. In Pit House the rotation was 540-900 degrees and the base's natural damper, friction and inertia low.

## Find your wheel's axes and buttons

1. Add `VICTORY_WHEEL_PROBE=1` and start the game.
2. Turn the wheel left and right, press each pedal, then press each button once, a couple of seconds apart.
3. In the runtime's log, the `WHEEL_PROBE` lines show which axis moved and which button bit was set (bit 0 = button 1).

## Known limits

- The game only sends controller rumble, not tyre or road forces, so the force feedback is simple.
- Force feedback opens the wheel exclusively while the game window has it.
- `wheel_link` and the runtime share the process environment; without the plugin the wheel is always on.
- The game's own steering is made for a stick, so a real-car rotation can feel slow in tight turns.

## Credits

- The VIctory project and eikkapine/victory-amd for the runtime (GPL-3.0).
- **modpapi** ([github.com/modpapi](https://github.com/modpapi)) for the SHVI SDK and core.
- Keel62155/VIctoryTrainer for the SHVI hosted-start adapter.

## License

GPL-3.0, like the runtime it patches. See [LICENSE](LICENSE).

This project is not affiliated with or endorsed by the game's publisher or developer.

Grand Theft Auto and GTA VI are trademarks of their respective owners. This project only names the game to say what it works with.
