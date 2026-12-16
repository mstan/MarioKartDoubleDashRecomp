# Mario Kart: Double Dash!!

This GameCube profile uses the US game disc (GM4E01, revision 0). The bonus
disc has a different program. Select the original game image in the launcher
and press Play. Keep the image available while playing.

## Display settings

In **Mods**, turn **Frame interpolation** off for native 60 fps or choose
Display refresh, 120, 144, 165 or 240 fps. A new profile starts at 120 fps
with 2× internal resolution and Fit to screen. Widening the window expands
the race camera and the area where track objects are visible.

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
