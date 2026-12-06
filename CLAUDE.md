# Andana

A Rams-inspired desk display (ESP32-P4, 7" screen, one side knob) that shows widgets: transit departures, planes, ships, my day, weather. Open source, no server, built with AI, extensible with AI-made widgets.

- Spec: `docs/desk-display-spec.md`
- Decisions: `docs/decisions.md`
- Design system (brand, tokens, type, motion): https://claude.ai/artifact/9cCv6t8gcb97i3jqVb9XxZ. Read its `project/README.md` and `project/tokens.json` before any UI, mockup or website work.
- The name is always lowercase in user-facing copy: **andana**.

## How to answer Quico

- Be short and synthetic. Summarize, use plain language, avoid jargon or explain it in one line.
- End with clear directions: **what Quico needs to test or do**, as a short checklist.
- Ask only when a decision is really Quico's to make.

## Working rules

- Read the spec and `docs/decisions.md` before a task. Ask which phase it belongs to if unclear.
- Show a short plan before multi-file changes.
- Check current docs (Context7 or official docs) for ESP-IDF, LVGL, the Waveshare BSP, esp_hosted, build123d, Astro and every data API before writing code. Never guess an API.
- Keep `/firmware`, `/widgets`, `/design`, `/site` separate; say so before editing across them.
- Never commit API keys. Use a `secrets.example` pattern.
- Never delete files without explicit confirmation. Back up before reorganising.
- Log every meaningful decision in `docs/decisions.md` (date, decision, reason).
- Never invent brand values; take them from the design system. If something is missing there, ask.
- Everything user-facing in Catalan, Spanish and English.

## Git

- Commit only when asked.
- **No AI co-author lines** (no `Co-Authored-By`, no "Generated with Claude Code") in commits or pull requests.

## Copy style

- No em dashes.
