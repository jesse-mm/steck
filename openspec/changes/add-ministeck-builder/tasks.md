# Tasks

## 1. Spike: the Pebble app webview

- [ ] 1.1 Make a test page with one `<input type="file" accept="image/*">` that draws the chosen photo on a canvas. The page writes a value to localStorage and has an interact.js drag and pinch. Host it on a temporary URL, and open it from a test build with `Pebble.openURL`.
- [ ] 1.2 Add a share button (`navigator.share`) and two copy buttons (`navigator.clipboard.writeText` and `document.execCommand('copy')`) to the test page. Open the page with a hash of 5 KB, and show the hash length on the page. Add a close button that sends a result of 7 KB with `pebblejs://close#`, and log the result length in the test build.
- [ ] 1.3 Open the test page from the Pebble app on Android and on iOS. Make sure that the photo picker opens and the canvas shows the photo. Make sure that the localStorage value is there after a close and a new open. Make sure that the drag and the pinch work. Record the result for each phone in the Findings section of `design.md`.
- [ ] 1.4 On both phones, record which of share, clipboard copy and `execCommand` copy work (design D19). Record the hash length that the page got and the result length that the phone side got.
- [ ] 1.5 On a phone where the file input or localStorage fails, stop here. Decide the next step with the user before group 6, because it changes the photo and template modes.
- [ ] 1.6 On a phone where the hash or the result arrives cut, stop here. Decide the next step with the user, because it changes the state in design D1.

## 2. Platforms and project setup

- [ ] 2.1 Set `targetPlatforms` to `["basalt", "emery"]` in `watchface/package.json` (design D14). Make sure that `npm run build:watch` builds only basalt and emery.
- [ ] 2.2 Change the platform lines in `openspec/config.yaml`, `AGENTS.md` and `README.md` to basalt and emery. Make sure that `grep -rn "chalk\|gabbro" openspec/config.yaml AGENTS.md README.md` finds nothing.
- [ ] 2.3 Add `pebble emu-app-config --emulator basalt` and `pebble emu-set-timeline-quick-view --emulator basalt on` to the command list in `AGENTS.md`, each with a short comment.
- [ ] 2.4 Add the message keys `PICTURE_LENGTH`, `CHUNK_INDEX`, `CHUNK_DATA`, `SETTINGS`, `CLOCK_FORMAT` and `TRANSFER_RESULT` to `watchface/package.json` (design D6). Make sure that `pebble build` passes.
- [ ] 2.5 Add `site/` with an empty page. Add a build script that bundles the page with esbuild into `dist/`. Add a `wrangler.jsonc` for static assets (design D1). Add `interactjs@1.10.29` and `fflate@0.8.4` as pinned dependencies (design D18, D19). Add the npm scripts `site`, `build:site`, `preview` and `deploy` as night-watch has them. Make sure that `npm run build:site` writes `dist/index.html`.
- [ ] 2.6 Add an ESLint block for `site/` (modern browser JS) next to the ES5 block for `watchface/src/pkjs`. Make sure that `npm run lint` passes.
- [ ] 2.7 Deploy the empty site with `npm run deploy`. Add `watchface/src/pkjs/config.js` with `PAGE_URL` set to the URL of the deployed site (design D1). Record the URL in the Rollout log of `design.md`.

## 3. Shared model modules

