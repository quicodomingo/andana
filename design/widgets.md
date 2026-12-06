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

## v1 widgets

| Widget | Question | Big thing | Rows | Orange when | Press (enter) |
|---|---|---|---|---|---|
| Metro and bus | When is my next train? | Minutes to next departure | 2 more departures | Leave now (under 2 to 3 min, configurable) | Switch stop or direction |
| Planes overhead | What is that plane? | Altitude of the closest plane | 2 other planes | Never | Bigger map |
| Ships | What is arriving at the port? | Time of next arrival | 3 next arrivals | Never (maybe a ship entering now) | List of ships in port |
| My day | What is next today? | None: a list | 4 events, past ones muted | Event starts in under 5 min | Scroll the day |
| Clock and weather | What time is it, what is it like outside? | Time | Next 3 hours | Never (maybe rain soon) | Week forecast |
| Quick settings (long press) | Change a setting | None | 4 settings + QR | Selected row | Change value |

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

## What the mockups taught us

- **Three languages change layouts.** Spanish and English strings were longer than Catalan in two places and wrapped. Rule: test every widget in ca, es and en; rows never wrap; labels are written short.
- **The 160 px font can only show digits, colon, degree and minus.** So "3.200" cannot use a thousands separator, and words never go big.
- **Three sizes are enough.** No screen needed a fourth size.
- **Line colours are approximate.** Get TMB's official values before the firmware.

## Open questions for Quico

1. ~~Navigation indicator~~: decided 2026-12-07, vertical dots on the right (knob side). Next: use the freed bottom 120 px.
2. **Metro:** one stop per widget, or several stops in one (turn when "entered")?
3. **Planes:** is the mini map worth it, or is text enough? The map is the heaviest thing to draw.
4. **Ships:** arrivals timetable (as now) or "ships in the port right now"?
5. **Clock and weather:** is this the idle screen that shows when no widget is chosen, or just another widget?
6. **Weather icons:** none (as now) or a small pictogram set?
