# Proposal

## Why

Steck shows only the time and the text "Hello, world". The goal of steck is a watchface that shows a Ministeck picture that the user builds. Ministeck is a pegboard mosaic toy with five plastic piece shapes on a square grid.

The user builds the picture on the settings page. The user can start from an uploaded photo, recreate a photo as with an old kit template, or build freely. The watch shows the picture and shows the time in Ministeck pieces after a wrist flick.

This change grows out of an explore session on 2026-12-14. The Ministeck facts come from [German Wikipedia](https://de.wikipedia.org/wiki/Ministeck) and [Dutch Wikipedia](https://nl.wikipedia.org/wiki/Ministeck).

## What Changes

- The watch shows a Ministeck picture that fills the screen. It draws each piece in its color, with a visible edge between pieces.
- When the watchface starts or the user flicks the wrist, the watch shows the time in Ministeck pieces. The user sets how long the time stays, from 1 to 10 seconds, with a default of 3. An "always show time" setting keeps the time on the screen.
- The clock format follows the phone locale, not the watch setting. For example, `nl-NL` gives `09:05` and `en-US` gives `2:05`.
- **BREAKING**: steck supports only the rectangular watches basalt (144x168) and emery (200x228). Chalk and gabbro are no longer targets.
- **BREAKING**: the "Hello, world" text goes away.
- A new settings page is a static site with a live preview. It has a grid size, a palette and four ways to build:
  - Photo: the page turns an uploaded photo into a Ministeck picture.
  - Template: the page shows a generated picture as a guide, and the user places the pieces.
  - Place: the user places pieces one by one.
  - Paint: the user paints cells, and the page cuts the cells into pieces.
- The palette is the Ministeck colors, snapped to Pebble colors. A toggle allows all 64 Pebble colors.
- The user saves creations on the phone in a JSON format and can open, rename, copy and delete them.
- A user shares a creation as a link. The link holds the compressed creation in the URL hash. Another user pastes the link in the settings page to import the creation.
- A starter catalog of original designs ships with the settings page. It starts with one penguin, and more designs come later. The user can open a design as a picture or as a template.
- The phone sends the finished picture to the watch, and the watch stores it.
- The project files that name four platforms change to name two: `openspec/config.yaml`, `AGENTS.md`, `README.md` and `watchface/package.json`.

Non-goals: round watches, a backend server, user accounts, sharing through a server, and physical kit orders. The catalog has no designs or photos copied from commercial Ministeck kits or shops. The template mode does not check or block what the user sends. The watch shows what the user built.

## Capabilities

### New Capabilities

- `ministeck-model`: the piece shapes, the placement rules, the palette and the grid sizes per watch. It also covers the compact picture format that the phone sends and the watch stores, the creation JSON format and the share link format.
- `ministeck-builder`: the settings page. It covers the photo, template, place and paint modes. It also covers the grid size and palette controls and the preview. It covers the time duration and the clock format from the phone locale. Last, it covers the saved creations, share links, the starter catalog and the send to the watch.

### Modified Capabilities

- `watchface-display`: the supported platforms change to basalt and emery. The greeting goes away. The screen shows the stored picture. The time shows in Ministeck pieces on a flick, at start or always, for a duration that the user sets. The clock format follows the phone locale.

## Impact

- Watch side (`watchface/src/c`): a new picture renderer, a piece digit font, the accelerometer tap service, persist storage in chunks and an AppMessage inbox for the picture.
- Phone side (`watchface/src/pkjs`): the `showConfiguration` and `webviewclosed` handlers, and chunked sends to the watch.
- A starter catalog of JSON files in the site.
- A new static site for the settings page, with shared JS for the model, the tiler and the encoder. The phone side and the Node tests use the same shared JS.
- Hosting: the settings page needs a static host. Night-watch uses Cloudflare static assets, and steck can do the same.
- Watch memory: one picture is at most about 3.5 KB in persist storage and in RAM.
- Users of chalk and gabbro watches can no longer install steck.