- [ ] 3.1 Add `watchface/src/pkjs/ministeck/pieces.js` with the 5 shapes and the 10 placements in a fixed order. Add a test for a valid piece and a valid picture (no overlap, inside the grid). Add tests for every placement, a 4-in-a-line group, an overlap and a piece outside the grid. Make sure that `npm test` passes.
- [ ] 3.2 Add `palette.js` with the Ministeck color table (code, letter, name, sRGB). Add the snap to the 64 Pebble colors and the merge of duplicates. Add a nearest color search in CIELAB (design D10, D13). Add tests: two colors that snap together give one entry with both codes, and the full palette has 64 colors.
- [ ] 3.3 Add a function that merges the least used color of a picture into its nearest color in that picture (design D4). Add a test: a picture with 64 colors comes back with 63 colors.
- [ ] 3.4 Add `codec.js` with the header, the piece stream encoder, the decoder and the 3584-byte limit (design D5). Add tests for a round trip, an empty picture, and a full emery picture at 3 px with 2000 pieces. Add tests for a picture over the limit and a picture with 64 colors.
- [ ] 3.5 Add decoder tests for damaged data: an unknown version, each invalid code, a color index of 0, a piece outside the grid and an early end. Make sure that the decoder refuses each one.
- [ ] 3.6 Add `tiler.js` with the seeded greedy tiler and the strip ratio (design D11). Add tests: the output is always a valid picture, each piece has one color, and the same input and seed give the same output.
- [ ] 3.7 Add `digits.js` with the glyph table and the layout rule (design D8). Add a test with the result table of D8 for all ten grids. Add tests for a quick view: fewer rows move the layout up, and too few rows keep the full-screen layout.
- [ ] 3.8 Add `locale.js` that reads the hour cycle and the leading zero from `Intl` with `timeStyle` and `formatToParts` (design D15). Add tests for `nl-NL` (`09:05`), `en-US` (`2:05` at 14:05) and `ja-JP` (`9:05`). Add tests for a runtime with no `Intl` and a runtime where `timeStyle` has no effect.
- [ ] 3.9 Add a function that formats a time from the clock format choice and the `CLOCK_FORMAT` byte, for the page preview (design D15). Add tests for the three choices, with a set byte and with no set byte.
- [ ] 3.10 Add `creation.js` that writes, reads and tests creation JSON, with the optional `guide` (design D16). Add tests for a round trip with and with no guide, an unknown version and an overlap. Add tests for a grid outside the allowed sizes, a color that is not a Pebble color and a name of 61 characters.
- [ ] 3.11 Add a function that places a creation on a grid of another size: centered, or with the largest cell size at which it fits (spec: Creation on a different grid). Add tests for the two spec cases.
- [ ] 3.12 Add `share.js` that writes and reads share links with fflate, with the version prefix and the size limits (design D19). Add tests for a round trip, a creation with a guide, a large creation, damaged data, an unknown version and data over each limit.
- [ ] 3.13 Run `npm run lint` and `npm test`. Make sure that both pass.

## 4. Watch side

- [ ] 4.1 Add `watchface/src/c/steck_core.c` with the piece stream decoder and the layout rule, with no include of `pebble.h` (design D23). Add a Node test that compiles the file with the host C compiler and a small test program. Make sure that the C results equal the results of `codec.js` and `digits.js` for the inputs in D23.
- [ ] 4.2 Add `scripts/gen-digits.mjs` that writes `watchface/src/c/digits_table.h` from `digits.js` (design D23). Add a Node test that makes the header again and compares it with the file in the repository.
- [ ] 4.3 Replace the two text layers in `watchface/src/c/main.c` with one canvas layer. The layer draws the decoded grid, the seams and the plate margin (design D7). Remove the greeting. Make sure that `pebble build` passes for basalt and emery.
- [ ] 4.4 Add the persist read at start: the length key 114, keys 100 to 113 and the settings key 115 (design D5). Decode into the RAM grid, and show the "no picture" state for length 0 or a picture that fails a test.
- [ ] 4.5 Add the AppMessage receive: the start message, the chunks into a RAM buffer, the repeat chunk rule and the 30-second timeout (design D6). Make sure that a start message stores the settings at once.
- [ ] 4.6 Add the commit: the picture tests, the decode into a second grid, the grid swap and the persist write in the safe order (design D6). Send `TRANSFER_RESULT` 1 or 0. Make sure that the screen shows a new picture without a restart, and that a refused picture keeps the old picture.
- [ ] 4.7 Make sure that a picture sent in the emulator is still there after `pebble emu-button click select` and `click back`.
- [ ] 4.8 Draw the time from `digits_table.h` with the layout rule on the rows in use, and the flat backing plate (design D8). Use the unobstructed bounds for the rows in use. Make sure that the digits on the watch match the page preview for the same cell size.
- [ ] 4.9 Add the tap service and the timer with the duration from the settings (design D9). Add the "always show time" setting and the "no picture" state. Make sure that `pebble emu-tap` shows the time for the set duration.
- [ ] 4.10 Format the time from the clock format choice and the `CLOCK_FORMAT` byte, with the fallback to `clock_is_24h_style()` (design D15). Make sure that a message with only `CLOCK_FORMAT` keeps the other settings. Make sure that a `nl-NL` format shows `09:05` and an `en-US` format shows `2:05` for 14:05, centered at the four-digit size.

## 5. Phone side

