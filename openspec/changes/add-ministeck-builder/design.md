# Design

## Context

See proposal.md for the motivation. Today steck has a C watch side with two text layers and a small PebbleKit JS side that only logs a ready line. Steck has no settings page and no AppMessage keys.

The sibling project night-watch has a working pattern for a settings page. Its page is a static site on Cloudflare static assets. The shared modules live in `watchface/src/pkjs/`, and an esbuild step bundles them for the site. Steck follows that pattern.

The Pebble limits shape this design:

- Persist storage holds at most 256 bytes per key and about 4 KB per app.
- The AppMessage inbox is small, so large data goes in chunks.
- Pebble shows 64 colors, with 4 levels per channel (0, 85, 170, 255).

Raw grid sizes at 1 byte per cell:

| cell px | basalt 144x168 | emery 200x228 |
|---|---|---|
| 3 | 48x56 = 2688 B | 66x76 = 5016 B |
| 4 | 36x42 = 1512 B | 50x57 = 2850 B |
| 6 | 24x28 = 672 B | 33x38 = 1254 B |
| 8 | 18x21 = 378 B | 25x28 = 700 B |
| 12 | 12x14 = 168 B | 16x19 = 304 B |

## Goals / Non-Goals

**Goals:**

- One set of model code (pieces, palette, tiler, encoder, digit layout) for the settings page, the phone side and the Node tests.
- A picture format that fits in 3584 bytes for every realistic picture on basalt and emery.
- A watch renderer that redraws a full picture fast enough for a flick.

**Non-Goals:**

- Settings for the digit color or the backing plate color. The digits are white on a black plate in this change.
- Undo history that survives a page reload.
- Export and import of creation JSON as files. The JSON format allows it later.
- Exact color matches with the physical Ministeck pieces.

## Decisions

### D1. Static settings page, the night-watch way

The settings page is plain HTML, CSS and JS in `site/`. A build step bundles it into `dist/`, and Cloudflare static assets serves it. The phone side opens it with `Pebble.openURL(PAGE_URL + '#' + state)`. The state holds the watch platform, the stored settings and the stored picture. The page closes with `pebblejs://close#` plus a JSON result. The phone side reads that result in `webviewclosed`.

The JSON result is small. A picture is at most 3584 bytes, so its base64 form is at most about 4.8 KB.

Alternatives considered:

- Clay. Clay builds forms only. It has no canvas editor and no file input.
- A page bundled in the phone JS as a `data:` URL. The page becomes large, and the support for file input and storage in the webview is unclear.

### D2. Shared ES5 modules in `watchface/src/pkjs/ministeck/`

The model code lives in ES5 CommonJS modules under `watchface/src/pkjs/ministeck/`. The modules are `pieces`, `palette`, `tiler`, `codec` and `digits`. The phone side requires them, the Node tests require them, and esbuild bundles them for the site. The page code that only the site uses (editor, canvas, UI) lives in `site/` and can use modern JS.

Alternatives considered:

- Shared code in `site/`, required by the phone side. The pebble build bundles only `src/pkjs`, so this needs a copy step.
- Two copies of the model code. The tiler and the codec must agree byte for byte, so two copies are a source of bugs.

### D3. The page keeps a piece list, and the watch gets a cell grid

In the page, the picture is a list of pieces: `{shape, turn, x, y, color}`. Place, split, join and template matching all work on pieces. The codec turns the piece list into a cell grid only for the watch.

Alternatives considered:

- A cell grid as the only model. Template matching and the piece count then need to find pieces again from the cells.

### D4. One byte per cell: a color index plus two join flags

Each cell is 1 byte:

- Bits 0 to 5: an index into the color table of the picture. Index 0 means an empty cell.
- Bit 6: the cell is in the same piece as the cell on its right.
- Bit 7: the cell is in the same piece as the cell below it.

The header holds the picture palette, so the cell bytes hold indexes, not colors. Index 0 must mean "empty", because an empty cell has no edge and a single piece in the plate color has an edge. The cost is a limit of 63 colors in one picture. With the full palette, a picture can use any Pebble color, but not all 64 at the same time.

The watch does not check piece shapes. It draws an edge on every side without a join flag. The page makes sure that every piece is a valid shape.

Alternatives considered:

- The Pebble `GColor8` byte with the two alpha bits as join flags. This leaves no value for an empty cell.
- A piece list on the watch (about 3 bytes per piece). The watch then needs a cell lookup to draw the edges, and the size is similar.

### D5. Run-length encoding in 14 persist keys

The encoded picture has this layout:

```
version (1) | cell px (1) | cols (1) | rows (1) | plate color (1)
| color count n (1) | n colors as GColor8 (n) | RLE cell data
```

