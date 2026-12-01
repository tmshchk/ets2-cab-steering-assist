# Cab Steering Assist for ETS2

> **1.0 development branch / Ветка разработки 1.0:** experimental control modes and F8 menu. See [DEVELOPMENT.md](DEVELOPMENT.md). Stable release: [v0.5.0](https://github.com/tmshchk/ets2-cab-steering-assist/releases/tag/v0.5.0).

[![Patreon — Support My Work](https://img.shields.io/badge/Patreon-Support%20My%20Work-FF424D?style=flat&logo=patreon&logoColor=white)](https://www.patreon.com/cw/ingword)

**English** | [Русский](README.ru.md)

Keyboard steering while using mouse look in Euro Truck Simulator 2.

## Why I made this

I play ETS2 with a keyboard and mouse, using the mouse to steer. Whenever I hold
the cab's mouse-look button, the game stops accepting steering corrections.
That gets awkward at junctions and roundabouts: I want to look for traffic and
still be able to adjust my turn.

I wrote this plugin to let me steer with the keyboard **only while mouse look is
active**. In my setup, I hold the right mouse button to look around. While I hold
it, I can make steering corrections with the keys assigned in the game. When I
release it, the mouse continues steering from the updated position.

The plugin follows the game's look action, not a hardcoded right mouse button.
If you change the look binding in ETS2, it follows that action.

## Compatibility

- Windows x64, tested with **ETS2 1.62.3.3** and DirectX 11.
- Keyboard + mouse steering. Tested in single-player.
- Supports this executable SHA256 only:
  `055ec5343d53bd427de54b06eca74937f0d348dbb0c5d71862edddcf45e2db66`.
- Other executable builds are rejected automatically. A game update may require
  a plugin update. Multiplayer compatibility has not been verified.

The plugin uses the game's active `camrotate` action. It does not independently
check the camera number; cab mouse look is the intended and tested use case.

## Download and install

1. Download the Windows ZIP from [Releases](https://github.com/tmshchk/ets2-cab-steering-assist/releases/latest).
2. Completely close ETS2.
3. Extract `cab_steering_assist.dll` and `cab_steering_assist.ini` into:

   ```text
   <ETS2 installation>/bin/win_x64/plugins/
   ```

   Create `plugins` if it does not exist. This is inside the game installation,
   not `Documents/Euro Truck Simulator 2/mod`.
4. Start the game and enable mouse steering in its controls settings.

Keep your existing INI when updating. Remove earlier diagnostic versions of this
plugin (`steer_probe.dll` / `native_steer_probe.dll`) if you used them. Other
plugins do not need to be removed. No injector or virtual-controller driver is required.

## Set the keys in the game

Open ETS2's keyboard settings and assign **Steer left** and **Steer right**.
The plugin reads these game actions, including additional bindings. You do not
need to enter your keys in the INI or restart the game after rebinding them.

Hold your mouse-look button, then hold a steering key. Release the key to keep
the current steering position. Pressing both directions cancels the correction.
No F8 or extra activation key is needed. Without active mouse look, the plugin
adds no steering input and normal mouse steering continues.

If you assign A/D to steering, move any conflicting indicator bindings yourself.
The plugin does not change your profile or suppress a key's other game actions.

## Adjust button steering in the INI

Edit `cab_steering_assist.ini` next to the DLL:

```ini
[steering]
enabled=1
input_source=game
low_speed_rate=0.50
high_speed_rate=0.15
high_speed_kmh=60
```

| Setting | Default | Effect |
| --- | --- | --- |
| `enabled` | `1` | `1` enables corrections; `0` disables them. |
| `input_source` | `game` | Use steering keys assigned inside ETS2. Leave this as `game`. |
| `low_speed_rate` | `0.50` | Steering-position change per second at zero vehicle speed. Center to full lock takes about 2 seconds. |
| `high_speed_rate` | `0.15` | Rate at `high_speed_kmh` and above. Center to full lock takes about 6.7 seconds. |
| `high_speed_kmh` | `60` | Vehicle speed in km/h at which the high-speed rate is reached. |

Between 0 and 60 km/h, the rate changes smoothly from `0.50` to `0.15`. At
30 km/h it is `0.325`. Reverse uses the same calculation based on absolute speed.
Higher rates turn faster; lower rates allow finer corrections. Set both rates
equal for the same button-steering speed at all vehicle speeds.

Rates are fractions of the internal steering axis per second, not degrees.
The center-to-lock times describe that internal position; the game's steering
nonlinearity and vehicle response also affect what you see.

Use a decimal point. Both rates accept `0.01`–`3.00`; `high_speed_rate` must not
exceed `low_speed_rate`. `high_speed_kmh` accepts `1`–`200`.
Valid changes reload within roughly one second during gameplay. Invalid settings
leave the last valid configuration active. These settings affect the plugin's
button corrections, not mouse sensitivity. Defaults are supplied in the INI;
they are not imported from the game.

For example, `low_speed_rate=0.75` makes low-speed corrections faster. Changing
`high_speed_rate` to `0.10` makes corrections at 60 km/h and above gentler.

## Uninstall and troubleshooting

Close ETS2 and remove `cab_steering_assist.dll`. No profile changes need undoing.
The plugin writes `cab_steering_assist.log` beside the DLL. If steering does not
work, check the executable version, mouse-steering mode and in-game left/right
bindings. `input_source=game` and `bindings_ready=1` in the log mean both game
actions were found. Start testing while parked, then try a low-speed maneuver.

## License

[MIT](LICENSE.txt). Dependency licenses: [MinHook](MINHOOK-LICENSE.txt), [SCS SDK](SCS-SDK-LICENSE.txt).
Ready-to-install builds are available from Releases. To compile the plugin, see [BUILDING.md](BUILDING.md).
This is an unofficial project, not affiliated with SCS Software.

## ☕ Fuel the Development

My truck runs on diesel, but I run on coffee.

All my mods and plugins are free and always will be. If you enjoy my work, consider buying me a virtual coffee on Patreon.

- $1 — A Little Thank You
- $5 — Buy Me a Coffee
- $10 — Coffee & Cookies

**[Support me on Patreon](https://www.patreon.com/cw/ingword)**

No paywalls. Just coffee, code, and trucks. 🚛