- [ ] 5.1 Add the `showConfiguration` handler. It opens the page with the state keys `p`, `v`, `s`, `pic` and `pending` in the URL hash (design D1). If the phone app gives no watch info, use `p=unknown`. Make sure that the page gets the watch platform.
- [ ] 5.2 Add a module for the chunked send: the start message, the chunks with ACK and 3 tries for each chunk, and the wait for `TRANSFER_RESULT` (design D6). Add Node tests for the chunk split, the try count and the three results: stored, refused and no answer. Make sure that `npm test` passes.
- [ ] 5.3 Add the `webviewclosed` handler. If the response is empty, do nothing. If the response is a result, save it as `steck.pending` and start the send. Make sure that a cancel keeps the old picture on the watch.
- [ ] 5.4 Add the store rules for `steck.pending` and `steck.sent`: stored moves pending to sent, and refused marks pending as refused (design D6). At each `ready` event, send a pending picture that is not refused again, one time. Add Node tests for these rules.
- [ ] 5.5 At each `ready` event, read the clock format with `locale.js`. If it differs from `steck.clockFormat`, send a message with only `CLOCK_FORMAT` (design D15). Make sure that a runtime with no `Intl` sends nothing and logs no error.

## 6. Settings page

- [ ] 6.1 Add the page shell: read the state keys, show the grid for the platform, and send or cancel through `return_to` or `pebblejs://close#` (design D1). Show the watch chooser for `p=unknown`, and no send button with no `p` key. Make sure that `pebble emu-app-config` gets the result in the emulator.
- [ ] 6.2 Add the state version rule: answer in the version that the page got, and show "Update the steck watchface" for an unknown version (design D20).
- [ ] 6.3 Show the encoded size and block a send above 3584 bytes or with 64 colors. Make sure that a picture over the limit shows the "too detailed" message.
- [ ] 6.4 Show "The last send did not reach the watch" for `pending=1`, with the send button still active (design D6).
- [ ] 6.5 Add the grid size control, the palette toggle and the plate color, with the edit rules of design D22. Make sure that a hand-built picture and a photo picture with hand edits both ask the user before a size change. Make sure that the palette toggle asks before it snaps colors.
- [ ] 6.6 Add the watch preview with the time in pieces from `digits.js`. Make sure that the preview matches an emulator screenshot for the same picture.
- [ ] 6.7 Make the grid element `gesturable` with interact.js, for pinch zoom and pan around the gesture center (design D18). Add a double tap to reset the zoom. Make sure on a phone that a pinch zooms around the fingers and a one-finger drag does not move the grid.
- [ ] 6.8 Add place mode with interact.js `draggable` pieces: the piece tray, color choice, drag from the tray, move of a placed piece, tap to turn and the remove tool. Show the Ministeck code and name of the selected color. Make sure that a release where the piece does not fit leaves the picture as it was.
- [ ] 6.9 Add the drop outline with the interact.js grid snap: snapped to the cells, the touch offset above the fingertip, no offset for a mouse, and the turn button during a drag (design D18). Show a fit with a solid line and no fit with a dashed line, each in its own color. Make sure on a phone that the outline stays visible above the finger and the drop lands on the outlined cells.
- [ ] 6.10 Add paint mode with brush, fill, eraser and tiling of the changed region only (design D12). Add split and join. Make sure that a join of 4 cells in a line is refused.
- [ ] 6.11 Add photo mode: choose, crop, average, nearest color, the merge to 63 colors and the tiler (design D4, D10). Store a reduced JPEG in localStorage. Set `source.edited` after a hand change. Make sure that a size change makes the picture again from the stored photo.
- [ ] 6.12 Add template mode: the guide under the grid, next to the grid or as color codes. Add the match count and the mark on a wrong piece. Keep the guide in the creation (design D16). Make sure that an incomplete picture can be sent, and that a saved template creation opens again with its guide.
- [ ] 6.13 Add the piece count for each shape and color. Make sure that the count changes after each add and remove.
- [ ] 6.14 Add undo and redo with a history of 50 steps (design D21). Make sure that undo takes back a fill, a drop, a cell size change and a palette snap. Make sure that a new action after an undo removes the redo steps.
- [ ] 6.15 Save the picture, mode and settings in localStorage after each change. With no saved work, start from `pic` and `s` of the state (design D1). Make sure that the page restores the work after a close and a new open.
- [ ] 6.16 Use the "Creation on a different grid" rule for saved work and for `pic` from another watch. Make sure that a basalt picture shows centered on the emery grid.
- [ ] 6.17 Add the time-on-screen duration control (1 to 10 seconds, default 3) and the clock format control (auto, 12-hour, 24-hour). Send both in the settings bytes, with the `CLOCK_FORMAT` byte from `locale.js` (design D6, D15). Make sure that the preview follows the locale and the choice.
- [ ] 6.18 Add the saved creations list: save as, open, rename, copy and delete, one localStorage key per creation (design D16). Give a copy a new id. Make sure that a quota error shows a message and keeps the current work open.
- [ ] 6.19 Add the starter catalog browser that loads `catalog/index.json` and opens a design as a picture or as a template (design D17). Make sure that a design opens centered on emery.
- [ ] 6.20 Add share on a saved creation: the share sheet, then clipboard copy, then the text field (design D19). Show the link length and the note about long links.
- [ ] 6.21 Add import: the "Import from link" field, and the preview page with steps in a normal browser (design D19). Give an import a new id. Make sure that a damaged link shows an error and that a name with HTML shows as plain text.
- [ ] 6.22 Run `npm run lint` and `npm test`. Make sure that both pass.

