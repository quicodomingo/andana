# Andana: Project Spec and Phases

> Handoff document for Claude Code. Product name: **Andana** (Catalan for a railway platform).
> Owner: Quico. Status: hardware ordered, brand and design system v1 done, no code yet.
> Last updated: 2026-12-07. Decisions and their reasons live in `docs/decisions.md`.
> **Design system (source of truth for brand, tokens, type, motion):** https://claude.ai/artifact/9cCv6t8gcb97i3jqVb9XxZ
> The name is written lowercase in all user-facing copy: **andana**.

---

## 1. What we are building

A small, configurable desk display, inspired by Dieter Rams, that rotates between "widgets": metro and bus departures, planes overhead, ships in the port, my day, weather. One rotary knob on the side controls everything. It is set up from a settings page served by the device itself.

**Four goals at once**

1. **An AI-designed hardware experiment.** Product idea, renders, case CAD, firmware and website are all made with AI tools (Claude, Claude Code, image models). The process is part of the product.
2. **Extensible with AI, no coding needed.** Anyone can create a new widget by describing it to an AI assistant, preview it in the browser and install it on their Andana. The widget format, docs and tools are designed for AI authoring first (see 5.4).
3. **Open source.** Anyone can build one. **No server dependency**: the device works without any backend run by us.
4. **Built in public.** A website documents progress (devlog, renders, widget gallery, build guide).

**Later (not v1):** sell pre-flashed and pre-built units.

**Non-goals for v1:** camera, battery operation, accounts or cloud sync, a custom PCB.

---

## 2. Design principles

Taken from Rams' "less, but better", applied to this object:

- **One control, used clearly.** The knob does everything. Touch is a fallback, never required.
- **Honest materials.** Matte printed plastic, not imitating metal. Dark glass screen face.
- **Unobtrusive.** No camera, no logo on the front, no glowing decoration. The device stays quiet until you look at it.
- **Colour means something.** Neutral body and UI, with one accent colour (orange) for the control and for "act now" states. Line colours only where they carry information (metro lines).
- **Readable from 2 m.** Large type, strict grid, high contrast.
- **As little design as possible.** Every element must justify itself, both on screen and on the case.

---

## 3. Hardware

### 3.1 Bill of materials

| # | Part | Source | Notes |
|---|---|---|---|
| 1 | Waveshare **ESP32-P4-WIFI6-Touch-LCD-7B**, standard version (no camera) | Amazon.es (ASIN B0FSXGK4TG), €70.99 | 7" IPS, 1024×600, GT911 capacitive touch, ESP32-P4 + ESP32-C6 (Wi-Fi 6 / BT 5 via ESP-Hosted over SDIO), 32 MB PSRAM, 32 MB flash |
| 2 | **M5Stack Unit Encoder (U135)** | BerryBase | I2C rotary encoder with push button + 2× SK6812 RGB LEDs. I2C address 0x40. Includes HY2.0-4P (Grove) cable. 32 × 24 × 25.4 mm |
| 3 | Dupont jumper wire pack (M-M, M-F, F-F) | Amazon / BerryBase | Backup if the Grove cable doesn't mate with the board's PH2.0 port |
| 4 | 5V 2A USB-C charger + USB-C cable | Any | Device is always plugged in |
| 5 | Filament: matte off-white (body), **Prusament Prusa Orange** (knob) | Prusa / any | PLA or PETG. Print a swatch and tune `signal` to it on the real screen |
| 6 | M3 heat-set inserts + M3 screws, rubber feet, optional steel weight | Any | For the case, later |

The case is printed at Quico's university once the board is measured.

### 3.2 Board facts we rely on

- **Connectors** (from Waveshare wiki): I2C on a PH2.0 4-pin terminal; UART, CAN and RS485 on PH2.0 4-pin terminals; a PH2.0 12-pin GPIO terminal exposing 17 free GPIOs plus power rails; PH2.0 speaker header; MX1.25 battery connector; RTC battery holder.
- **Software support:** official BSP in the Espressif component registry: `waveshare/esp32_p4_wifi6_touch_lcd_7b`.
- **Package contents** (from listing photo): 2× USB cables, small speaker, 3 sets of connector cables (likely PH2.0). Verify on arrival.
- **Dimensions:** Waveshare publishes only dimension drawings as images, no numbers. **We measure the real board** (outline, thickness, mounting holes, connector positions) before any CAD.

### 3.3 Known gotchas (from a verified buyer review, Nov 2026)

