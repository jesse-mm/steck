# Tasks

## 1. Toolchain

- [x] 1.1 Upgrade pebble-tool with `uv tool upgrade pebble-tool`. Make sure that `pebble --version` shows v5.4.0.
- [x] 1.2 Install the newest SDK with `pebble sdk install latest`. Make sure that `pebble sdk list` shows 4.44 as active.

## 2. Repository tooling

- [x] 2.1 Fill `openspec/config.yaml` as design D8 describes. Make sure that `openspec list --json` shows a root with no errors.
- [x] 2.2 Add `.editorconfig` and `.gitignore` from night-watch. Remove the lines for the site, generator, catalog and wrangler. Make sure that `git status` does not show `node_modules/`.
- [x] 2.3 Add the root `package.json` with the scripts `lint`, `lint:fix`, `test` and `build:watch`. Use the dev dependencies from design D1.
- [x] 2.4 Run `npm install`. Make sure that `package-lock.json` exists.
- [x] 2.5 Add `eslint.config.js` as design D7 describes. Make sure that `npm run lint` passes.

## 3. Watchface

- [x] 3.1 Add `watchface/package.json` with `displayName` "Steck", `"sdkVersion": "3"` and `"watchface": true`. List the four target platforms.
- [x] 3.2 Make a new UUID with `uuidgen` and put it in `watchface/package.json`. Make sure that it differs from the night-watch UUID.
- [x] 3.3 Add `watchface/wscript` without the `write_config` step (design D3). Make sure that `pebble build` in `watchface/` shows no warnings.
- [x] 3.4 Add `watchface/src/c/main.c` as designs D4 and D5 describe. Make sure that `pebble build` builds all four platforms.
- [x] 3.5 Add `watchface/src/pkjs/index.js` and its small module (design D6). Add a test in `watchface/test/`.
- [x] 3.6 Run `npm run lint` and `npm test`. Make sure that both pass.

## 4. Emulator check on all platforms

- [x] 4.1 For basalt, chalk, emery and gabbro, run `pebble install --emulator <platform> --logs`.
- [x] 4.2 For each platform, run `pebble screenshot --emulator <platform> <platform>.png --no-open`. Make sure that the time and `Hello, world` are complete and centered.
- [x] 4.3 On one platform, wait for a new minute. Make sure that the time changes. Record the result in the Findings section of `design.md`.
- [x] 4.4 On one platform, run `pebble emu-time-format --format 12h`. Make sure that the time changes to the 12-hour format.
- [x] 4.5 On the same platform, run `pebble emu-time-format --format 24h`. Make sure that the time changes to the 24-hour format.

## 5. Documentation

- [x] 5.1 Add `AGENTS.md` with the emulator commands from night-watch. Remove the notes about the local servers. Make sure that each command runs as written.
- [x] 5.2 Update `README.md` with a description of steck and the toolchain versions. Add the commands to build, lint and test.
- [x] 5.3 Make sure that each command in `README.md` runs as written.
- [x] 5.4 Run `npm run lint` and `npm test` one more time. Make sure that both pass.

## Workflow follow-up

- Archive the change after review.
- After archive, link "Design and history: <archived design.md path>" under the Purpose of `openspec/specs/watchface-display/spec.md`.