The RLE cell data is PackBits. A control byte from 0 to 127 is followed by that number plus 1 literal bytes. A control byte from 129 to 255 repeats the next byte 257 minus that number times.

The watch stores the encoded picture in persist keys 100 to 113, at most 256 bytes each, so at most 3584 bytes. A separate key holds the picture length, and another key holds the settings. The watch decodes the picture into a RAM grid of cols x rows bytes. The largest grid is 5016 bytes on emery at 3 px and 2688 bytes on basalt.

Alternatives considered:

- Raw cells with no encoding. Emery at 3 px (5016 B) does not fit.
- Store only the piece list. See D4.

### D6. Chunked AppMessage transfer, and a commit at the end

The phone side sends the encoded picture in chunks of up to 200 bytes. It sends one chunk at a time and sends the next chunk after the ACK. The message keys are `PICTURE_LENGTH`, `CHUNK_INDEX`, `CHUNK_DATA` and `SETTINGS`.

The watch collects the chunks in a RAM buffer. If all chunks arrived, the watch writes the persist keys and shows the new picture. If the transfer stops, the watch keeps the old picture. If a chunk send fails, the phone side tries that chunk again up to 3 times.

Alternatives considered:

- Write each chunk to persist storage at once. If the transfer stops, half a new picture replaces the old picture.

### D7. One canvas layer draws the picture and the time

One `Layer` with an update procedure draws everything. For each cell, it fills the cell rectangle with the cell color. If a cell has no right join, the layer draws a 1 px seam on the right side of the cell. If a cell has no down join, it draws a seam at the bottom. The seam color is the piece color one level darker in each channel. For black pieces, the seam is dark gray.

Empty cells show the plate color with no seam. A margin outside the grid shows the plate color.

Alternatives considered:

- A bitmap that the phone renders. A 144x168 bitmap at 8 bits per pixel is 24 KB. It does not fit in persist storage.

### D8. Digit glyphs with a fixed piece tiling

Each digit glyph is 3 by 5 digit cells, stored with its join flags in a table in C. The tiling for each glyph is designed once by hand and uses valid pieces. The colon is two singles.

The scale s turns each digit cell into a block of s by s grid cells:

- s = 1: the glyph uses its own tiling.
- s = 2: each digit cell is one square four.
- s = 3: each digit cell is three line threes, placed across.

The layout rule from the spec gives s from 1 to 3 on basalt and emery. The rule uses the width of four digits, also for a 12-hour time such as `2:05`. The digit size then does not change between `9:59` and `10:00`. A shorter time is centered.

The `digits` module in JS computes the same layout for the page preview. A Node test checks the layout for every cell size on both watches.

Alternatives considered:

- Scale the glyph pieces up. A piece that is 2 times larger is not a valid Ministeck piece.
- A system font on a backing plate. It is easier, but it does not look like Ministeck.

### D9. Tap service and one timer

The watch subscribes to `accel_tap_service`. A tap or the start shows the time and starts an `AppTimer` for the duration from the settings (1 to 10 seconds, default 3). If a new tap arrives while the time is visible, the watch restarts the timer. If "always show time" is on, or no picture is stored, the watch shows the time and starts no timer. The tick handler redraws only while the time is visible.

### D10. Photo to grid: crop, average, nearest color in Lab

The page crops the photo to the aspect ratio of the grid, centered. It averages the pixels of each cell area to one color. Then it picks the nearest color of the active palette by distance in CIELAB (a color space where distance follows what people see). The page does no dithering, because dithering makes scattered singles.

The page stores a reduced copy of the photo in localStorage, as a JPEG with a long side of 600 px. The grid size control can then make the picture again with no new upload.

Alternatives considered:

- Floyd-Steinberg dithering. It gives better tones, but it breaks the Ministeck look.
- Nearest color in RGB. Skin tones and dark colors snap to wrong colors more often.

### D11. Greedy tiler with a seed and the strip ratio

The tiler visits the cells row by row. At each cell that no piece covers yet, it lists the placements that fit cells of the same color that no piece covers yet. It prefers larger pieces. Between placements of the same size, it picks by a seeded random number. The choice leans toward the strip ratio 2:16:12:4:8 (single, two, line three, corner three, square four).

The seed is part of the page state. The same photo, cell size and seed always give the same picture. The tests depend on this.

Alternatives considered:

- An exact cover search for the fewest pieces. It is slow, and nobody needs the fewest pieces.
- Always the same orientation. The picture then looks like a machine made it.

### D12. Paint mode tiles again only the painted color region

After a paint stroke or a fill, the page removes the pieces that touch the changed cells. Then it runs the tiler on the cells that became free. The pieces in other places stay as they are. Manual splits and joins away from the stroke therefore stay.

