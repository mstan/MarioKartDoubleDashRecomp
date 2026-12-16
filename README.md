# Mario Kart: Double Dash!!

Race on one GameCube or link two windows on the same Windows PC for up to
eight local players.

Download the [Windows build](https://github.com/mstan/MarioKartDoubleDashRecomp/releases/latest),
extract the entire ZIP and open **MarioKartDoubleDash.exe**. Select your US
game disc image (GM4E01, revision 0) and matching GameCube IPL (`ipl.bin`).
The bonus disc runs a different program. Keep the disc image available while
playing. The launcher accepts ISO, GCM, CISO and GCZ.

## Local LAN

![Both GameCubes at the LAN Mode menu](docs/screenshots/double-dash-lan.png)

**Local LAN** starts off. Leave it off for the standard one-window game.
Turn it on in **Mods** to connect two virtual GameCubes on this PC. The
connection uses the game's LAN mode and needs no physical Broadband
Adapter. This release supports local play only.

| Window | Controller row | Lead player |
| --- | --- | --- |
| GameCube 1 | Players 1–4 | Player 1 |
| GameCube 2 | Players 5–8 | Player 5 |

1. Assign the two lead players first. For two people, try the keyboard on
   Player 1 and a gamepad on Player 5. Give each additional player a separate
   controller. Fill each row from left to right. If **Play** is gray, hover
   over it to see which player needs a controller.
2. In **Mods → Local LAN**, choose a monitor and audio output for each
   GameCube. Both start on **System default** for sound. Choose different
   devices or set one to **None** to avoid hearing the race twice. The
   launcher remembers each window's choices.
3. Press **Play**. Both games enter LAN Mode automatically. When the game
   reports two connected systems, press **Start**. If using the keyboard,
   keep its window focused.
4. Set **Screen Division** for the larger group. Use one view for a player
   on each screen, two for two karts per screen, or four for three or four.
   Confirm **OK!**, choose **Start Game** and select the number of karts
   separately in each window. Press **A** on each side to enter.

<details>
<summary>Controller setup with Player 5 still unassigned</summary>

![Eight player tabs with only the keyboard assigned to Player 1 and Play disabled](docs/screenshots/controllers.png)

</details>

The groups can be different sizes. The game uses the same screen division
on both consoles, so the smaller group can have empty views. Here seven
players share two 16:9 windows.

| GameCube 1 · four karts | GameCube 2 · three karts |
| --- | --- |
| ![Four drivers on the first display](docs/screenshots/lan-four.png) | ![Three drivers and one unused view on the second display](docs/screenshots/lan-three.png) |

GameCube 2 keeps its own controller settings and memory cards in the
`GameCube2` profile folder. Its first launch copies the first console's
enabled Slot A card if available. Subsequent saves stay separate.

## Display settings

In **Mods**, turn **Frame interpolation** off for the game's native cadence or choose
Display refresh, 120, 144, 165 or 240 fps. A new profile starts at 120 fps
with 2× internal resolution and Fit to screen. Widening the window expands
the race camera and the area where track objects are visible.

![Luigi Circuit at 32:9 with item boxes and race information across the wider view](docs/screenshots/luigi-circuit-32-9.png)

In split screen, each view expands with the window. The shared map stays
between the four views and each player's counters stay in their own corner.

![Four-player Battle mode at 16:9](docs/screenshots/battle-16-9.png)

## Building from source

Initialize the pinned submodules with `git submodule update --init --recursive`.
Follow the [engine build instructions](gcnllr/README.md) for the native tools.
Use a separate work directory and cache outside this checkout. Supply your
original ISO and a firmware directory with `ipl.bin`, `dsp_rom.bin` and
`dsp_coef.bin`.

```sh
python gcnllr/tools/title.py --title title.json build --quality release --disc "$DISC" --bios "$BIOS" --work-root "$WORK" --cache "$CACHE"
python gcnllr/tools/title.py --title title.json package --work-root "$WORK" --output "$PACKAGE"
```

The engine derives native functions directly from the verified retail DOL.
The controller and thread bindings in `title.json` use the retail addresses
identified with the [US symbol map](https://github.com/ethannicholas/mariokartdd-recomp/blob/bd36eb982ea58c6651584cc48264876d1aba9546/analysis/symbols.txt)
and checked against that DOL. No external symbol checkout is required.

Original project files are MIT licensed. See the [engine notices](gcnllr/THIRD_PARTY.md)
for the licenses applying to dependencies and combined binaries. Disc data,
firmware and generated game code stay outside this repository.
