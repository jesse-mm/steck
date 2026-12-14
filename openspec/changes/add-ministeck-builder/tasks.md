# Tasks

## 1. Spike: photo upload in the Pebble app

- [ ] 1.1 Make a test page with one `<input type="file" accept="image/*">` that draws the chosen photo on a canvas and writes a value to localStorage. Host it on a temporary URL, and open it from a test build with `Pebble.openURL`.
- [ ] 1.2 Open the test page from the Pebble app on Android and on iOS. Make sure that the photo picker opens, the canvas shows the photo, and the localStorage value is there after a close and a new open. Also add an interact.js drag and pinch to the test page, and make sure that both work in the webview. Record the result for each phone in the Findings section of `design.md`.
- [ ] 1.3 On a phone where the file input or localStorage fails, stop here. Decide the next step with the user before group 6, because it changes the photo and template modes.

## 2. Platforms and project setup

- [ ] 2.1 Set `targetPlatforms` to `["basalt", "emery"]` in `watchface/package.json` (design D14). Make sure that `npm run build:watch` builds only basalt and emery.
- [ ] 2.2 Change the platform lines in `openspec/config.yaml`, `AGENTS.md` and `README.md` to basalt and emery. Make sure that `grep -rn "chalk\|gabbro" openspec/config.yaml AGENTS.md README.md` finds nothing.
- [ ] 2.3 Add the message keys `PICTURE_LENGTH`, `CHUNK_INDEX`, `CHUNK_DATA` and `SETTINGS` to `watchface/package.json` (design D6). Make sure that `pebble build` passes.
- [ ] 2.4 Add `site/` with an empty page. Add a build script that bundles the page with esbuild into `dist/`. Add a `wrangler.jsonc` for static assets (design D1). Add `interactjs@1.10.29` and `fflate@0.8.4` as pinned dependencies (design D18, D19). Add the npm scripts `site`, `build:site`, `preview` and `deploy` as night-watch has them. Make sure that `npm run build:site` writes `dist/index.html`.
- [ ] 2.5 Add an ESLint block for `site/` (modern browser JS) next to the ES5 block for `watchface/src/pkjs`. Make sure that `npm run lint` passes.

## 3. Shared model modules

- [ ] 3.1 Add `watchface/src/pkjs/ministeck/pieces.js` with the 5 shapes and the 10 placements. Add a check for a valid piece and a valid picture (no overlap, inside the grid). Add tests for every placement, a 4-in-a-line group, an overlap and a piece outside the grid. Make sure that `npm test` passes.
- [ ] 3.2 Add `palette.js` with the Ministeck color table (code, letter, name, sRGB). Add the snap to the 64 Pebble colors and the merge of duplicates. Add a nearest color search in CIELAB (design D10, D13). Add tests: two colors that snap together give one entry, and the full palette has 64 colors.
- [ ] 3.3 Add `codec.js` with the cell grid, the header, the PackBits encoding and the 3584-byte limit (design D4, D5). Add tests for a round trip, an empty cell against a single in the plate color, a 63-color picture and a picture over the limit.
- [ ] 3.4 Add `tiler.js` with the seeded greedy tiler and the strip ratio (design D11). Add tests: the output is always a valid picture, each piece has one color, and the same input and seed give the same output.
- [ ] 3.5 Add `digits.js` with the glyph table and the layout rule (design D8). Add tests that check the scale and the one-row or two-row layout for every cell size on basalt and emery. Include the spec cases: basalt at 4 px gives one row at scale 2, and basalt at 12 px gives two rows at scale 1.
- [ ] 3.6 Add `locale.js` that reads the hour cycle and the leading zero from `Intl` and packs them into the settings byte (design D15). Add tests for `nl-NL` (`09:05`), `en-US` (`2:05` at 14:05) and `ja-JP` (`9:05`), and for a runtime with no `Intl`.
- [ ] 3.7 Add `creation.js` that writes, reads and checks creation JSON (design D16). Add tests for a round trip, an unknown version and an overlap. Make sure that `npm test` passes.
- [ ] 3.8 Add a function that places a creation on a grid of another size: centered, or with the largest cell size at which it fits (spec: Creation on a different grid). Add tests for the two spec cases.
- [ ] 3.9 Add `share.js` that writes and reads share links with fflate, with the version prefix and the size limits (design D19). Add tests for a round trip, a large creation, damaged data, an unknown version and data over each limit.
- [ ] 3.10 Run `npm run lint` and `npm test`. Make sure that both pass.