### D13. The palette table comes from the published color list

`palette.js` holds the standard Ministeck colors with code, letter, name and an sRGB value. German Wikipedia lists the codes and names but no RGB values. The RGB values come from a sample of product photos and are a best guess. At load, the module snaps each color to the nearest Pebble color and merges duplicates.

### D14. Two platforms in every project file

This change sets `targetPlatforms` to `basalt` and `emery` in `watchface/package.json`. It updates the platform lines in `openspec/config.yaml`, `AGENTS.md` and `README.md`.

### D15. The clock format comes from `Intl` on the phone

The shared module `locale.js` reads the format with `new Intl.DateTimeFormat(undefined, {timeStyle: 'short'})`. From `resolvedOptions().hourCycle` it gets the hour cycle (h11, h12, h23 or h24). From the formatted time 09:05 it gets the leading zero. A test in Node gave `09:05` for `nl-NL`, `9:05 AM` for `en-US` and `9:05` for `ja-JP`.

The result is one byte in the settings: the hour cycle in 2 bits and the leading zero in 1 bit, plus a bit for "set". The watch formats the digits from that byte and no longer calls `clock_is_24h_style()`. If the "set" bit is 0, the watch uses `clock_is_24h_style()`.

The settings page sends the format with every send. The phone side also reads it at each `ready` event and sends it if it changed. The JS engine of the Pebble app can lack `Intl`. In that case the phone side sends nothing, and the last format from the settings page stays.

Alternatives considered:

- The watch setting from `clock_is_24h_style()`. This was the old behavior, but it does not follow the phone locale.
- A manual 12h/24h switch on the settings page. It does not follow a locale change.

### D16. Saved creations: one JSON document per creation in localStorage

A creation is a JSON document:

```json
{
  "format": "steck-creation", "version": 1,
  "id": "c-1734190000000", "name": "Kat",
  "grid": {"cols": 24, "rows": 28, "cell": 6},
  "plate": "FFFFFF", "palette": "ministeck",
  "pieces": [{"s": "sq4", "t": 0, "x": 3, "y": 5, "c": "AA0000"}],
  "source": {"kind": "photo", "seed": 42}
}
```

Colors are hex strings of Pebble colors. The shape codes are `s1`, `s2`, `l3`, `c3` and `sq4`, and `t` is the turn from 0 to 3. The module `creation.js` writes, reads and checks the document. It refuses an unknown version and invalid pieces.

The page stores each creation under the key `steck.creation.<id>` and a list of ids under `steck.creations`. One key per creation keeps a save small and a damaged key limited to one creation. A creation keeps no photo. Only the current work keeps the reduced photo (D10), so the storage use stays small. A large creation of about 2000 pieces is about 80 KB of JSON.

If `localStorage.setItem` throws a quota error, the page shows a message and keeps the current work open.

Alternatives considered:

- One key for all creations. Every save then writes all creations, and one bad write can damage all of them.
- IndexedDB. It holds more, but the API is larger, and the JSON documents are small enough for localStorage.

### D17. The starter catalog is creation JSON in the site

The starter designs are creation JSON files in `site/catalog/`, with an `index.json` that lists name, theme and file. The build copies them into `dist/catalog/`. The page loads `index.json` and loads a design only when the user opens it.

We make the designs in the steck editor and save them with the same JSON format. They are original pixel designs. The first design is a penguin. Animals and sets of four small pictures on one theme come later. A new design is a new JSON file and a line in `index.json`, with no code change. No design is traced from a kit, a box photo or a shop image. A photo of a real build can show the look (white plate, piece mix, seams), but it is not a source for the design. Each design fits the basalt grid at its cell size, so it also fits emery (spec: Starter catalog).

A Node test reads every catalog file and checks that it is valid creation JSON and fits the basalt grid.

Alternatives considered:

- Scrape set photos from shops such as ministeck-online.nl. The pages hold only box photos, and the designs belong to the brand or its licensors.
- Generate the designs from photos at build time. The result is a tiler guess, not a designed piece layout.

### D18. interact.js for drag, grid snap and pinch zoom

The editor uses interact.js 1.10.29 (MIT, no dependencies) for the drag and the pinch. interact.js works on Pointer Events (one browser API for touch, mouse and pen). Steck keeps only its own parts: the fit check and the drawing of the outline.

