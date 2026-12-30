# FREITAKT

[![License: GPL-3.0-only](https://img.shields.io/badge/license-GPL--3.0--only-blue.svg)](LICENSE)

**FREITAKT** turns the **M-VAVE FM-1** pocket synth into a groovebox you can *play*, built around the Elektron
Model:Cycles workflow:

- **Scenes A/B with a crossfader**: store two sounds of the whole groove and morph between them with one knob.
- **Parameter slides**: a step's locks glide into the next step; notes and pitch glide too, on every machine.
- **Parameter and machine locks**: any knob, or a different machine, on any step.
- **Free polymeter**: every track its own length, FIT divisions (5:4, 7:8 …) and a Master Length up to 1024 steps.
- **CHORD machine**, per-step **note length**, live **Arp / Retrig**, 4 patterns × 8 variations with chains.
- A minimal orange UI with big full-screen popups.

![FREITAKT screens: splash, BPM, sound page, tracks, note, ARP, presets, project, envelope, pitch](docs/img/screens.png)

> FREITAKT is a fork of **[Hortator](https://github.com/DeadActive/hortator)** by DEADACTIVE,
> which is built on **[Felucca](https://github.com/hugelton/Felucca)** by Leo Kuroshita (Hügelton Instruments).
> The sound engine, the loader, the update path and the recovery tools are theirs; FREITAKT reworks the
> sequencer and the interface. All credit for the base goes to the original authors.
> The original Hortator README is kept in [docs/HORTATOR_README.md](docs/HORTATOR_README.md).

## Releases

| | Version | What it is |
|---|---|---|
| **Pre-release** | [1.2.0 beta](https://github.com/StripedBear/freitakt/releases/tag/v1.2.0-beta) | USB audio on macOS, the chosen bank stays on every page (issue #4). Not yet tested on the FM-1 by the author |
| **Stable** | [1.1.0](https://github.com/StripedBear/freitakt/releases/tag/v1.1.0) | the tested release, recommended |

The beta is for those who need the Mac fix now. If something breaks, install 1.1.0 again the same way and
please [open an issue](https://github.com/StripedBear/freitakt/issues). All releases:
[github.com/StripedBear/freitakt/releases](https://github.com/StripedBear/freitakt/releases).

## What is different from Hortator

| | Hortator | FREITAKT |
|---|---|---|
| Tracks | 8 | 6 |
| Machines | 45 | same + **CHORD** (4-voice chords, one chord at a time) |
| Grids, RESON, SLICER, sample LAYER, Song mode, USB Audio 10 ch | yes | removed |
| LFOs per track | 2 | 1 |
| Polymeter | per-track length | + **FIT** divisions (5:4, 7:8 …) and **Master Length** (up to 1024 steps) |
| Parameter Lock | yes | yes, on any screen with SEL unlit |
| Machine Lock | no | **yes** (hold a step and turn MODEL) |
| Scenes | no | **A/B + crossfader** (FX + OCT+ / FX + REC, FX + ALGORITHM) |
| Parameter slide | no | **yes** (hold a step, KNOB 3): locks, notes and pitch glide to the next step |
| Step note | only from keys | **NOTE** knob with names (C#4) + separate **PITCH** |
| Note length | only ACID's TIE steps | **NLEN** (Model:Cycles' LEN): 1…64 steps or INF, per track and per step lock, ACID / SAMPL (SUS) / CHORD; live recording keeps the held length |
| Arp / Retrig | no | **OFF / RTRG / ARP1 / ARP2** per track and step, live on the keys |
| Patterns | 16 rows | 4 patterns × 8 variations, Elektron-style chain (A1 B3 A2) |
| Copy / paste | TOOLS screen | button combos (track, pattern, step range) |
| Step LEDs | partial | Model:Cycles style: trigs, blinking locks, running playhead |
| UI | many pages, graphs | big lists, knob popup, carousels, ORANGE theme, boot splash |
| MIDI | in, clock, learn | + **MIDI OUT** of the sequencer, **MIDI keyboard** mode, **.mid export** in the web editor |

FREITAKT cannot read projects saved by the 8-track Hortator (different format).

## Install

1. Charge the FM-1 and use a data USB cable.
2. Download the latest release (`FREITAKT-installer.html`, the `.fwsc` package and the manual).
3. Open `FREITAKT-installer.html` in Chrome or Edge, connect the FM-1, click **Install**, allow MIDI access.
   Do not unplug the cable until it says Done.

> [!WARNING]
> **Going back to the official firmware: use V15 from The Firmware Hub, NOT V16 from m-vave.com.**
> M-VAVE's site now only offers **V16**, and V16 **cannot** be installed over FREITAKT with M-UPGRADE:
> the update stops before writing anything (timeout, error 258) and the FM-1 looks "not recognized".
> Nothing is erased. Go back like this:
> 1. Open <https://thefirmwarehub.com/#official> in Chrome or Edge.
> 2. Press **Back to official V15** (M-VAVE's own V15, unchanged).
> 3. From V15 you can then update to V16 with M-UPGRADE, or install FREITAKT again.
>
> If the FM-1 does not respond, hold **SEQ** while powering on (SAFE START) and use the same page.
> A direct way back to V16 is not supported yet.

Full recovery steps (also for a crashed device): [docs/RECOVERY.md](docs/RECOVERY.md).

## Manual

The user manual (English and Russian, with screenshots) is attached to every release.
To build it from source: `sh tests/run_tests.sh` (makes the screenshots), then
`python3 tools/make_manual_html.py --lang en` → `build/FREITAKT_manual_EN.html`.
The chapter sources are in [docs/manual](docs/manual).

## Roadmap

Planned for the next update (after Christmas):

- [x] USB audio on macOS: the FM-1 is now an audio input on a Mac (in the 1.2.0 beta, confirmed by a tester)
- [x] The chosen bank (OCT- / OCT+) stays on every page, so locks on steps 17-64 land where you chose (in the 1.2.0 beta, issue #4)
- [ ] Test the 1.2.0 beta on the device and release it as stable
- [ ] Bluetooth build: test on the device and release it
- [ ] Trig conditions A/B (2/2, 4/4, 8/8...) are reset by the master length (MLEN) and may never fire
- [ ] Manual: KNOB 3 on a held step is SLIDE, not ACCENT (accent is OCT+ and the step)

## Build

See [BUILDING.md](BUILDING.md) (JieLi toolchain, `./build.sh`, host tests in `tests/`).

## Disclaimer

This is unofficial firmware. It is not made or supported by M-VAVE, DEADACTIVE or Hügelton Instruments.
You install it at your own risk; the software comes with **no warranty** (see GPL-3.0, sections 15–16).

## License

Code: **GPL-3.0-only**, see [LICENSE](LICENSE) and [LICENSING.md](LICENSING.md).
Copyright (C) 2026 Leo Kuroshita (@kurogedelic), Hügelton Instruments; Hortator changes (C) 2026 DEADACTIVE;
FREITAKT changes (C) 2026 StripedBear. Asset and third-party terms: [LICENSING.md](LICENSING.md), [LICENSES/](LICENSES).