## 4. Watch side

- [ ] 4.1 Replace the two text layers in `watchface/src/c/main.c` with one canvas layer. The layer draws the decoded grid, the seams and the plate margin (design D7). Remove the greeting. Make sure that `pebble build` passes for basalt and emery.
- [ ] 4.2 Add the persist read of keys 100 to 113, the length key and the settings key. Add the PackBits decode into a RAM grid (design D5). Make sure that a picture sent in the emulator is still there after `pebble emu-button click select` and `click back`.
- [ ] 4.3 Add the AppMessage receive into a RAM buffer, and the persist write only after the last chunk (design D6). Make sure that the screen shows a new picture without a restart.
- [ ] 4.4 Add the C glyph table with the same tiling as `digits.js`, and the layout rule inside the unobstructed bounds (design D8). Make sure that the digits on the watch match the page preview for the same cell size.
- [ ] 4.5 Add the tap service, the timer with the duration from the settings, the "always show time" setting and the "no picture" state (design D9). Make sure that `pebble emu-tap` shows the time for the set duration.
- [ ] 4.6 Format the time from the clock format byte, and fall back to `clock_is_24h_style()` while the byte is not set (design D15). Make sure that a `nl-NL` format shows `09:05` and an `en-US` format shows `2:05` for 14:05, centered at the four-digit size.

## 5. Phone side

- [ ] 5.1 Add the `showConfiguration` handler. It opens the page with the platform, the settings and the stored picture in the URL hash (design D1). Make sure that the page gets the watch platform.
- [ ] 5.2 Add the `webviewclosed` handler. If the response is empty, do nothing. Make sure that a cancel keeps the old picture on the watch.
- [ ] 5.3 At each `ready` event, read the clock format with `locale.js` and send it if it changed (design D15). Make sure that a runtime with no `Intl` sends nothing and logs no error.
- [ ] 5.4 Add a module for the chunked send with ACK and 3 tries for each chunk (design D6). Add Node tests for the chunk split and the try count. Make sure that `npm test` passes.

## 6. Settings page

