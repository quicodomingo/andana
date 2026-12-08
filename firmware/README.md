# firmware

The andana device software: ESP-IDF + LVGL 9.6 for the Waveshare ESP32-P4-WIFI6-Touch-LCD-7B.

Until the board arrives it runs as a **simulator** on a computer: the same screen code, in a 1024 × 600 window, with live data.

## Run the simulator (macOS)

```sh
brew install cmake sdl2          # once
cd firmware
cmake -B build                   # once; downloads LVGL and cJSON
cmake --build build -j
./build/andana-sim
```

| Device | Simulator |
|---|---|
| Turn the knob | Mouse wheel, or arrow keys |
| Press the knob | Enter, Space or the wheel button |
| Long press (quick settings) | Hold Enter for 0.6 s |
| Language | `L` (ca, es, en) |
| Ring the alarm now | `A` |

Metro times need TMB keys in the `secrets` file at the repo root (see `secrets.example`). Weather needs no key.

On the clock, press to set the alarm. It starts with the boot sequence (about 3.5 s).

Screenshots of every widget and overlay in every language: `./build/andana-sim --shot <folder>` (BMP files).

## Layout

| Folder | What |
|---|---|
| `src/` | Shared by the simulator and the device: shell, theme, widgets |
| `src/theme.*` | Design system values and helpers: text placed by baseline, ink on the margins |
| `src/shell.*` | Widget carousel, navigation dots, network thread |
| `src/widgets/` | Native widgets: `clock.cpp` (clock and weather), `metro.cpp` |
| `src/overlays/` | Full screens that take the knob: quick settings, alarm set, alarm ringing |
| `src/rows.*` | Settings rows with the orange selection bar and edit underline |
| `src/platform.h` | What the UI needs from the machine: knob, HTTPS, secrets |
| `src/fonts/`, `src/pictos/` | Generated: do not edit by hand |
| `sim/` | Simulator only: SDL window, libcurl, `lv_conf.h` |
| `fonts/` | Hanken Grotesk (SIL OFL) and `make_fonts.sh` |
| `tools/make_pictos.py` | Weather pictograms from `design/mockups/pictograms.js` (needs Chrome) |

## Data sources

- Metro: TMB API (`itransit/metro/estacions`), user's own key.
- Weather: [Open-Meteo](https://open-meteo.com), no key, CC BY 4.0 (credit in the About screen).
