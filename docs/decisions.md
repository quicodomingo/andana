# Decisions log

Short log of decisions and why. Newest first. Format: date, decision, reason.

## 2026-12-08

- **Overlays for quick settings and the alarm.** Full screens on top of the widgets, without navigation dots, that take the knob until they close (long press, or 20 s without input). Quick settings: brightness, night mode (off or from 21, 22, 23 or 00 h to 07 h), language, about, and a real QR code to `http://andana.local`. In lists, turn moves, press changes a row (its value is underlined in orange instead of the bar), press again to finish.
- **Alarm set:** hour, minute (1 min steps), repeat (Mon–Fri, every day, once), snooze (5 to 30 min), on/off; press after the last field saves, long press cancels. **Alarm ringing:** time in orange, today's weather, press stops, turn snoozes; stops by itself after 10 min.
- **Boot sequence as in the design system** (about 3.5 s), with the wordmark as a fourth bitmap font holding only "a", "n" and "d" at 104 px.
- **The en dash (–) is in the device fonts** for ranges like "Mon–Fri" and "22–07 h". Em dashes stay out.
- **Pixel art widget added to the roadmap (Phase 5).** A picture of big square pixels, drawn on the settings site or made by an AI assistant: a fun, visual demo of AI-made widgets. Grid size and palette still to decide with the design system.
- **Metro: long destinations end with "…"** in the right column (e.g. "Zona Univer…"). Accepted as is.
- **Firmware starts in a desktop simulator before the board arrives.** Same LVGL screen code in a 1024×600 SDL window on the Mac, with live data; only `sim/` (window, knob, HTTPS) is replaced on the device. The UI is done by the time the board arrives (24 Dec) and Phase 2 only checks the hardware.
- **LVGL 9.6.0, pinned.** Latest stable. If the Waveshare BSP needs an older 9.x, the code keeps the version differences in one helper (`theme::visible`).
- **Firmware in C++17 with cJSON.** C++ matches the native widget interface in the spec; cJSON ships with ESP-IDF, so the data code is the same on both.
- **Knob in the simulator:** mouse wheel or arrow keys turn, Enter or the wheel button press, hold 0.6 s for a long press. Read from SDL events directly, not through LVGL groups, so the device's I2C encoder plugs in behind the same `platform::knob_poll()`.
- **Device fonts generated with lv_font_conv 1.5.3** from Hanken Grotesk 500 (Fontsource Latin file, SIL OFL), 4 bpp, compressed: 24 and 40 px with Latin-1 plus ’ “ ” • − €; 160 px with digits, colon, degree and minus only.
- **Weather pictograms drawn by Chrome from `design/mockups/pictograms.js`** at 40 and 96 px and stored as alpha bitmaps, recoloured to `text` on screen. One drawing for mockups and device; no scaling.
- **Text is placed by baseline and ink**, following the design system: every label sits on the 32 px grid and its first glyph's ink, not its box, touches the margin (`theme::Text`).
- **Network on its own thread.** Widgets fetch on their own interval (weather 15 min, metro 30 s) and the screen reads the last good data. Metro minutes count down every second using the server's clock, and the last departures stay on screen through a short network failure.
- **Weather from Open-Meteo** (no key, CC BY 4.0). Credit goes in the About screen.

## 2026-12-07