- [ ] 6.1 Add the page shell: read the hash state, show the grid for the platform, and send with `pebblejs://close#` or cancel. Show the encoded size and block a send above 3584 bytes. Make sure that a picture over the limit shows the "too detailed" message.
- [ ] 6.2 Add the grid size control, the palette toggle and the plate color. Make sure that a hand-built picture asks the user before a size change clears it.
- [ ] 6.3 Add the watch preview with the time in pieces from `digits.js`. Make sure that the preview matches an emulator screenshot for the same picture.
- [ ] 6.4 Make the grid element `gesturable` with interact.js for pinch zoom and pan around the gesture center, plus a double tap to reset (design D18). Make sure on a phone that a pinch zooms around the fingers and a one-finger drag does not move the grid.
- [ ] 6.5 Add place mode with interact.js `draggable` pieces: the piece tray, color choice, drag from the tray, move of a placed piece, tap to turn and the remove tool. Make sure that a release where the piece does not fit leaves the picture as it was.
- [ ] 6.6 Add the drop outline with the interact.js grid snap: snapped to the cells, fit and no-fit colors, the touch offset above the fingertip, no offset for a mouse, and the turn button during a drag (design D18). Make sure on a phone that the outline stays visible above the finger and the drop lands on the outlined cells.
- [ ] 6.7 Add paint mode with brush, fill, eraser and tiling of the changed region only (design D12). Add split and join. Make sure that a join of 4 cells in a line is refused.
- [ ] 6.8 Add photo mode: choose, crop, average, nearest color and tiler (design D10). Store a reduced JPEG in localStorage. Make sure that a size change makes the picture again from the stored photo.
- [ ] 6.9 Add template mode: the guide under the grid, next to the grid or as color codes. Add the match count and the mark on a wrong piece. Make sure that an incomplete picture can be sent.
- [ ] 6.10 Add the piece count for each shape and color. Make sure that the count changes after each add and remove.
- [ ] 6.11 Save the picture, mode and settings in localStorage after each change. Make sure that the page restores them after a close and a new open.
- [ ] 6.12 Add the time-on-screen duration control (1 to 10 seconds, default 3). Send the duration and the clock format from `locale.js` with the settings. Make sure that the preview uses the locale format.
- [ ] 6.13 Add the saved creations list: save as, open, rename, copy and delete, one localStorage key per creation (design D16). Make sure that a quota error shows a message and keeps the current work open.
- [ ] 6.14 Add the starter catalog browser that loads `catalog/index.json` and opens a design as a picture or as a template (design D17). Make sure that a design opens centered on emery.
- [ ] 6.15 Add share and import: share on a saved creation, the "Import from link" field, import at once from `#c=` in the webview, and the preview page with steps in a normal browser (design D19). Make sure that a damaged link shows an error and that a name with HTML shows as plain text.
- [ ] 6.16 Run `npm run lint` and `npm test`. Make sure that both pass.

## 7. Starter catalog

- [ ] 7.1 Add `site/catalog/index.json` and the build step that copies `site/catalog/` into `dist/catalog/`. Make sure that `npm run build:site` writes `dist/catalog/index.json`.
- [ ] 7.2 Design an original penguin in the steck editor at a cell size that fits basalt, and save it as `site/catalog/penguin.json`. Do not trace a photo or a kit. Make sure that the penguin opens on basalt and emery.
- [ ] 7.3 Add a Node test that reads every file in `site/catalog/`, checks it with `creation.js` and checks that it fits the basalt grid. Make sure that `npm test` passes.
- [ ] 7.4 Add a short section to `README.md` on how to add a catalog design. Make sure that the steps in it work for a second test design, then remove the test design.

## 8. Integration check on both platforms

- [ ] 8.1 For basalt and emery, run `pebble build && pebble install --emulator <platform> --logs`. Make sure that the first start shows an empty plate with the time always on.
- [ ] 8.2 For each platform, send a picture from a photo at 4 px and at 12 px. Run `pebble screenshot --emulator <platform> <platform>.png --no-open`. Make sure that the edges between pieces are visible and the time digits are complete and centered.
- [ ] 8.3 For each platform, set the duration to 5 seconds and run `pebble emu-tap`. Make sure that the time shows for 5 seconds and goes away. Turn on "always show time" and make sure that the time stays.
- [ ] 8.4 On emery, send a detailed picture at 3 px. Measure the redraw time on a device, and record it in the Findings section of `design.md`.
- [ ] 8.5 Open the settings page from a phone with the locale `nl-NL` and send. Make sure that the watch shows the hour with a leading zero.
- [ ] 8.6 Share a creation from one phone, open the link on a second phone in the browser, and paste it in the steck settings in the Pebble app. Make sure that the second watch shows the same picture.
- [ ] 8.7 Run `npm run lint` and `npm test` one more time. Make sure that both pass.

## Workflow follow-up

- Deploy the site with `npm run deploy` and record it in the Rollout log of `design.md`.
- Archive the change after review.
- After archive, link "Design and history: <archived design.md path>" under the Purpose of `openspec/specs/ministeck-model/spec.md` and `openspec/specs/ministeck-builder/spec.md`.