- The **ESP32-C6 factory firmware is too old** for recent `esp_hosted`: local network works, DNS and internet don't. Fix: update the C6 firmware (about 40 s). Andana will do this automatically (see 5.3).
- The **panel is mounted upside down**: image comes out rotated 180°. The controller's rotation command doesn't work in video mode. **Preferred fix: mount the whole board rotated 180° inside the case**, so no rotation is needed at all (see 3.4 and 5.6). Fallback: rotate with the PPA.
- **OTA:** download the full image to RAM before writing flash, otherwise the SDIO link to the C6 drops.
- Opening the USB console can **reset the board** (DTR/RTS). Backlight is **active-low**.
- **Back up the 32 MB factory flash** with esptool before the first write.

### 3.4 Open hardware risks (test on day one)

- **Physical rotation:** confirm that mounting the board rotated 180° gives a correct image with no software rotation. Then touch must be flipped (trivial in software or GT911 config). Check where USB-C and the I2C port end up, since the case must give access to them.
- **Encoder voltage:** the M5Stack unit is specified at 5V; the board's I2C port likely supplies 3.3V. If it doesn't work, power the unit from the 5V rail on the 12-pin GPIO terminal and keep SDA/SCL on the I2C port (check level compatibility).
- **Cable mating:** Grove (HY2.0) vs PH2.0. Both are 2.0 mm pitch but may not mate cleanly; jumper wires are the fallback. Check pin order before powering.

---

## 4. Interaction model

The knob is on the **right side** of the case, like a radio tuning knob. Turning the knob changes widget; the content swaps in a single frame. **Position indicator: a vertical column of dots in the right margin, on the knob side**, matching the knob's up and down movement. Current widget dot in `signal` orange (it sits next to the orange knob and is the screen's one constant orange touch), others in `line`. Turning "down" means next; to be confirmed with the real knob.

| Gesture | Action |
|---|---|
| Turn | Previous / next widget; content swaps instantly |
| Press | Enter the widget (change station, scroll list, zoom map). Press again to go back |
| Long press | Quick settings: brightness, night mode, language, about (IP address + QR code to settings) |
| Touch | Optional fallback for everything above |

- **Rotation:** widgets can auto-rotate on a timer (configurable per widget) or stay put. Turning the knob pauses auto-rotation for a while.
- **Knob LEDs:** a soft glow used sparingly (e.g. pulse when a train is about to leave). Off by default.
- **Night mode:** dim or off on a schedule.
- **Alarm clock:** part of the clock widget. The next alarm shows muted under the date. Press the knob on the clock to set it (turn changes the field, press moves to the next: hour, minute, repeat, snooze, on/off). Several alarms, days and sounds are managed on the settings site. When it rings: the screen wakes (backlight ramps up over the minute before), the time shows in orange, knob LEDs pulse, sound plays through the included speaker. Press stops it, turn snoozes (10 min by default). Rings even in night mode.
- **Physical confirmation:** sensitive actions started from a phone (installing a widget, factory reset) are confirmed by pressing the knob on the device.

---

## 5. Software architecture

### 5.1 Principles

- **No server.** The device fetches all data directly and renders everything locally.
- **Open source first:** clear structure, documented widget format, easy to build and flash.
- **Use the official BSP and LVGL.** Don't hand-roll drivers.
- **Languages from day one:** Catalan, Spanish and English, in the device UI, settings site, widget format and website.
- Claude Code: **check current docs (Context7) before writing code against ESP-IDF, LVGL, esp_hosted or any API.** Don't assume versions or function signatures.

### 5.2 Stack

- **Framework:** ESP-IDF (current stable) + LVGL, using the Waveshare BSP. Prefer ESP-IDF over Arduino.
- **Display:** 1024×600. No software rotation if the physical mount works (3.4).
- **Input:** encoder over I2C (polling or interrupt), mapped to an LVGL input device.
- **Storage:** NVS for settings and secrets; a flash file system partition (e.g. LittleFS) for installed widgets.
- **Networking:** Wi-Fi via ESP-Hosted (C6). HTTPS client; WebSocket client only if a future source needs streaming.

### 5.3 Setup flow