- The pieces in the tray and the placed pieces are `draggable`. A drag ends in a drop on the grid element, which holds the canvas.
- The `snap` modifier with `interact.snappers.grid` snaps the drag point to the cell size at the current zoom. The grid origin is the top left corner of the grid.
- For `pointerType` `touch`, a custom snap target moves the point up by a fixed offset of about 1 cm (CSS px from the device pixel ratio) before the snap. A mouse or pen gets no offset.
- On each `dragmove`, the page draws the outline on the snapped cells. The outline uses the same fit check as `pieces.js`, so the outline and the drop cannot disagree. On `dragend`, the page places the piece if it fits.
- The grid element is `gesturable`. A two-finger gesture changes the zoom by `event.scale` around the gesture center, and moves the grid with that center. A double tap resets the zoom.
- In paint mode, a one-finger drag on the grid is a paint stroke, not a piece drag.
- The grid element has `touch-action: none`, so the browser does not scroll or zoom the page itself.

The zoom has a range from "full grid fits the screen" to a cell size of about 12 mm on screen.

Alternatives considered:

- dnd-core 16.0.1, the engine of React DnD. Its last release was in 2022, it needs redux and a backend, and touch needs `react-dnd-touch-backend`. It has no grid snap and no pinch, and its drop targets are DOM elements, not canvas cells.
- @dnd-kit/dom 0.5.4. Plain JS and active, but still before version 1.0, with no grid snap and no pinch.
- Our own Pointer Events code. It is possible, but interact.js already solves the snap, the gesture and the browser differences.
- Tap to place, with no drag. The finger hides the target cell.
- A magnifier lens under the finger. It works, but the outline offset is simpler and keeps the full grid in view.

### D19. Share links: deflated creation JSON in the URL hash

A share link has this form:

```
https://<site>/#c=1.<base64url of deflate-raw(creation JSON)>
```

The `1.` is the link format version. The shared module `share.js` writes and reads the link. It uses fflate 0.8.4 (MIT) for deflate, because the built-in `CompressionStream` is missing in older webviews. A test in Node checks the round trip and the size of a large creation.

The share data uses the hash key `c`, so it does not clash with the Pebble state in the hash (D1). The part after `#` never goes to the server, so the site never sees the creations.

Import has three paths:

- The settings page in the Pebble app has an "Import from link" field. The user pastes a link, and the page reads the creation and saves it as a new creation.
- If the page opens with `#c=` in the Pebble app webview, the page imports at once.
- If the page opens with `#c=` in a normal browser, the page shows a preview, a "Copy link" button and the steps to import in the Pebble app. That page cannot send to the watch, and its localStorage is not the webview storage.

A share link is untrusted input. `share.js` refuses link data over 64 KB and inflated JSON over 512 KB. Then `creation.js` checks the version and every piece. The page shows the creation name as text only, never as HTML. An import always makes a new creation and never replaces one.

Alternatives considered:

- Plain base64 with no compression. A large creation gives a link of about 107 KB, which many chat apps cut off.
- The 1-byte-per-cell watch format in the link. It is small, but it loses the name and needs the pieces rebuilt from the join flags.
- A deep link into the Pebble app. The Pebble app has no deep link to the settings page of a watchface.
- A share service on the server. Steck has no backend (proposal non-goal).

## Risks / Trade-offs

- [The Pebble app webview has no `<input type="file">` support] → Task 1 is a spike on both phones before the other work. If the file input does not work, stop and decide again with the user before the photo and template modes.
- [A detailed photo at 3 px does not fit in 3584 bytes] → The page shows the encoded size and blocks a send above the limit.
- [The picture uses 3584 of about 4096 persist bytes] → The settings and length keys stay under 64 bytes. New persist data needs a new budget.
- [The webview clears localStorage] → The URL hash also holds the last sent picture (D1). The page can start from that picture.
- [The RGB values do not match the real pieces] → The palette is one data table. A later change can correct it with no code change.
- [Ministeck is a registered brand of Feuchtmann GmbH] → Steck uses the word only for the style and the color names. Steck does not use the logo.
- [The Pebble app JS engine has no `Intl`] → The format from the settings page stays in use. The watch setting is the last fallback.
- [A catalog design looks like a known commercial kit] → Review each design before it is added. Record the review in the commit message.
- [A chat app cuts a long share link] → The page shows the link length. If the link is long, the page tells the user that some apps cut long links.
- [interact.js and the Pebble app webview differ in touch handling] → Task 1 also tests a drag and a pinch in the webview on both phones.
- [Slow redraw on emery at 3 px (5016 cells)] → Measure the redraw time on a device. Record it under Findings.

## Migration Plan

Users on chalk and gabbro keep the version that is on their watch. The new version installs only on basalt and emery. Users who update from the hello-world version start with an empty plate and the time always on, until they send a picture.

To roll back, publish the previous `.pbw` and the previous site.

## Open Questions

- The exact seam color for each Pebble color. Tune it in the emulator.
- The hand-made piece tiling of each digit glyph.

## Findings

## Rollout log
