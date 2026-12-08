# DERELICT

*small mandi machine*

Dark ambient, sci-fi, brutalist firmware for the M-VAVE FM-1. It is a fork of
[Felucca](https://github.com/hugelton/Felucca) 1.8.4 by Leo Kuroshita (Hügelton Instruments), GPL-3.0-only.
The engines, sequencer, storage, update loader and hardware layer are Felucca's. DERELICT changes the look, the
sounds and what the machine does when it boots.

Package identity: `FM-1_2049`. Version string: `v0.1-F1.8.4`.

## What changes

### Look: brutalist palettes
Four palettes are added after Felucca's ten. Saved palette ids are indices, so the new ones are appended.

| Name | Background | Identity colour | Text | Active |
| --- | --- | --- | --- | --- |
| SLAB (first-boot default) | poured concrete `#181817` | raw concrete `#9E9A92` | bone `#DEDAD0` | sodium hazard `#FF7A18` |
| VOID | black | cold teal `#00B2A0` | `#B4D6D2` | white-blue `#ECF6FF` |
| SODIUM | `#0C0702` | street lamp `#FF7600` | `#EED2B2` | cyan `#00C6FF` |
| RUST | `#140C09` | oxidised hull `#EA8054` | `#E4D6CA` | verdigris `#78DED4` |

The MENU header reads DERELICT. The about page credits Felucca.

### Pictures
- **Title screen**: a brutalist megastructure with a mast and a blinking beacon, a hazard band, DERELICT in a
  stencilled block face, "small mandi machine", the version and the credit.
- **Filler**: after 90 seconds without touching the panel, the page gives way to a slow scene. Dust drifts past a
  ringed planet over a far skyline, a scan line falls, and the structure's windows go on and off. While playing,
  the beacon blinks on the beat. A ticker shows uptime and BPM. Any press brings the page back; that press is
  swallowed, like waking from SCREEN OFF. SCREEN OFF still darkens the screen after its time. The structure shifts
  a pixel or two each minute, so nothing burns in.
- Both are drawn in the current palette's colours (firmware/src/derelict_art.c).

### Sounds: 33 dark ambient presets
All are appended to each engine's factory list, so projects and user presets keep their preset numbers.

| Engine | Presets |
| --- | --- |
| ANALOG | HULL DRONE, SUB HUM, COLD STAR, RUST VEIL, STATIC SEA |
| PHASE | MONOLITH, SIGNAL, CONCRETE |
| LOFI | DEAD SAT, BEACON |
| VOICE | CATHEDRAL, GHOST VOX |
| TRIO | ORBITAL, BLACK BASS, NOTCH VOID |
| WHEEL | DEAD CHAPEL |
| GRAIN | ASH CLOUD, STATIC, DEEP FREEZE |
| PHYS | HULL RING, BOWED STEEL, DEAD WIRES, PIPE KNOCK |
| DRUM | BUNKER KIT |
| NOISE | DEEP WIND, GEIGER, TRANSMIT, REACTOR |
| FM6 | VOID BELL, IRON PAD, SONAR (Felucca's FM6 patches with new modifiers; the FM6 slot numbers are unchanged) |

### Patterns
Four phrases are added after Felucca's 13, in C Phrygian:
DRIFT (held cluster), ABYSS (sub), SIGNAL (distant pings) and BUNKER (slow industrial drums).

### Power-on scene
Press PLAY after boot to hear a full scene:

| Part | Sound | Pattern |
| --- | --- | --- |
| 1 | ANALOG SUB HUM | ABYSS |
| 2 | GRAIN ASH CLOUD | DRIFT |
| 3 | PHYS HULL RING | SIGNAL |
| 4 | DRUM BUNKER KIT | BUNKER |

The power-on globals also change: BPM 76, delay 1/8D with feedback 78 and colour 48, reverb size 118 and damping 82.

### First start
The first clean start of DERELICT on a device switches the palette to SLAB and leaves the dark scene as the music,
so a device coming from Felucca shows DERELICT at once. The last session's music is not lost: it is copied into the
first empty project slot (the screen says SONG KEPT IN A..D). With no empty slot it stays as the autosave until the
music changes. This happens once. The mark is a favourites byte that no preset uses (DRUM presets 248..255), which
Felucca keeps as saved.

## Compatibility
- Projects and user presets use Felucca's formats, so Felucca and DERELICT read each other's projects. The sound's
  parameters are saved with the project, so it plays the same in both. Only the preset name shown differs: Felucca
  wraps a preset number past its own list to one of its own presets.
- MIDI program change on an FM6 part: 0..10 pick its 11 presets, so the voice bank starts at 11 (Felucca: 8).
- The update loader is Felucca's, so any other firmware installs over DERELICT as usual.

## Tests
Felucca's host suite runs with `-DDERELICT_SCENE=0` (Felucca's power-on state, which its fixtures assume). Its checks
of preset counts, palettes, the splash and the package identity are updated for DERELICT.
tests/derelict_art_test.c builds with DERELICT_SCENE=1. It draws the title and filler in the four palettes (PPMs in
build/derelict_art) and checks the filler's timing: it shows after 90 s idle, a press brings the page back, and
SCREEN OFF still darkens it. The golden renders only
gain entries for the new presets; no Felucca sound changed.

## Build
The JieLi toolchain only runs on Linux x86-64. [docker/Dockerfile](docker/Dockerfile) makes an image with the
toolchain and the three AC79 SDK files it needs (all downloaded from their public sources):

```
docker build -t mwave-fm1 docker
docker run --rm -v "$PWD":/work mwave-fm1 python3 tools/build.py      # build/derelict.fwsc
docker run --rm -v "$PWD":/work mwave-fm1 sh tests/run_tests.sh       # host tests
```

To install, see [Install](README.md#install). Back up your device first with
[tools/fm1_backup.py](tools/fm1_backup.py).

## Web installer
[enquel.github.io/derelict](https://enquel.github.io/derelict/) is Felucca's installer and editor with DERELICT's
name and package (branch `gh-pages`). [web/make_site.py](web/make_site.py) makes it from a build; it accepts only
FM-1_2049 packages with the Felucca loader:

```
python web/make_site.py build/derelict.fwsc 0.1 SITE_DIR      # then commit SITE_DIR to gh-pages
```

The device still answers the editor as `FELUCCA <version>`, so Felucca's editor and backups work unchanged.
