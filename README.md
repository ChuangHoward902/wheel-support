# wheel-support

Steering wheel support for the VIctory Xbox Series compatibility runtime: steering, pedals, wheel buttons and force feedback, plus a small SHVI plugin that switches the wheel off while you are on foot.

> **⬇️ Download:** this plugin is in **[GTA6-FOV-Wheel.zip](https://github.com/ChuangHoward902/gta6-fov-wheel/releases/latest)** (with the patched `victory.exe` and the other FOV / wheel plugins). See [gta6-fov-wheel](https://github.com/ChuangHoward902/gta6-fov-wheel#what-to-copy-for-what-you-want) for what to copy.

> **This repository contains no game files.** You must supply your own copy of the game. Nothing here downloads, extracts or redistributes game content.

> **For GTA VI, story mode only.** Made for the Xbox Series build of Grand Theft Auto VI (version 1.0.2.1) running on PC through a VIctory runtime. Single-player story mode only: do not use it online.

> **Supported runtime: ReVIctory only.** Wheel support is part of `runtime-patch/revictory-shvi-and-wheel.patch` for [ReVIctory](https://github.com/ReTerryDavis/ReVIctory). Stock ReVIctory, stock VIctory, victory-amd and Darner have no wheel support.

> **Tested with one wheel only: MOZA R3.** Other wheels may need other axis and button numbers (see [Find your wheel's axes and buttons](#find-your-wheels-axes-and-buttons)), and force feedback may feel different or not work.

> **Tested on one PC only (mine).** It may not work the same with other wheels, other hardware, other runtime versions or other game builds. Axis numbers and button numbers differ between wheels; see [Find your wheel's axes and buttons](#find-your-wheels-axes-and-buttons).

![The F5 menu's steering-wheel page (control-menu)](docs/wheel-menu.png)

*The steering-wheel settings in the F5 menu of [control-menu](https://github.com/ChuangHoward902/control-menu). They change live while you drive.*

## Quick checklist (for people and AI assistants)

Go through these in order. Each step says how to check it and what to do if it fails.

**What needs what:**

| Feature | Needs | Without it |
|---|---|---|
| Steering, pedals, buttons, force feedback | the patched ReVIctory `victory.exe` + `VICTORY_WHEEL=1` | no wheel at all |
| Wheel off on foot (`wheel_link.asi`) | ScriptHook VI (SHVI) + this plugin | the wheel stays on all the time, on foot too |
| Live settings in the F5 menu ([control-menu](https://github.com/ChuangHoward902/control-menu)) | SHVI + `control_menu.asi` | set `VICTORY_WHEEL_*` in the launcher and restart |

1. **Runtime.** Your `victory.exe` is ReVIctory built with `runtime-patch/revictory-shvi-and-wheel.patch`, or the prebuilt one from the [gta6-fov-wheel Releases](https://github.com/ChuangHoward902/gta6-fov-wheel/releases) (GTA6-FOV-Wheel.zip).
   - Stock ReVIctory, VIctory, victory-amd or Darner: no wheel support. Replace `victory.exe` (back up the old one).
2. **Wheel on.** `VICTORY_WHEEL=1` is in the launcher's launch overrides / advanced switches (`;`-separated), or in the environment.
   - Check: the play log (`%LOCALAPPDATA%\revictory\logs\play-*.log`, newest) has a line starting `[input] steering wheel (VICTORY_WHEEL)`.
3. **Wheel found.** The wheel is plugged in and its software is running (MOZA: Pit House) **before** the game starts.
   - Check: the play log has `steering wheel found` and `steering wheel force feedback on`.
   - `steering wheel force feedback: no wheel opened (tried again every 3 s)`: the wheel wasn't found yet. Plug it in or start its software. It retries every 3 s.
4. **Axes and buttons.** Turn the wheel and press the pedals in a vehicle.
   - Wrong pedal, or nothing happens: your wheel uses other axis numbers. Set `VICTORY_WHEEL_PROBE=1`, then see [Find your wheel's axes and buttons](#find-your-wheels-axes-and-buttons). Only a MOZA R3 is known to work with the defaults or the example below.
5. **Optional, wheel off on foot.** SHVI is installed (`shvi\shvi_core.dll`, launched with `VICTORY_SCRIPTHOOK=1` and `VICTORY_SCRIPTHOOK_DIR`), and `wheel_link.asi` is in `shvi\plugins\`.
   - Check: `shvi\shvi.log` shows `wheel_link: in a vehicle: wheel on` when you get in, and `wheel_link: on foot: wheel off` when you get out.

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
| `runtime-patch/revictory-shvi-and-wheel.patch` | The runtime change for ReVIctory: input from a joystick or wheel (`joyGetPosEx`), DirectInput force feedback, keyboard remapping (`VICTORY_KEYMAP`), and SHVI hosted start (needed by `wheel_link`). Made against ReVIctory commit `631b2ed`. |
| `src/main.cpp` | `wheel_link`: an SHVI plugin that sets `VICTORY_IN_VEHICLE` to `1` or `0` whenever the player gets in or out of a vehicle. |

## Tested with

| Component | Version |
|---|---|
| Runtime | [ReVIctory](https://github.com/ReTerryDavis/ReVIctory) `631b2ed` + `runtime-patch/revictory-shvi-and-wheel.patch` |
| Wheel | **MOZA R3** base, ES wheel, SR-P Lite pedals (MOZA Pit House 1.4.2.7). No other wheel has been tested. |
| PC | Windows 11, AMD Radeon RX 9070 XT, AMD Ryzen 7 7800X3D, 64 GB RAM |

## Build the runtime with the patch

You need the Rust toolchain the runtime pins and Visual Studio with the C++ desktop workload.

```powershell
git clone https://github.com/ReTerryDavis/ReVIctory
cd ReVIctory
git checkout 631b2ed
git am ..\wheel-support\runtime-patch\revictory-shvi-and-wheel.patch
cargo build --release -p victory
```

On a later ReVIctory source the patch may need small changes. Use the built `target\release\victory.exe` in place of your own.

If you also want [aim-lock](https://github.com/ChuangHoward902/aim-lock), apply its `02-revictory-aim-nudge.patch` on top; its patch `01` is this same patch. A prebuilt `victory.exe` with both is on the [gta6-fov-wheel Releases](https://github.com/ChuangHoward902/gta6-fov-wheel/releases) (GTA6-FOV-Wheel.zip) page.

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

- The VIctory project and ReTerryDavis/ReVIctory for the runtime (GPL-3.0). The first version of this patch was made for eikkapine/victory-amd.
- **modpapi** ([github.com/modpapi](https://github.com/modpapi)) for the SHVI SDK and core.
- Keel62155/VIctoryTrainer for the SHVI hosted-start adapter.

## License

GPL-3.0, like the runtime it patches. See [LICENSE](LICENSE).

This project is not affiliated with or endorsed by the game's publisher or developer.

Grand Theft Auto and GTA VI are trademarks of their respective owners. This project only names the game to say what it works with.
