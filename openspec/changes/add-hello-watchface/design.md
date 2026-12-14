# Design

## Context

See proposal.md for the reason of this change. The behavior is in `specs/watchface-display/spec.md`.

Steck copies its structure from night-watch (`/Users/jesse/www/night-watch`). Night-watch is a full watchface with a phone side, a static site and a Rust generator. Steck takes only the watchface build, the repository tooling and the OpenSpec setup.

On the developer machine, pebble-tool 5.0.40 and Pebble SDK 4.33.1 are active today. The newest releases are pebble-tool 5.4.0 and SDK 4.44.

## Goals / Non-Goals

**Goals:**

- A watchface that builds with `pebble build` for all four platforms with no warnings.
- Lint and tests that run with `npm run lint` and `npm test` from the root.
- A layout that later changes can extend without a rewrite.

**Non-Goals:**

- Phone-to-watch messages (`messageKeys`). The phone side only logs that it is ready.
- Battery, connection or weather data on the watch.
- A custom font. The watchface uses system fonts.

## Decisions

### D1. Use the newest toolchain

You upgrade pebble-tool with `uv tool upgrade pebble-tool` and the SDK with `pebble sdk install latest`. The README names the versions that the project uses: pebble-tool 5.4.0 and SDK 4.44.

The npm dev dependencies use the newest releases: `eslint` ^10.17.0, `@eslint/js` ^10.0.1 and `globals` ^17.15.0. The `engines.node` range stays the same as in night-watch, because ESLint 10 needs that range.

Alternatives considered:

- Keep SDK 4.33.1. Night-watch builds with it, but you asked for the newest versions.
- Pin exact npm versions. A caret range with a committed `package-lock.json` gives the same install result and lets `npm update` pick up fixes.

### D2. Keep `"sdkVersion": "3"` in `watchface/package.json`

This field names the format of the app project, not the SDK release. SDK 4.x builds projects with format `"3"`, and night-watch uses the same value.

Alternatives considered:

- Set it to `"4"`. The SDK does not know this project format, and the build fails.

### D3. Plain `wscript` without the dev and production switch

The `wscript` builds the C code for each platform and bundles the PebbleKit JS code, the same as night-watch. It leaves out the `write_config` step, because steck has no server URLs to choose between.

Alternatives considered:

- Copy the night-watch `wscript` unchanged. If `config.production.js` does not exist, that step fails. Steck then needs empty config files with no purpose.

### D4. Two text layers, placed with the unobstructed bounds

`main.c` makes one window with two `TextLayer` objects. The time layer uses a large system font (`FONT_KEY_LECO_42_NUMBERS`). The greeting layer uses `FONT_KEY_GOTHIC_24_BOLD`. Both layers are centered horizontally, and the pair is centered vertically.

The layout uses `layer_get_unobstructed_bounds`, so a timeline quick view does not cover the content. On round screens, the text stays near the center, where the screen is widest, so the round edge cuts nothing off.

Alternatives considered:

- Draw the text in a `LayerUpdateProc` with `graphics_draw_text`. That gives more control but needs more code than a hello world needs.
- Use different layouts for each platform with `PBL_IF_ROUND_ELSE`. Centered content fits all four screens, so one layout is enough for now.

### D5. Update once a minute

The watchface subscribes to `tick_timer_service` with `MINUTE_UNIT` and sets the time at start. It formats the time with `clock_is_24h_style()`, and uses `%H:%M` or `%I:%M` without the leading zero.

Alternatives considered:

- `SECOND_UNIT`. The face shows no seconds, so this only uses more battery.

### D6. A small phone side

`watchface/src/pkjs/index.js` registers a `ready` listener that logs one line. It is ES5 and CommonJS, as in night-watch, so the ESLint rules for PebbleKit JS apply from the start.

Alternatives considered:

- No phone side. The project then has no JS to lint or test, and a later change must add the build setup again.

### D7. A small ESLint config and one test

`eslint.config.js` keeps the night-watch blocks for PebbleKit JS (ES5), for the Node tests and for the config file itself. It leaves out the site blocks.

The phone side moves its log text into a small module, so `node --test` can test one function. Then `npm test` checks real code from the first commit.

Alternatives considered:

- A test that only checks `package.json`. That checks no code that runs on the phone.

### D8. OpenSpec configuration from night-watch

`openspec/config.yaml` gets a `context` for steck: the parts of the project, the four platforms, the tight watch memory and Conventional Commits. It also gets the night-watch `rules` for the proposal, design and tasks artifacts. It leaves out night-watch items that steck does not have, such as `docs/SETTINGS.md` and Dutch translations.

Alternatives considered:

- Copy the night-watch file unchanged. Its context names files and features that steck does not have, and that misleads later changes.

## Risks / Trade-offs

- [SDK 4.44 changes a font name or an API that night-watch uses] → The build for each platform shows the error. Use the name from the SDK 4.44 headers.
- [The emulator keeps an old build of another watchface] → Install with `pebble install --emulator <platform>` after each build and check the screenshot.
- [`globals` 17 renames an environment] → `npm run lint` fails on the config. Use the new name from the `globals` changelog.

## Findings

- SDK 4.44 builds all four platforms. The free heap is 64316 bytes on basalt and chalk, and 129744 bytes on emery and gabbro.
- The `#if PBL_API_EXISTS(...)` guards from night-watch give `-Wexpansion-to-defined` warnings with the GCC 14.2.1 of SDK 4.44. All four platforms have the unobstructed area APIs, so `main.c` calls them without guards.
- The GCC 14 linker warns that `pebble-app.elf` has a LOAD segment with RWX permissions. The SDK linker script makes this segment, not steck code. `wscript` adds `-Wl,--no-warn-rwx-segments`, so the build shows no warnings.
- `pebble emu-time-format` changes the format at once, but the face reads the format only at start and at each new minute. In the emulator, the time changed from `11:03` to `23:04` at the next minute after a switch to 24h. On a real watch, the user changes the format in a watch menu. If the user goes back to the face, the face starts again and shows the new format at once.
- Screenshots on basalt, chalk, emery and gabbro show the time and `Hello, world` complete and centered. The round edge of chalk and gabbro cuts nothing off.

## Rollout log
