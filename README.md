# Pati: a free riser VST3 with a cat on an XY pad

Drag a point, and a sleepy cat wakes up, grabs it with both paws and pulls your track into the drop.

![Pati in action](docs/pati.svg)

**[Download for Windows and macOS](../../releases/latest)**

Two plugins in one download:

- **Pati** (instrument) generates risers from noise and detuned saws.
- **Pati FX** (effect) sweeps a resonant filter over your track and layers a riser on top.

## Features

- **XY pad:** left to right is pitch and filter, bottom to top is intensity. Every move can be recorded as automation.
- **RISE:** one-click risers from 1/2 to 32 bars, locked to the host tempo. MIDI notes trigger it too, and set the key.
- **Set A / B:** choose where the rise starts and ends. Swap them for a downlifter.
- **Texture, Pulse, Space, Curve:** noise to synth blend, a gate that speeds up from 1/4 to 1/32, reverb, and the shape of the rise.

## Install

**Windows (64-bit):** run `Pati_Setup_Windows.exe`. It suggests `C:\Program Files\Common Files\VST3`, or pick your own folder. The setup is not code signed, so if SmartScreen appears choose More info, then Run anyway.

**macOS 11+ (Apple Silicon and Intel):** open `Pati_Setup_Mac.dmg` and run Pati Setup. It suggests `/Library/Audio/Plug-Ins/VST3`; to pick your own folder, click the location on the Installation Type page. The setup is not notarized by Apple, so if macOS blocks it, open System Settings, Privacy & Security, and choose Open Anyway.

If you picked your own folder, add it to the VST3 paths in your DAW.

Restart your DAW or rescan plugins afterwards. Prefer to copy files yourself? Use the zip files on the same page.

## Record the pad

- **Cubase:** turn on W (write) on the track, press Play and move the pad. Keep R on for playback.
- **Ableton Live:** enable Automation Arm, arm the track, press Record and move the pad.
- **Reaper:** set the track's automation mode to Touch or Latch, press Play and move the pad.

## Build from source

```
git clone --recursive https://github.com/DISTRHO/DPF
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

## Türkçe

Doğucan Ali Aslantürk tarafından yapılan Pati, XY pad'in üstünde uyuyan bir kediyle çalınan ücretsiz bir riser plugin'i. Kurulum ve kontroller için [Windows](KURULUM_WINDOWS.txt) ve [Mac](KURULUM_MAC.txt) notlarına bak.

## License

Copyright (c) 2026 Doğucan Ali Aslantürk (W3RDD). [MIT with Commons Clause](LICENSE):

- Use it for free, including in music, games and films you get paid for.
- Modify it and share your version for free.
- Do not sell the plugin, or a product that is substantially this plugin.

Built with [DPF](https://github.com/DISTRHO/DPF) (ISC). Typeface: Barlow Condensed (SIL OFL 1.1). Their license texts are in [licenses](licenses).
