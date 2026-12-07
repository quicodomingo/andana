// Copies the device screens and renders from /design into public/, so /design stays the single source.
// Runs before dev and build. The copies are git-ignored.
import { cpSync, rmSync, mkdirSync } from 'node:fs';
import { fileURLToPath } from 'node:url';

const root = fileURLToPath(new URL('../../', import.meta.url));
const pub = fileURLToPath(new URL('../public/', import.meta.url));

for (const [from, to] of [['design/mockups', 'mockups'], ['design/renders', 'renders']]) {
  rmSync(pub + to, { recursive: true, force: true });
  mkdirSync(pub + to, { recursive: true });
  cpSync(root + from, pub + to, { recursive: true, filter: (p) => !p.endsWith('.md') });
}
console.log('synced design/mockups and design/renders into public/');
