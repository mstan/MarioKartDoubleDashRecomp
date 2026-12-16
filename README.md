# Mario Kart: Double Dash!!

This GameCube profile uses the US game disc (GM4E01, revision 0). The bonus
disc has a different program. Select the original game image in the launcher
and press Play. Keep the image available while playing.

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
