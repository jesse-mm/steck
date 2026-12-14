# steck

Steck is a Pebble watchface. It shows the time and the text "Hello, world" on
four color watches: basalt (144x168), chalk (180x180, round), emery (200x228)
and gabbro (260x260, round).

## Requirements

- Node.js 20.19, 22.13 or 24 and newer.
- pebble-tool 5.4.0. To upgrade it, run `uv tool upgrade pebble-tool`.
- Pebble SDK 4.44. To install it, run `pebble sdk install latest`.

## Commands

Run these commands from the repository root:

```sh
npm install          # dev dependencies (ESLint)
npm run lint         # ESLint on the phone code and the tests
npm test             # Node tests in watchface/test
npm run build:watch  # pebble build for all four platforms
```

To run the watchface in the emulator, see [AGENTS.md](AGENTS.md).

## Layout

- `watchface/src/c/`: the watch side (C).
- `watchface/src/pkjs/`: the phone side (PebbleKit JS, ES5).
- `watchface/test/`: Node tests for the phone side.
- `openspec/`: specs and planned changes.