## 7. Starter catalog

- [ ] 7.1 Add `site/catalog/index.json` and the build step that copies `site/catalog/` into `dist/catalog/`. Make sure that `npm run build:site` writes `dist/catalog/index.json`.
- [ ] 7.2 Design an original penguin in the steck editor at a cell size that fits basalt, and save it as `site/catalog/penguin.json`. Do not trace a photo or a kit. Make sure that the penguin opens on basalt and emery.
- [ ] 7.3 Add a Node test that reads every file in `site/catalog/` and tests it with `creation.js`. The test also makes sure that each design fits the basalt grid. Make sure that `npm test` passes.
- [ ] 7.4 Add a short section to `README.md` on how to add a catalog design. Make sure that the steps in it work for a second test design, then remove the test design.

## 8. Integration on both platforms

- [ ] 8.1 For basalt and emery, run `pebble build && pebble install --emulator <platform> --logs`. Make sure that the first start shows an empty plate with the time always on.
- [ ] 8.2 For each platform, open the page with `pebble emu-app-config --emulator <platform>` and send a picture from a photo at 4 px and at 12 px. Run `pebble screenshot --emulator <platform> <platform>.png --no-open`. Make sure that the edges between pieces are visible and the time digits are complete and centered.
- [ ] 8.3 For each platform, set the duration to 5 seconds and run `pebble emu-tap`. Make sure that the time shows for 5 seconds and goes away. Turn on "always show time" and make sure that the time stays.
- [ ] 8.4 For each platform, run `pebble emu-set-timeline-quick-view --emulator <platform> on` with a picture at 4 px and at 12 px. Make sure that the time at 4 px is fully visible above the quick view. Make sure that the time at 12 px on basalt stays at its full-screen place.
- [ ] 8.5 In the emery emulator, send a picture with the basalt grid. Make sure that the watch keeps its old picture, and that the next page open shows the "did not reach the watch" notice.
- [ ] 8.6 On emery, send a detailed picture at 3 px. Measure the redraw time and the free heap at the commit on a device. Measure the free heap on basalt at 3 px too. Record all three in the Findings section of `design.md`.
- [ ] 8.7 Deploy the full site with `npm run deploy`, and record it in the Rollout log of `design.md`. Do this before the phone tasks that follow.
- [ ] 8.8 Open the settings page from a phone with the locale `nl-NL` and send. Make sure that the watch shows the hour with a leading zero.
- [ ] 8.9 On a phone with the locale `en-US`, choose 24-hour and send. Make sure that the watch shows 14:05 as `14:05`.
- [ ] 8.10 Turn off Bluetooth on the phone, send a picture, and open the page again. Make sure that the page shows the "did not reach the watch" notice. Turn on Bluetooth and start the watchface again. Make sure that the watch gets the picture.
- [ ] 8.11 Share a creation from one phone, and open the link on a second phone in the browser. Paste the link in the steck settings in the Pebble app. Make sure that the second watch shows the same picture.
- [ ] 8.12 Run `npm run lint` and `npm test` one more time. Make sure that both pass.

## Workflow follow-up

- Archive the change after review.
- After archive, link "Design and history: <archived design.md path>" under the Purpose of `openspec/specs/ministeck-model/spec.md` and `openspec/specs/ministeck-builder/spec.md`.
- After archive, add the same link as a second "Design and history" line under the Purpose of `openspec/specs/watchface-display/spec.md`.
