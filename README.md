# Amiga 50 fps patches

Classic Amiga games running under WHDLoad at **50 fps**. Game speed and logic are unchanged. In every game press **F9** to switch the effect on/off.

**Open the site: https://sviru007.github.io/amiga-50fps/** , pick a game, drop your own WHDLoad game folder on its page, and download the patched folder as a ZIP. Everything happens in your browser; the pages contain **only the patch, no game data**.

| Game | Patcher (open in browser) | Supported | Status |
|---|---|---|---|
| Cannon Fodder | [**Open patcher**](https://sviru007.github.io/amiga-50fps/cannon-fodder.html) | English, slave 2.0 and 3.x | tested on real A1200/68060 |
| Cannon Fodder 2 | [**Open patcher**](https://sviru007.github.io/amiga-50fps/cannon-fodder.html) | English, slave 1.12 to 1.17 | tested on real A1200/68060 |
| The Chaos Engine AGA (AGA release) | [**Open patcher**](https://sviru007.github.io/amiga-50fps/chaos-engine-aga.html) | slave 2.1 (16.04.2020), needs A1200 / A4000, 4 MB fast | v7: own new engine and save games, tested in an emulator (not every level played yet) |
| The Chaos Engine (AGA + ECS) | [**Open patcher**](https://sviru007.github.io/amiga-50fps/chaos-engine.html) | slave 2.1 (16.04.2020), needs 68020+, 2 MB chip, 4 MB fast | v9.1: new engine and save games, tested in an emulator (not every level played yet) |
| SWIV | [**Open patcher**](https://sviru007.github.io/amiga-50fps/swiv.html) | WHDLoad install 1.9 or 1.7, needs a 68020+ CPU and 2 MB chip (or 1 MB chip + 2 MB fast) | tested on real A1200/68060 (install 1.7; the 1.9 build in an emulator so far); also runs on an A500 with ECS, 68020 and 2 MB chip (emulator); not every level played yet |
| Xenon 2: Megablast | [**Open patcher**](https://sviru007.github.io/amiga-50fps/xenon2.html) | WHDLoad install 1.13, two-disk release; needs an AGA Amiga with a 68020+ CPU and 2 MB chip (fast RAM recommended) | earlier versions tested on real A1200/68060 (first level); v9 in an emulator so far |
| Lethal Xcess | [**Open patcher**](https://sviru007.github.io/amiga-50fps/lethal-xcess.html) | WHDLoad install 1.3; needs an AGA Amiga with a 68020+ CPU and 2 MB chip (fast RAM recommended) | tested on real A1200/68060; all five levels run in an emulator |
| Wings of Death | [**Open patcher**](https://sviru007.github.io/amiga-50fps/wings-of-death.html) | WHDLoad install 1.03; needs an AGA Amiga with a 68020+ CPU and 2 MB chip | tested on real A1200/68060; all seven stages run in an emulator |
| Dragon Spirit | [**Open patcher**](https://sviru007.github.io/amiga-50fps/dragon-spirit.html) | WHDLoad install 1.3; needs an AGA Amiga with a 68020+ CPU and 2 MB chip | emulator-tested; real hardware not yet |
| Risky Woods | [**Open patcher**](https://sviru007.github.io/amiga-50fps/risky-woods.html) | WHDLoad install 1.2; made for an A1200 with fast RAM and 2 MB chip | tested on a real A1200 |
| R-Type II | [**Open patcher**](https://sviru007.github.io/amiga-50fps/r-type-2.html) | WHDLoad install 30.03.2021 (R-Type2.Slave); needs an AGA Amiga with a 68020+ CPU, 2 MB chip and fast RAM | tested on a real A1200 |
| Gods | [**Open patcher**](https://sviru007.github.io/amiga-50fps/gods.html) | WHDLoad install 3.2; needs an AGA Amiga with a 68020+ CPU, 2 MB chip and fast RAM (4 MB for the optional music from your own PC version) | tested on a real A1200 |
| Speedball 2 (beta) | [**Open patcher**](https://sviru007.github.io/amiga-50fps/speedball-2.html) | WHDLoad install 1.0; needs an AGA Amiga with a 68020+ CPU, 2 MB chip and fast RAM | beta, runs on a real A1200 |
| Fire & Ice | [**Open patcher**](https://sviru007.github.io/amiga-50fps/fire-and-ice.html) | WHDLoad install 3.4; needs an AGA Amiga with a 68020+ CPU, 2 MB chip and 4 MB fast RAM | checked in an emulator |
| Lotus Esprit Turbo Challenge | [**Open patcher**](https://sviru007.github.io/amiga-50fps/lotus-esprit.html) | WHDLoad install 1.1; needs an AGA Amiga with a 68020+ CPU, 2 MB chip and 4 MB fast RAM | runs on a real A1200 |
| Banshee AGA | [**Open patcher**](https://sviru007.github.io/amiga-50fps/banshee.html) | WHDLoad install 4.0, floppy version; needs an AGA Amiga with a 68020+ CPU, 2 MB chip and fast RAM | tested on a real A1200 |
| Truxton (Sega Mega Drive conversion) | [**Open patcher**](https://sviru007.github.io/amiga-50fps/truxton.html) | your own Mega Drive / Genesis ROM; needs an AGA Amiga with a 68020+ CPU, 2 MB chip, 4 MB fast and WHDLoad | tested on real A1200/68060; standard 68EC020 in an emulator |

## Layout

Each game page is one self-contained HTML file (`cannon-fodder.html`, `chaos-engine.html`, `chaos-engine-aga.html`, `swiv.html`, `xenon2.html`, `lethal-xcess.html`, `wings-of-death.html`, `dragon-spirit.html`, `risky-woods.html`, `truxton.html`, `banshee.html`, `gods.html`, `r-type-2.html`, `speedball-2.html`, `lotus-esprit.html`, `fire-and-ice.html`; patch code and logic included, readable, no external requests). No game data must be committed (see `.gitignore`).

## Disclaimer

Unofficial and not affiliated with the original developers, publishers or the WHDLoad authors. You need your own legal copy of each game. Back up your files before using any patch.

*Developed with AI assistance (Claude).*

MIT licensed (see `LICENSE`). Exception: the `munt/` folder, the source of the music engine inside `gods.html`. It is the Munt synth engine (mt32emu 2.8.6) with a small wrapper, under the GNU LGPL 2.1 or later (see `munt/mt32emu/COPYING.LESSER.txt`); `munt/build.sh` rebuilds it.