- **Board ordered: Waveshare ESP32-P4-WIFI6-Touch-LCD-7B, arriving 2026-12-24.** Considered the 5" 720×1280 version and rejected it: portrait-native panel (needs 90° software rotation), smaller to read from a distance, all designs are 1024×600, and a third-party seller.
- **Website analytics: Cloudflare Web Analytics.** Cookie-free and without personal data, so no cookie banner is needed.
- **Repo made public and website live at https://andana.quicodomingo.com** (GitHub Pages, deployed by Actions on every push that touches the site). All commits use quicodomingo@gmail.com; history rewritten once to replace the work email before going public.
- **Website page dots, a wink to the device.** Vertical dots fixed in the right margin of the home page, one per section, the current one orange (same rule as the device). Hover shows the section name, click jumps to it. Hidden on phones (no right margin).
- **Website menu is sticky and anchor links scroll smoothly** (off when the visitor asks for reduced motion). Sections land just below the menu.
- **Website responsive before deploying.** Two breakpoints: tablet (up to 1080 px) stacks the blocks with the headline first; phone (up to 720 px) uses 20 px margins, 36 px display type, a sideways-scrolling section menu, the device screen above its list, the parts table as small cards and no date column on the status board.
- **Website: pictures come first** (section 01, right after the hero), because people want to see the object. Every render opens full screen in a lightbox (arrows, Esc, click outside to close).
- **Website built with Astro 7 in `/site`.** One catch-all route makes every page in every language (ca `/`, es `/es/`, en `/en/`, localized paths: diari/diario/log, decisions/decisiones). Device screens and renders are copied from `/design` at build time, so `/design` stays the single source. Font self-hosted (Fontsource), no Google Fonts. The decisions page renders this file as is, in English, with a note in each language. Deploy workflow is manual until the repo is public.
- **"Ginys" is the Catalan word for widgets** on the site and in the UI (es "widgets", en "widgets").
- **Website device demo: no mouse wheel.** It auto-plays (6 s) and you click a widget name; the page must scroll normally. **New block "Qualsevol pot fer un giny"**: four steps, an example prompt and a draft widget file, and three facts (safe, keys stay home, shareable).
- **Website: "Tot és obert" section** states that everything is open (firmware, widgets, hardware, design, docs) and how anyone makes widgets with AI in three steps. One orange element per block, always meaning "current" or "act now". The website's device demo slides vertically and auto-plays (6 s, pauses on hover); the device itself still swaps in one frame.
- **Website: Catalan first** (then Spanish and English), **voice "we"** (Quico and AI), with AI's and Quico's parts credited concretely in every post. **The decisions log is a public page.** Mockups and renders for now; Quico adds real photos as the build happens.
- **Website direction: a 1960s Braun product leaflet or Vitsœ catalogue crossed with an engineer's notebook.** Paper theme, spec table, status board, numbered log entries, live device mockups; no landing-page patterns.
- **L9 keeps its official orange** (`#FB712B`), even though it is close to `signal`: a line badge is information people recognise.
- **No incident strip and no delays on the metro widget in v1.** Tested the TMB real-time API: it gives destination and the next 2 trains per platform, but no delay field and there is no alerts API. The delay style can come back for sources that have delays (Rodalies, buses).
- **The current widget's dot is orange.** Every screen keeps one constant orange touch, next to the orange knob, taking the role the needle had in the design system. Content still only turns orange to say "act now".
- **Alarm clock lives in the clock widget**, not in quick settings: quick settings are for the device, the alarm belongs to time. Press on the clock to set it; full alarm management on the settings site. Ringing screen: time in orange, press to stop, turn to snooze.
- **Screen grid: 12 columns, two-column screens split 7 + 5 at 476 px, right column hangs from the big number's cap top.** Removes the ad hoc column positions (380, 500, 520 px) found in the review.
- **Big numbers align by their visible edge (optical alignment), and spacing is measured baseline to cap top.** The "1" at 160 px has 17 px of empty space on its left, which made times look indented. Measured, not guessed.
- **No modified font needed for tabular digits.** Hanken Grotesk digits are tabular by default (measured).
- **Ships use Port de Barcelona open data, not AIS.** aisstream.io shuts down on 2026-12-31 and no longer issues keys. The port data is free, keyless, hourly and richer (operator, origin, destination, terminal). Trade-off: no live positions or map for ships in v1.
- **Ships widget shows arrivals and departures.** Cargo and photos are not in the data; photos could come later from another source (to research).
- **Metro: one stop per widget, set in settings;** add the widget twice for two stops. Show delays and service incidents if the TMB API provides them (to verify after registering).
- **Planes keep the mini map.**
- **Clock and weather is the first widget** and the idle screen.
- **Weather pictogram set:** one stroke, square ends, 48 grid, two sizes (96 and 40 px). Draft v1 in the mockups.
- **Navigation indicator: vertical dots on the right side.** Preferred over the scale after comparing mockups; vertical matches the up and down turn of the side knob, and it sits next to the knob. The bottom strip is free for content.
- **Case shape follows `docs/mockup.png`**: screen leaning back, low wedge, large knob low on the right side. Later AI renders that drift from it (taller, upright box) are not the reference.
- **Navigation indicator not decided.** The scale and needle from the design system is a proposal, not adopted. Supersedes the "navigation" line below.
- **One monorepo: github.com/quicodomingo/andana** with `firmware`, `widgets`, `hardware`, `design`, `site`, `tools`, `docs`. Firmware, widget format, simulator and site change together; one place for issues, releases and AI agents. Widget gallery may move to its own repo later if community PRs grow.
- **Licence files:** MIT at the root; CC BY-SA 4.0 in `hardware/`, `design/`, `docs/`.
- **Design system v1 adopted** (https://claude.ai/artifact/9cCv6t8gcb97i3jqVb9XxZ). It is the source of truth for brand, tokens, type and motion.
- **Name written lowercase: andana.** From the brand book.
- **Typeface: Hanken Grotesk (SIL OFL).** Device: one weight (500), three bitmap sizes (24, 40, 160 px).
- **Knob filament: Prusament Prusa Orange.** Buyable anywhere; `signal` tuned to a printed swatch.
- **Navigation: horizontal scale with an orange needle; content swaps in one frame, only the needle moves.** Replaces the earlier vertical slide idea. Keeps the side knob as a radio tuning knob, and per frame only a small strip is redrawn, which solves most of the performance risk.
- **Website hosted on GitHub Pages.** The code lives on GitHub; free HTTPS for the web flasher.

## 2026-12-06

- **Name: Andana.** Catalan for a railway platform; fits a device built around departures.
- **Knob on the right side, not on top.** Easier to understand, and its movement maps naturally to the screen. Consequence: the main on-screen movement is vertical (like a mouse wheel).
- **Case front with a chin** (thicker bottom border), as in `docs/mockup.png`.
- **No software rotation: mount the board rotated 180° in the case.** Avoids rotating every frame. To be confirmed on the real hardware (Phase 2); fallback is PPA rotation.
- **UI languages: Catalan, Spanish and English from the start.** Affects font glyphs, widget format, settings site and website.
- **Fonts as pre-converted bitmaps at fixed sizes.** Performance. So the design system uses only 2 or 3 sizes and 1 or 2 weights.
- **Website: Astro, on GitHub Pages or Netlify, at `andana.quicodomingo.com`.** Static, cheap, HTTPS for the web flasher. Host still to choose.
- **Licences: MIT for code, CC BY-SA for case files and docs.**
- **Widgets are designed for AI authoring.** Core product idea: people extend Andana without coding. Declarative JSON, schema, validator, browser simulator, AI kit.
- **Widget install via gallery button + knob confirmation on the device.** No server needed, and a physical press keeps installs safe.
- **Setup: web flasher with Improv Wi-Fi, captive portal with QR codes as fallback, automatic C6 firmware update.** Users never touch the C6 problem.
- **Pre-built units may be sold later.** Not v1.
- **Case printed at the university** after measuring the real board.