1. **Flash from the website** (`andana.quicodomingo.com`) with ESP Web Tools. Chrome or Edge on a computer, one click, nothing to install.
2. **Wi-Fi.** Preferred: the flasher page asks for Wi-Fi credentials right after flashing, over USB (Improv protocol; verify in docs). Fallback: the device creates an `Andana-setup` access point with a captive portal. The **screen shows a QR code** to join it, then a second QR code to open the setup page.
3. **First-run wizard** on the phone at `andana.local`: language, location, which widgets to show. Widgets that need API keys can be added later.
4. **Day to day:** settings always at `andana.local`. Long press on the knob shows the IP address and a QR code to the settings site. OTA updates from GitHub Releases, started from the settings site.
5. **C6 firmware:** bundled inside the Andana firmware and updated automatically on first boot, so users never deal with it (feasibility checked in Phase 2).
6. **Pre-built units (later):** ship flashed, so setup starts at step 2.

### 5.4 Widget platform (built for AI authoring)

The core idea: anyone can make a widget by describing it to an AI assistant. Everything below exists to make that work.

**Principles**

1. **Widgets are data, not code.** One JSON file describes where data comes from and how it is laid out. AI writes JSON against a schema reliably, and a community widget can't run code on the device, only fetch the domains it declares.
2. **A tight vocabulary that always looks right.** Widgets are built from a small set of Andana blocks (big number, list, list row with badge, line chart, text, rows and columns) styled by the design system. Authors choose blocks, not fonts or colours, so every widget looks like Andana.
3. **A little logic, not a language.** A fixed set of formatters and conditions: minutes until, round, units, take first N, highlight if under X. Full scripting only if this proves too limiting (post v1).
4. **Secrets never live in the widget file.** A widget declares "I need a key called `tmb_key`"; the user enters it on the settings site.
5. **Translatable.** Labels can be given in ca, es and en.
6. **Preview without a device.** A web simulator renders a widget at 1024×600 with live data. Short term an HTML renderer using the design tokens; long term the real LVGL renderer compiled to WebAssembly, so the preview is pixel exact.

Draft example (format to be refined):

```json
{
  "id": "bicing-station",
  "name": { "ca": "Bicing", "es": "Bicing", "en": "Bicing" },
  "source": { "url": "https://api.example.com/stations/{station}", "refresh_s": 60 },
  "params": { "station": { "type": "string" } },
  "secrets": [],
  "map": { "bikes": "$.data.bikes", "docks": "$.data.docks" },
  "layout": "big-number"
}
```

**Native widgets (C++).** For rich widgets (maps, live streams, custom drawing). Contributed via pull request, shipped in firmware releases. Interface to be refined in Phase 3:

```cpp
struct Widget {
  virtual const char* id() = 0;
  virtual void create(lv_obj_t* parent) = 0;   // build UI
  virtual void update() = 0;                    // refresh data (called on schedule)
  virtual bool on_press() { return false; }     // enter / interact
  virtual bool on_turn(int delta) { return false; } // used when "entered"
  virtual void destroy() = 0;
};
```

**The AI widget kit (public, on the website and in `/widgets`)**

- **For people:** "Make your first widget in 10 minutes": describe it to Claude (or any assistant), paste the result in the simulator, adjust, install.
- **For AI:** `llms.txt`, an Andana widget skill / prompt pack, the JSON Schema, design rules (one accent, readable at 2 m, max rows), about 10 example widgets, and a checklist (find an API, check licence and rate limits, write, validate).
- **Validator:** checks schema, design rules and declared domains. Runs in the simulator and in CI.

**Installing widgets**

- **Gallery on the website:** each widget has a live simulator preview, its declared domains and keys, and the **prompt that created it** (part of the "made with AI" story). Gallery index is static files on GitHub, no server.
- **"Install on my Andana" button:** opens `http://andana.local/install?url=<widget-url>` in a new tab (a plain navigation, which browsers allow from an HTTPS page). The device downloads the widget itself, the settings page shows what it will access, and **the device screen asks to press the knob to confirm**.
- **Also:** paste or upload a file, or install from any URL (Gist, shared link).
- **Contributing:** pull request with the widget file. CI validates it, renders a screenshot with the simulator, and the gallery updates automatically.

### 5.5 Widgets

Verify every endpoint, licence and rate limit before implementing. Users bring their own API keys where required.

**v1 (native widgets)**

