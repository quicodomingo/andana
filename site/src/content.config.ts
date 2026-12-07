import { defineCollection } from 'astro:content';
import { glob } from 'astro/loaders';
import { z } from 'astro/zod';

// Devlog: src/content/log/<lang>/<number>.md
const log = defineCollection({
  loader: glob({ base: './src/content/log', pattern: '**/*.md' }),
  schema: z.object({
    num: z.string(),
    title: z.string(),
    date: z.coerce.date(),
    phase: z.string(),
    summary: z.string(),
    ai: z.string(),
    human: z.string(),
    files: z.string().optional(),
  }),
});

// The decisions log is read straight from the repo's docs/decisions.md.
const decisions = defineCollection({
  loader: glob({ base: '../docs', pattern: 'decisions.md' }),
});

export const collections = { log, decisions };
