# andana

**An open-source desk display. Designed with AI. Build your own.**

*Andana* is Catalan for railway platform. A small display inspired by Dieter Rams that shows one thing at a time: the next metro, the planes overhead, the ships in the port, your day, the weather. One orange knob controls everything. No servers, no accounts: the device fetches its own data.

Anyone can add new widgets by describing them to an AI assistant. No coding needed.

> Status: early. Hardware is on its way; design and docs come first. Follow the devlog at andana.quicodomingo.com (coming soon).

## What's in this repository

| Folder | What |
|---|---|
| `firmware/` | ESP-IDF + LVGL firmware for the ESP32-P4 board |
| `widgets/` | Widget format, examples and the AI widget kit |
| `hardware/` | Parts list, wiring, case CAD (build123d) and STL/STEP files |
| `design/` | Screen mockups, renders, design tokens |
| `site/` | The website (Astro, GitHub Pages) |
| `tools/` | Widget simulator, validator, font scripts |
| `docs/` | Project spec, decisions log, hardware notes |

## How it's made

Product idea, case, firmware, website and design system are made with AI tools (Claude, Claude Code, image models), directed by a person. The devlog says which parts AI made and which decisions a person took.

## Licences

- Code (`firmware/`, `widgets/`, `site/`, `tools/`): MIT, see `LICENSE`
- Hardware, design and docs (`hardware/`, `design/`, `docs/`): CC BY-SA 4.0, see the `LICENSE` in each folder
- Font: Hanken Grotesk, SIL Open Font License 1.1