| Widget | Source (to verify) | Notes |
|---|---|---|
| **Clock and weather** | Weather API (e.g. Open-Meteo) | **First widget** and idle screen. Weather pictogram set (draft in `design/mockups/pictograms.js`). Includes the **alarm clock** (see section 4) |
| **Metro and bus** | TMB API, base `https://api.tmb.cat/v1/`, free developer key (`app_id`, `app_key`). Tested 2026-12-07 during service: `transit/linies/metro` (official colours `COLOR_LINIA`, `COLOR_TEXT_LINIA`), `transit/linies/metro/<n>/estacions` (station codes per line, e.g. Paral·lel L3 = 323, L2 = 210), `itransit/metro/estacions?estacions=323,210` (real time, several stations in one call). Per platform (`codi_via`) and direction (`id_sentit`): `desti_trajecte` and the **next 2 trains** in `propers_trens[].temps_arribada` (absolute time, ms). Minutes = `temps_arribada` minus the response `timestamp` (avoids clock drift). **No delay field, no occupancy, no alerts API.** Probe: `tools/tmb_probe.py` | The user sets their stop in settings; add the widget twice for two stops. Next departure big, then the next ones, line colour badges. No delays and no incident strip in v1 (no data) |
| **Planes overhead** | ADS-B feeds (e.g. adsb.lol, OpenSky) | Aircraft near a location: airline, route, altitude; mini map |
| **Ships** | **Port de Barcelona open data** (no key, CC BY-SA 4.0, hourly): datasets "Arrivals and departures scheduled for today" (incl. ferries) and "Arrivals planned for the next 7 days". Fields: ship name, IMO, type, flag, operator (`NAVIERA`), consignee, origin and destination port, ETA, ETD, terminal, berth, length, beam, draught. No cargo, no photos, no live position | Arrivals and departures: next movement big, then the next three. Credit "Data: Port de Barcelona" in the About screen and website (licence). aisstream.io was dropped: it shuts down on 2026-12-31 |
| **My day** | iCal URL(s) + weather API (e.g. Open-Meteo) | Timeline of today plus current weather. Recurring events (RRULE) are the hard part |

**Brainstorm (candidates, mostly JSON widgets, good AI-authoring demos)**

- Bicing station availability
- Air quality
- Sunrise and sunset, moon phase
- Price ticker
- GitHub repo stars
- Countdown to a date
- Rodalies or FGC trains (if their APIs allow)
- Tides or waves at the beach
- Quote of the day
- **Pixel art** (planned, Phase 5): a small image of big square pixels, drawn on the settings site or made by an AI assistant. Needs a new `pixel-art` block; grid size and palette to be decided with the design system

Demo and mockup data uses real Barcelona places and lines.

### 5.6 Performance (to solve during Phase 2 and 3)

The flat Rams style is cheap to draw. The known risks:

| Risk | Plan |
|---|---|
| Changing widgets | Largely solved by the design system: content swaps in one frame and only a small indicator animates, so the full screen is redrawn once per change, not every frame. Still use full-screen double buffers in PSRAM with the PPA draw unit (recommended by LVGL docs) for the one-frame swap |
| 180° rotation | Avoid entirely by mounting the board rotated (3.4). Fallback: PPA rotation |
| Full-screen fades or transparency | Avoid. Slide or cut instead |
| Fonts | Pre-converted bitmap fonts at fixed sizes, subset to the glyphs we need (see 6) |
| Network blocking the UI | Networking on one core, LVGL on the other. Widgets render from a cache, never from the network directly |
| Maps | Simple vector shapes, redraw only when data changes, static coastline pre-rendered |

**Rule:** in Phase 2 run the LVGL benchmark, the boot sequence and a test widget swap (with a small animated indicator) between two realistic screens. Target: any animation looks smooth (30 fps or more) and the swap shows no tearing.

---

## 6. UI design system (screen)

