# site

The andana website: andana.quicodomingo.com. Astro, static, deployed to GitHub Pages.

- Catalan at `/`, Spanish at `/es/`, English at `/en/`. All copy lives in `src/i18n.ts`.
- Devlog: `src/content/log/<lang>/<number>.md`. Add one file per language.
- Decisions page: reads `docs/decisions.md` directly.
- Device screens and renders are copied from `/design` by `scripts/sync.mjs` before dev and build. Never edit the copies in `public/`.
- Design direction and the original HTML mockup: `design/site/`.

```
cd site
npm install
npm run dev      # http://localhost:4321
npm run build    # output in dist/
```

Deploy: `.github/workflows/deploy-site.yml` (manual until the repo is public).
