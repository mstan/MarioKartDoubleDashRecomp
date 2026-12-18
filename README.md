# Mario Kart: Double Dash!!

> [!WARNING]
> **Early preview — playtesters wanted**
>
> This game boots and appears to run well, but hasn’t been tested from start to finish.
>
> We’re sharing the source to show what [gcnllr](https://github.com/mstan/gcnllr) can do and find early playtesters. Build from source or [join RAID](https://discord.gg/Ad9BwSzctP) to request a playtest build.

Play on one GameCube or link two on the same Windows PC for up to eight players.

Extract your playtest ZIP and open **MarioKartDoubleDash.exe**. Select your US
game disc image (GM4E01, revision 0) and matching GameCube IPL (`ipl.bin`).
The bonus disc runs a different program. Keep the disc image available while
playing. The launcher accepts ISO, GCM, CISO and GCZ.

## Local LAN

![Both GameCubes at the LAN Mode menu](docs/screenshots/double-dash-lan.png)

Turn on **Mods → Local LAN** and assign different devices to **P1** and
**P5**. Players 1–4 use the first window and players 5–8 use the second.
Each console gets its own monitor and audio settings. The link stays on
this PC and needs no physical Broadband Adapter or internet connection.

Version 1.0.0 supports this two-console setup. The source version
adds a **Co-op** setting and shows port assignments when you hover over
**GameCubes**. Player builds offer two consoles. Development builds also
offer three to eight consoles, which can run below full speed.

<details>
<summary>Player and kart limits for all development layouts</summary>

| GameCubes | Solo karts per screen | Solo players total | Co-op karts per screen | Co-op players total |
| ---: | ---: | ---: | ---: | ---: |
| 2 | 4 | 8 | 2 | 8 |
| 3 | 2 | 6 | 2 | 12 |
| 4 | 2 | 8 | 2 | 16 |
| 5 | 1 | 5 | 1 | 10 |
| 6 | 1 | 6 | 1 | 12 |
| 7 | 1 | 7 | 1 | 14 |
| 8 | 1 | 8 | 1 | 16 |

The [original LAN setup](https://www.gamingalexandria.com/gc/Mario%20Kart%20Double%20Dash/Mario%20Kart%20Double%20Dash%20-%20Cleartype.pdf#page=6)
allows eight systems. [Nintendo's multiplayer overview](https://www.nintendo.co.jp/ngc/gm4j/01-4.html)
lists eight solo players or 16 in Co-op. Four GameCubes let 16 people play
on four split screens. Eight give each pair its own full screen. Running
more windows increases the load on your PC.

</details>

### Setting up a source build

1. **Assign controllers.** Start with port 1 on each GameCube and fill
   ports in order. With Co-op on, assign ports 1 and 2 together for the
   first kart, then 3 and 4 for a second kart where available. Use a
   different controller for each player. One player can use the keyboard
   with their window focused.
2. **Check the tabs.** For example, **P5 GC2.1** means Player 5 uses
   GameCube 2, port 1. With two consoles, P1 and P5 lead the two groups.
   With four consoles and Co-op off, P1, P3, P5 and P7 lead. Changing
   the layout keeps bindings by player number and remaps their ports.
   Missing assignments appear by the tabs and when hovering over **Play**.
3. **Choose outputs.** In Local LAN, select a monitor and audio output
   for each window. Audio starts on **System default**. Use separate
   speakers or set extra windows to **None** to avoid duplicate sound.
   Windows sharing a monitor are arranged together.
4. **Press Play.** Wait until the game reports the chosen number of
   systems before pressing **Start**. The launcher sets the initial
   Co-op and Screen Division values. Confirm **OK!**, choose **Start Game**
   and select the number of karts on each console. Press **A** on each
   screen to enter. Keep the in-game settings consistent with the ports
   you assigned.

<details>
<summary>Development build with eight GameCubes and only Player 1 assigned</summary>

![Sixteen Co-op ports with the missing controllers listed by GameCube and Play disabled](docs/screenshots/controllers.png)

</details>

The groups can be different sizes. The game uses the same screen division
on all consoles, so smaller groups can have empty views. Here seven
players share two 16:9 windows.

| GameCube 1 · four karts | GameCube 2 · three karts |
| --- | --- |
| ![Four drivers on the first display](docs/screenshots/lan-four.png) | ![Three drivers and one unused view on the second display](docs/screenshots/lan-three.png) |

<details>
<summary>Development screenshots with four and eight consoles</summary>

### Four screens, eight karts

In this Baby Park race, each GameCube has two co-op teams. The labels
P1 to P4 on each screen are local controller ports. The large numbers
identify the eight karts across the whole race.

| GameCube 1 · Players 1–4 | GameCube 2 · Players 5–8 |
| --- | --- |
| ![Co-op karts 1 and 2](docs/screenshots/lan-coop-1.png) | ![Co-op karts 3 and 4](docs/screenshots/lan-coop-2.png) |
| **GameCube 3 · Players 9–12** | **GameCube 4 · Players 13–16** |
| ![Co-op karts 5 and 6](docs/screenshots/lan-coop-3.png) | ![Co-op karts 7 and 8](docs/screenshots/lan-coop-4.png) |

### Eight screens, eight karts

With eight GameCubes, each team gets a full screen. The eight-window setup
can run well below full speed even at native resolution with interpolation
off. For 16 players on one PC, try four split screens first.

| LAN discovery | GameCube 8 |
| --- | --- |
| ![Eight GameCubes connected](docs/screenshots/lan-eight-systems.png) | ![One Co-op kart on the eighth screen](docs/screenshots/lan-eight-racing.png) |

</details>

Each additional console keeps a separate memory card in its own profile
folder. On first use, it copies GameCube 1's enabled Slot A card if
available. Subsequent saves stay separate.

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

---

<p align="center">
  <sub><b>R.A.I.D. — Retro AI Development</b> · a Discord for AI-assisted retro reverse-engineering, decomp &amp; recomp</sub>
</p>

<p align="center">
  <a href="https://discord.gg/Ad9BwSzctP"><img src=".github/raid-discord.png" alt="Join the Retro AI Development (R.A.I.D.) Discord" width="200"></a>
</p>