**Source of truth: the andana design system** (https://claude.ai/artifact/9cCv6t8gcb97i3jqVb9XxZ). Summary of what firmware and mockups must follow:

- **Canvas:** 1024 × 600 px, landscape. Side margins `screen-margin` 112 px, top margin 72 px, 8 px base unit.
- **Themes:** `Screen` (device, dark charcoal `#1C1C1B`, not black) and `Paper` (website and print, light).
- **Typeface:** Hanken Grotesk (SIL OFL). On the device: **one weight (500), three sizes** as bitmap fonts:
  - `device-s` 24 px: labels, captions
  - `device-m` 40 px: rows, destinations, times
  - `device-l` 160 px: the big number, digits and a few symbols only
- **Glyphs:** à è é í ï ò ó ú ü ç ñ, middle dot (l·l), ¡ ¿ €. Check every glyph when generating fonts.
- **Tabular digits:** checked 2026-12-07: Hanken Grotesk's default digits are already tabular (all 0 to 9 have the same width), so no modified font is needed.
- **Optical alignment:** big numbers align by their visible left edge, not their glyph box. Shift each by its first glyph's left side bearing (from the font data; "1" at 160 px has about 17 px). Smaller sizes need no correction (2 to 3 px).
- **Grid:** 12 columns across the 800 px content area (52 px columns, 16 px gutters). Two-column screens split 7 + 5: the right column always starts at column 8 (476 px from the margin). The first line of the right column hangs from the cap top of the big number.
- **Icons align optically too:** shift by the empty space inside the icon box (for example the 96 px sun, 10 px).
- **Vertical rhythm:** gaps are measured from a line's baseline to the cap top of the next line: 32 px around the big number. In the 144 px line box of `device-l`, the digits' ink sits 16 px from the top and bottom.
- **Colour:** neutral UI; `signal` orange (`#F26A2E` on screen) **once per view**: the needle or the one number to act on. Metro line badges use official TMB colours.
- **Strokes:** 2 px minimum, square ends. No gradients, shadows, blur or transparency.
- **Navigation indicator:** vertical dots in the right margin (knob side), 12 px, 20 px apart, centred vertically; the current one in `signal` orange. Replaces the scale and needle proposed in the design system (the dot takes the needle's role as the constant orange).
- **Motion:** content swaps in one frame; only small elements (such as an indicator) animate. Boot sequence about 5 s (see the Boot component).
- **Languages:** every string in ca, es, en.
- **Tokens:** exported to `/design/tokens.json` when we start the mockups, shared by the device, the simulator and the website.

**Open (with the interface work):** widget layouts, widget pictograms, vector wordmark, how stops land on ticks for any number of widgets (41 ticks divide evenly for 2, 3, 5, 6, 9, 11 widgets, not for 4, 7, 8 or 10).

---

## 7. Case design

### 7.1 Chosen direction

**Low wide wedge, knob on the right side.** Reference: `docs/mockup.png` (screen content in the mockup is placeholder).

- Front: 7" screen behind dark glass, flush with the housing, with a **chin**: a thicker bottom border, as in the mockup.
- Side: orange knob (Prusament Prusa Orange), large and easy to grip, on the right side, as in the mockup.
- Top: rectangular field of fine perforations (doubles as ventilation).
- Body: matte off-white, precise consistent radii, slim profile with a slightly steep screen angle.
- Board mounted rotated 180° inside the case (pending test, 3.4).
- Approximate front size: 19 × 11.5 cm (board is about 18 × 10.5 cm, to be measured).
- Base: rubber feet + internal weight so turning and pressing the knob doesn't move it.
- Back: USB-C access, screws hidden underneath.

### 7.2 Method

1. Measure the real board and encoder (outline, thickness, holes, connectors, cable exits).
2. **Parametric CAD as code** with **build123d** (Python). All key dimensions as parameters at the top of the file.
3. Split for FDM printing: front shell, back cover, knob, internal brackets. Heat-set inserts for screws.
4. Export STL and STEP. Print at the university, hold it, adjust. Expect 2 or 3 iterations.
5. Final renders from the CAD (Blender or similar), optionally restyled with AI for photography.

---

## 8. Website

**URL:** `andana.quicodomingo.com`. **Stack:** Astro with Markdown posts, on **GitHub Pages** (HTTPS, which the web flasher needs; custom subdomain via CNAME).

**Design:** same system as the device UI. The site should feel like the object. Available in ca, es and en.

**Pages**

- Home: what it is, current status, hero render
- Devlog: dated posts. One per milestone at minimum: what was done, what AI did vs what Quico did, problems, photos
- Widget gallery: live previews, install buttons, the prompts that made them
- Widget simulator and the AI widget kit (5.4)
- Parts list: what to buy, with links
- 3D files: STL/STEP downloads and print settings
- Build and hardware setup guide: assembly with photos
- Flasher (ESP Web Tools)
- GitHub link

Widget mockups are HTML at 1024×600, embedded on the site and used as the pixel reference for LVGL.

---

## 9. Plan

Four tracks run in parallel. Phase numbers below are the order inside each track.

| Track | Now | Next | Later |
|---|---|---|---|
| **A. Brand and design** | Brand and design system v1: done | Tokens, more device mockups, widget brainstorm | Widget prototypes (HTML, demo data) |
| **B. Hardware** | Parts ordered | Bring-up, rotation test, benchmark, measure | Case CAD and prints |
| **C. Website** | | Website v1 | Gallery, simulator, parts list, 3D files, build guide, flasher |
| **D. Firmware and platform** | | Core shell | Widgets, setup, widget runtime, install, OTA, release |

### Phase 0: Repository and docs
- Monorepo:
  ```
  /firmware      ESP-IDF project
  /widgets       JSON widget definitions, schema, examples, AI kit
  /hardware      parts list, wiring, case CAD (build123d), STL/STEP exports
  /design        screen mockups (HTML), renders, design tokens
  /site          website (Astro, GitHub Pages)
  /tools         widget simulator, validator, font scripts
  /docs          this spec, decisions log, hardware notes
  CLAUDE.md      project rules for Claude Code
  ```
- One monorepo: github.com/quicodomingo/andana.
- Licence: MIT for code, CC BY-SA 4.0 for hardware, design and docs.
- **Done when:** repo exists with structure, CLAUDE.md, this spec and `docs/decisions.md`.

### Phase 1: Brand, design and website v1 (now, while hardware ships)
- Brand and design system v1: done (see section 6). Export tokens to `/design/tokens.json`.
- More device mockups (knob on the side, chin).
- Brainstorm widgets; build HTML prototypes at 1024×600 with demo data: metro departures, planes, ships, my day, clock/weather, quick settings.
- Website v1: home, devlog with first post ("Designing a hardware product with AI: the idea"), widget gallery with the mockups.
- **Done when:** site is live with at least one post and the 5 widget mockups.

### Phase 2: Hardware bring-up (when parts arrive)
- Back up factory flash. Update C6 firmware (and check that it can be automated). Run BSP demo.
- **Test physical rotation** (board mounted 180°), touch, Wi-Fi with internet (DNS works).
- **Run the LVGL benchmark, the boot sequence and a widget swap test** (5.6).
- Test the included speaker (alarm sound, volume at night).
- Connect encoder; confirm I2C at 0x40, rotation and press events, direction mapping on the side; resolve 3.3V/5V.
- Measure board and encoder for CAD; photograph connector positions.
- **Done when:** a test app shows a value that changes with the knob, over Wi-Fi with internet working, with measured fps. Results in `/docs/hardware.md`.

### Phase 3: Firmware core
- LVGL shell: widget carousel, knob navigation, press to enter, long press for quick settings, status strip, ca/es/en.
- Setup: Improv and captive portal with QR codes, first-run wizard, settings in NVS.
- First real widget: TMB departures.
- **Done when:** device boots, joins Wi-Fi, shows live TMB departures, and knob navigation works between at least two screens.

### Phase 4: v1 widgets
- Planes, ships, my day, clock/weather as native widgets, matching the HTML mockups.
- Night mode and brightness.
- **Done when:** all five widgets run reliably for 24 h without a crash or memory leak.

### Phase 5: Widget platform
- Settings site served by the device (`andana.local`): widgets, order, timing, location, keys, calendars, language.
- JSON widget runtime with the initial blocks; schema and validator; 3 example JSON widgets from the brainstorm.
- **Pixel art widget:** a `pixel-art` block and a simple pixel editor on the settings site; images can also come from an AI prompt.
- Simulator (HTML first), AI widget kit, gallery with "Install on my Andana" and knob confirmation.
- OTA updates from GitHub Releases.
- **Done when:** someone creates a widget with an AI assistant, previews it in the simulator and installs it from the gallery without reflashing.

### Phase 6: Case
- build123d model around measured dimensions; print iteration 1 at the university; adjust; iteration 2 or 3.
- Final renders and photos for the site.
- **Done when:** the device sits in a printed case that doesn't move when the knob is used, and the STL files are in the repo.

### Phase 7: Open-source release
- README, build guide, parts list, print settings, widget authoring guide (AI kit, JSON and C++), contribution guide.
- Flasher page on the website.
- Launch devlog post.
- **Done when:** someone else could build one from the docs alone.

---

## 10. Open decisions

| Decision | Status |
|---|---|
| Full 1024×600 vs masked 2:1 area | Open, decide with mockups |
| Widget layout format: our own blocks in JSON vs LVGL's XML format | Open, decide before Phase 5. Default: our own blocks |
| Light sensor or mmWave presence sensor | After v1 |
| Selling pre-built units (pricing, CE marking) | After v1 |

---

## 11. Working rules for Claude Code

See `CLAUDE.md`.
