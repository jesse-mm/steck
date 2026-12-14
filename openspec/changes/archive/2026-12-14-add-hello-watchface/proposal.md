# Proposal

## Why

Steck has no app yet. The repository holds only a README and an empty OpenSpec setup. A minimal watchface that builds and runs on all target watches gives later changes a base to grow from.

The base copies the structure and tooling of night-watch (`/Users/jesse/www/night-watch`), so both projects work the same way.

## What Changes

- Add a Pebble watchface in `watchface/` that shows the current time and the text "Hello, world".
- The watchface runs on the four color platforms: basalt, chalk, emery and gabbro.
- Add the repository tooling from night-watch: root `package.json` with `lint`, `test` and `build:watch` scripts, ESLint 10 flat config, `.editorconfig`, `.gitignore` and `AGENTS.md`.
- Fill `openspec/config.yaml` with the steck context and the artifact rules from night-watch.
- Use the newest toolchain and dependency versions: Pebble SDK 4.44, pebble-tool 5.4.0, and the current releases of ESLint and its packages.

Non-goals: the watchface has no phone page for user choices (the Pebble `configurable` capability). It also has no phone-to-watch messages. The change adds no Cloudflare deploy, no store release flow and no Rust generator. If steck needs these parts, later changes can add them from night-watch.

## Capabilities

### New Capabilities

- `watchface-display`: what the watchface shows on the screen, how the time follows the watch's 12/24h setting, and how the content fits rectangular and round screens.

### Modified Capabilities

None.

## Impact

- New files: `package.json`, `package-lock.json`, `eslint.config.js`, `.editorconfig`, `.gitignore`, `AGENTS.md`, `watchface/package.json`, `watchface/wscript`, `watchface/src/c/main.c`, `watchface/src/pkjs/index.js`, `watchface/test/`.
- Changed files: `README.md`, `openspec/config.yaml`.
- Developer machine: pebble-tool goes from 5.0.40 to 5.4.0 and the active Pebble SDK goes from 4.33.1 to 4.44.
- New dev dependencies: `eslint`, `@eslint/js` and `globals`.
