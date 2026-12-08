# Widgets: brainstorm v1

Mockups: `design/mockups/index.html` (open in a browser). Demo data from Barcelona.

## The pattern every widget follows

Each screen answers **one question**, in this order:

1. **Label** (24 px, muted): what this is and where. "Metro · Paral·lel".
2. **The answer** (160 px): one big number or time. "02 min", "16:30", "3200 m".
3. **Context** (40 px + 24 px): what the number refers to. "L3 Trinitat Nova".
4. **What comes next** (40 or 24 px): at most 2 to 4 rows.

Orange appears only when you must act now (leave, go to the meeting). Most screens have no orange in the content.

These are the same blocks the JSON widgets will use (`big-number`, `list`, `list-with-badge`, `text`, plus a map for native widgets), so a community widget looks like these.

## v1 widgets (in this order)

| Widget | Question | Big thing | Rows | Orange when | Press (enter) |
|---|---|---|---|---|---|
| Clock and weather (first, idle) | What time is it, what is it like outside? | Time | Now (pictogram 96 px) + next 3 hours (40 px); next alarm, muted | When the alarm rings (time in orange) | Set the alarm |
| Alarm (inside clock) | When do I wake up? | Alarm time; the field being edited is underlined in orange | Repeat, snooze, on/off | Ringing | Next field; turn changes value |
| Metro and bus | When is my next train? | Minutes to next departure | next departures for every line at the stop (API gives 2 per platform) | Leave now (under 2 to 3 min, configurable) | Other direction / lines at the stop |
| Planes overhead | What is that plane? | Altitude of the closest plane | 2 other planes + mini map | Never | Bigger map |
| Ships | What is arriving or leaving the port? | Time of next movement | Next 3 arrivals and departures; ship, type, operator, port, terminal | Never | Full list for today |
| My day | What is next today? | None: a list | 4 events, past ones muted | Event starts in under 5 min | Scroll the day |
| Quick settings (long press) | Change a setting | None | 4 settings + QR | Selected row | Change value |

### Data notes

- **Metro:** one stop per widget, chosen in settings (add the widget twice for two stops). TMB real-time APIs (iMetro, iBus) need a free developer account; their docs are behind login. To verify: delay fields, and whether service alerts are available.
- **Ships:** Port de Barcelona open data, free, no key, hourly, CC BY-SA 4.0. Has ship name, type, flag, operator, consignee, origin and destination port, ETA/ETD, terminal, length. No cargo, no photos, no live position. Photos: to research (for example Wikimedia Commons by IMO number). aisstream.io (live AIS) shuts down on 2026-12-31.

## Candidates (JSON widgets, for the AI widget kit)

| Widget | Big thing | Rows | Block |
|---|---|---|---|
| Bicing station | Bikes available | E-bikes, free docks | big-number |
| Air quality | AQI value | PM2.5, NO2 | big-number |
| Sun and moon | Sunset time | Sunrise, moon phase | big-number |
| Price ticker | Price | Change today, week | big-number + chart-line |
| GitHub stars | Stars | Forks, issues | big-number |
| Countdown | Days left | Date, name | big-number |
| Rodalies / FGC | Minutes to next train | Next departures | list-with-badge |
| Tides and waves | Wave height | Wind, water temperature | big-number |
| Quote of the day | None | The quote | text |
| Pixel art | A small pixel image, full screen | None | pixel-art (new block) |

**Pixel art (added 2026-12-08).** A picture made of big square pixels: drawn on the settings site, sent from a phone, or made by an AI assistant from a prompt ("a tram at night"). A good AI-authoring demo, since a pixel grid is plain data. To decide with the design system: grid size (e.g. 32 × 18 cells of 24 px), and the palette (the screen colours only, or a small extra palette as an exception to "one orange per view").

## What the mockups taught us

- **Three languages change layouts.** Spanish and English strings were longer than Catalan in two places and wrapped. Rule: test every widget in ca, es and en; rows never wrap; labels are written short.
- **The 160 px font can only show digits, colon, degree and minus.** So "3.200" cannot use a thousands separator, and words never go big.
- **Three sizes are enough.** No screen needed a fourth size.
- **One grid for every screen.** 12 columns over 800 px; the right column starts at column 8 (476 px); its first line hangs from the big number's cap top. Values that don't fit in three languages get shorter, not smaller ("22–07 h").
- **Align big numbers by their ink.** A "1" at 160 px starts 17 px right of its box. Big numbers are shifted by their first glyph's side bearing; gaps are baseline to cap top (32 px around the big number).
- **Line colours are official** (TMB API, `COLOR_LINIA`). L9 orange `#FB712B` is very close to our `signal` orange: decide how to handle it.

## Decided (2026-12-07)

1. Navigation indicator: vertical dots on the right, knob side.
2. Metro: one stop per widget, set in settings. No delays or incidents in v1: the TMB API has neither (tested). L9 keeps its official orange.
3. Planes: keep the mini map.
4. Ships: arrivals and departures, with as much ship detail as the port data gives.
5. Clock and weather: first widget and idle screen.
6. Weather: pictogram set (draft v1).

## Still open

- Use of the bottom strip (free since the dots moved to the side): incidents only, or more rows?
- Ship photos: is there a free, licensed source?
