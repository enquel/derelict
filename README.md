# DERELICT

*small mandi machine*

[![License: GPL-3.0-only](https://img.shields.io/badge/license-GPL--3.0--only-blue.svg)](LICENSE)

Dark ambient, sci-fi, brutalist firmware for the **M-VAVE FM-1**.
Based on [Felucca](https://github.com/hugelton/Felucca) 1.8.4 by Leo Kuroshita (Hügelton Instruments).

![DERELICT: the title screen and the idle scene](docs/derelict-hero.png)

## What you get

- **33 dark sounds** across every engine: drones, pads, signals, metal and industrial drums
  (HULL DRONE, SUB HUM, ASH CLOUD, DEEP FREEZE, HULL RING, GEIGER, BUNKER KIT and more).
- **4 slow patterns** in C Phrygian: DRIFT, ABYSS, SIGNAL, BUNKER.
- **A scene ready at power-on.** Press PLAY: sub hum, ash cloud, hull ring and bunker drums at 76 BPM, with long
  delay and reverb.
- **4 brutalist colour themes**: SLAB (concrete and sodium orange), VOID, SODIUM, RUST.
- **A new title screen** and an **idle scene** that appears after 90 seconds without touching the panel.
  Press anything to get back.

Everything else is Felucca's: the engines, sequencer, editor protocol and project format. Felucca and DERELICT
open each other's projects. Full details: [DERELICT.md](DERELICT.md).

![The four colour themes](docs/derelict-palettes.png)

## Install

**Easiest:** connect the FM-1 by USB and open the
[DERELICT web installer](https://enquel.github.io/derelict/) in Chrome or Edge. Press *Install*.
It also has a way back to the official firmware, which saves a full backup first.

**Or with Python** (the same package, from a terminal):

1. **Download** `derelict-v0.1.fwsc` from the [latest release](https://github.com/enquel/derelict/releases/latest).
2. **Install Python 3**, then the MIDI library: `pip install mido python-rtmidi`
3. **Get the two tools:** [download this repository](https://github.com/enquel/derelict/archive/refs/heads/derelict.zip)
   and unzip it. Put the `.fwsc` file in the unzipped folder.
4. **Connect the FM-1 by USB** and run, in that folder:
   ```
   python tools/fm1_backup.py my-backup.json
   python tools/fm1_install.py derelict-v0.1.fwsc
   ```
   The first line saves your music, presets, samples and settings to `my-backup.json`.
   The Felucca web editor's *Restore backup* can load it.

On the first start, DERELICT switches to its colours and its scene. Your last song is kept in the first empty
project slot (the screen says SONG KEPT IN A, B, C or D).

**Going back:** install a Felucca package with the same tool, or use Felucca's
[web installer](https://hugelton.github.io/Felucca/), which also offers the official firmware.

## Build from source

The toolchain runs on Linux x86-64, so the build uses Docker
([docker/Dockerfile](docker/Dockerfile)). See [DERELICT.md](DERELICT.md#build). Felucca's own build notes:
[BUILDING.md](BUILDING.md).

## Credits and licence

DERELICT is free software under [GPL-3.0-only](LICENSE), like Felucca. Felucca's original README, with its
notes on support and AI-assisted development, is kept as [FELUCCA.md](FELUCCA.md). The engines and hardware layer
keep their own licences: see [CREDITS.md](CREDITS.md) and [LICENSING.md](LICENSING.md).

Felucca: Copyright (C) 2026 Leo Kuroshita (@kurogedelic), Hügelton Instruments.
DERELICT is an independent fork, not made or supported by Hügelton Instruments.
M-VAVE and FM-1 are trademarks of their respective owners. Neither Felucca nor DERELICT is affiliated with,
endorsed by or supported by M-VAVE.
