# Design

## Context

See proposal.md for the motivation. Today steck has a C watch side with two text layers and a small PebbleKit JS side that only logs a ready line. Steck has no settings page and no AppMessage keys.

The sibling project night-watch has a working pattern for a settings page. Its page is a static site on Cloudflare static assets. The shared modules live in `watchface/src/pkjs/`, and an esbuild step bundles them for the site. Steck follows that pattern.

The Pebble limits shape this design:

- Persist storage holds at most 256 bytes per key and about 4 KB per app.
- The AppMessage inbox is small, so large data goes in chunks.
- Pebble shows 64 colors, with 4 levels per channel (0, 85, 170, 255).
- An app has about 64 KB of RAM on basalt and about 128 KB on emery, for code and data together.

Grid sizes, with the RAM grid at 1 byte per cell:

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
- A send that never leaves the watch with half a picture, and a message to the user after a failed send.

**Non-Goals:**

- Settings for the digit color or the backing plate color. The digits are white on a black plate in this change.
- Undo history that survives a page reload.
- Export and import of creation JSON as files. The JSON format allows it later.
- Exact color matches with the physical Ministeck pieces.
- A crop control for the photo. The crop is centered.

## Decisions

### D1. Static settings page, the night-watch way

The settings page is plain HTML, CSS and JS in `site/`. A build step bundles it into `dist/`, and Cloudflare static assets serves it. `PAGE_URL` is a constant in `watchface/src/pkjs/config.js`. Task 2.4 sets it to the URL of the deployed site.

The phone side opens the page with `Pebble.openURL(PAGE_URL + '#' + state)`. The state is a list of keys and values in the query string form (`key=value&key=value`):

- `p`: the watch platform, `basalt` or `emery`. If the phone app gives no watch info, the value is `unknown`, and the page asks the user to choose the watch.
- `v`: the version of this state format, now `1` (D20).
- `s`: the stored settings, as base64url of the 3 settings bytes (D6).
- `pic`: the last picture that the phone side holds, as base64url of the encoded picture. If the phone side holds no picture, the key is absent.
- `pending`: the value `1` means that the watch did not report that picture as stored (D6).

The `p` key tells the page that it runs in the Pebble app. A page with no `p` key runs in a normal browser and has no send button.

The page closes with a close URL plus `encodeURIComponent` of a JSON result:

```json
{"v": 1, "settings": "<base64url>", "clockFormat": 134, "picture": "<base64url>"}
```

The close URL is `pebblejs://close#`. In the emulator, `pebble emu-app-config` opens the page in a desktop browser with a `return_to` query parameter. If `return_to` is present, the page uses its value as the close URL. A cancel sends an empty result. The phone side reads the result in `webviewclosed`.

The JSON result is small. A picture is at most 3584 bytes, so its base64url form is at most about 4.8 KB.

The page keeps its work in localStorage (spec: Work in progress). If localStorage holds work, that work wins over `pic` and `s`. If localStorage is empty, the page starts from `pic` and `s`.

Alternatives considered:

- Clay. Clay builds forms only. It has no canvas editor and no file input.
- A page bundled in the phone JS as a `data:` URL. The page becomes large, and the support for file input and storage in the webview is unclear.
- A JSON blob as the full hash. The share link also uses the hash (D19), and keys keep the two apart.

### D2. Shared ES5 modules in `watchface/src/pkjs/ministeck/`

The model code lives in ES5 CommonJS modules under `watchface/src/pkjs/ministeck/`. The modules are `pieces`, `palette`, `tiler`, `codec`, `digits`, `locale`, `creation` and `share`. The Node tests require them, and esbuild bundles them for the site. The page code that only the site uses (editor, canvas, UI) lives in `site/` and can use modern JS.

The phone side requires only `locale` and the chunk module (D6). The pebble build bundles only the modules that `index.js` requires, so `share` and its dependency fflate stay out of the `.pbw`.

Alternatives considered:

- Shared code in `site/`, required by the phone side. The pebble build bundles only `src/pkjs`, so this needs a copy step.
- Two copies of the model code. The tiler and the codec must agree byte for byte, so two copies are a source of bugs.

### D3. The page keeps a piece list, and the watch gets a piece stream

In the page, the picture is a list of pieces: `{shape, turn, x, y, color}`. Place, split, join and template matching all work on pieces. The codec turns the piece list into the piece stream for the watch (D5).

Alternatives considered:

- A cell grid as the only model. Template matching and the piece count then need to find pieces again from the cells.

### D4. The watch RAM grid: a color index plus two join flags per cell

The watch decodes the picture into a RAM grid with 1 byte per cell:

- Bits 0 to 5: an index into the color table of the picture. Index 0 means an empty cell.
- Bit 6: the cell is in the same piece as the cell on its right.
- Bit 7: the cell is in the same piece as the cell below it.

The header holds the picture palette, so the cell bytes hold indexes, not colors. Index 0 must mean "empty", because an empty cell has no edge and a single piece in the plate color has an edge. The cost is a limit of 63 colors in one picture. With the full palette, a picture can use any Pebble color, but not all 64 at the same time.

If a photo gives 64 colors, the page merges the least used color into its nearest color in the picture. In place mode and paint mode, the page does not change colors on its own. It blocks the send of a picture with 64 colors and tells the user the limit.

The watch does not test piece shapes at draw time. It draws an edge on every side without a join flag.

Alternatives considered:

- The Pebble `GColor8` byte with the two alpha bits as join flags. This leaves no value for an empty cell.
- The same bytes as the send format. See D5.

### D5. A piece stream in scan order, in 14 persist keys

The encoded picture has this layout:

```
version (1) | cell px (1) | cols (1) | rows (1) | plate color (1)
| color count n (1) | n colors as GColor8 (n) | piece stream
```

The piece stream is a bit stream, with the most significant bit first. The decoder visits the cells row by row, from left to right. At each cell that no piece covers yet, it reads a 4-bit code:

- Code 0: the cell is empty.
- Codes 1 to 10: one of the 10 placements, in the order of the table in `pieces.js`. This cell is the first cell of the piece in scan order. A 6-bit color index from 1 to n follows.
- Codes 11 to 15 are invalid. A color index of 0 or above n is invalid.

The last byte is filled with zero bits. An empty cell costs 4 bits, and a piece costs 10 bits. The stream holds no x and y, because the scan order gives the place.

A simulation with a greedy tiler gave these sizes for a full picture on emery at 3 px, the largest grid:

| picture | pieces | encoded size |
|---|---|---|
| one flat color | 1254 | 1575 B |
| smooth areas, 8 colors | 1459 | 1838 B |
| smooth areas, 16 colors | 1607 | 2031 B |
| photo with noise, 16 colors | 1807 | 2281 B |
| 16 colors, tiled by the strip ratio only | 2207 | 2781 B |

The limit of 3584 bytes is about 2800 pieces on emery at 3 px. A picture of only singles on that grid is 6270 bytes and does not fit. On emery at 4 px, only a picture where nearly every cell is a single passes the limit. All other grids fit in every case.

The watch stores the encoded picture in persist keys 100 to 113, at most 256 bytes each, so at most 3584 bytes. Key 114 holds the picture length, and key 115 holds the 4 settings bytes. The watch decodes the picture into the RAM grid of D4. The largest grid is 5016 bytes on emery at 3 px and 2688 bytes on basalt.

Alternatives considered:

- The D4 cell bytes with PackBits run-length encoding. The join flags make neighbor bytes differ, so PackBits finds almost no runs. In the simulation, every full picture on emery at 3 px was about 5040 bytes, also a picture in one flat color.
- Raw cells with no encoding. Emery at 3 px (5016 B) does not fit.
- A piece list with x and y (about 3 bytes per piece). 1800 pieces are 5400 bytes.
- No 3 px cell size on emery. The piece stream keeps all five sizes on both watches.

### D6. Chunked AppMessage transfer, a test, and a commit at the end

The message keys are `PICTURE_LENGTH`, `CHUNK_INDEX`, `CHUNK_DATA`, `SETTINGS`, `CLOCK_FORMAT` and `TRANSFER_RESULT`.

`SETTINGS` is a byte array of 3 bytes:

- Byte 0: flags. Bit 0 is "always show time".
- Byte 1: the time-on-screen duration in seconds, from 1 to 10. The watch limits other values to that range.
- Byte 2: the clock format choice: 0 for auto, 1 for 12-hour, 2 for 24-hour (D15).

`CLOCK_FORMAT` is the 1 byte with the format of the phone locale (D15). The watch keeps the 3 settings bytes and this byte together in persist key 115.

A send has these steps:

1. The phone side sends a start message with `PICTURE_LENGTH`, `SETTINGS` and `CLOCK_FORMAT`. The watch stores the settings at once. It drops a transfer that is in progress and makes a RAM buffer of the given length. If the length is 0 or above 3584, the watch refuses the transfer.
2. The phone side sends the encoded picture in chunks of up to 200 bytes, each with `CHUNK_INDEX` and `CHUNK_DATA`. It sends one chunk at a time and sends the next chunk after the ACK. If a chunk send fails, the phone side tries that chunk again up to 3 times.
3. The watch adds a chunk with the expected index to the buffer. It ignores a chunk with the index before the expected index, because that chunk is a repeat after a lost ACK. Any other index makes the watch refuse the transfer.
4. After the last byte, the watch tests the picture. The version must be known. The cell size must be an allowed size, and `cols` and `rows` must be the grid of this watch for that cell size. The color count must be at most 63. Then the watch decodes the stream into a second RAM grid. The stream must cover the grid exactly, with no invalid code and no piece outside the grid.
5. If all tests pass, the watch shows the new grid and frees the old grid. It writes persist storage in a safe order: the length key as 0, then keys 100 to 113, then the length key with the real length. A stop in the middle leaves length 0, which means "no picture", and never a mix of two pictures.
6. The watch sends `TRANSFER_RESULT`: 1 for stored, 0 for refused.

If 30 seconds pass with no chunk, the watch drops the transfer and frees the buffer. If the watch has no memory for the buffer or the second grid, it refuses the transfer. In every refused or dropped case, the watch keeps the old picture.

The peak RAM use is at step 4: the old grid, the new grid and the buffer. That is about 13.6 KB on emery at 3 px and about 9 KB on basalt at 3 px. At start, the watch reads the 14 keys into a buffer, decodes them and frees the buffer. If the stored picture fails a test, the watch shows the "no picture" state.

The phone side keeps three values in its own localStorage:

- `steck.pending`: the result from the page that the watch did not report as stored yet.
- `steck.sent`: the last settings and picture that the watch reported as stored, with `TRANSFER_RESULT` 1.
- `steck.clockFormat`: the last locale format that the watch got.

On `webviewclosed` with a result, the phone side saves the result as pending and starts the send. On `TRANSFER_RESULT` 1, the pending value becomes the sent value. At each `ready` event, the phone side sends a pending picture again, one time. On `TRANSFER_RESULT` 0, the phone side keeps the pending value and marks it as refused. It does not send a refused picture again on its own.

The page closes before the send starts, so the page cannot show the result of that send. The next time the page opens, `pending=1` in the state (D1) makes the page show "The last send did not reach the watch". The user can then send again.

Alternatives considered:

- Write each chunk to persist storage at once. If the transfer stops, half a new picture replaces the old picture.
- Trust the ACK of the last chunk as "stored". An ACK only says that the message arrived. It does not say that the watch accepted the picture.
- One `SETTINGS` blob that also holds the locale format. The send at `ready` (D15) then needs the other settings, or it resets them.
- A dry decode with a cover bitmap in place of the second grid. It saves about 4 KB at the peak, but it needs a second decoder path.

### D7. One canvas layer draws the picture and the time

One `Layer` with an update procedure draws everything. For each cell, it fills the cell rectangle with the cell color. If a cell has no right join, the layer draws a 1 px seam on the right side of the cell. If a cell has no down join, it draws a seam at the bottom. The seam color is the piece color one level darker in each channel. For black pieces, the seam is dark gray.

Empty cells show the plate color with no seam. A margin outside the grid shows the plate color.

Alternatives considered:

- A bitmap that the phone renders. A 144x168 bitmap at 8 bits per pixel is 24 KB. It does not fit in persist storage.

### D8. Digit glyphs with a fixed piece tiling, and a layout rule in numbers

Each digit glyph is 3 by 5 digit cells, stored with its join flags in a table. The tiling for each glyph is designed once by hand and uses valid pieces. The colon is two singles in a column of 1 digit cell.

The scale s turns each digit cell into a block of s by s grid cells:

- s = 1: the glyph uses its own tiling.
- s = 2: each digit cell is one square four.
- s = 3: each digit cell is three line threes, placed across.

The layout has these sizes in digit cells. A gap of 1 digit cell lies between two glyphs, also on each side of the colon. The backing plate adds 1 grid cell on each side.

| layout | width in grid cells | height in grid cells |
|---|---|---|
| one row: 4 digits and the colon | 17s + 2 | 5s + 2 |
| two rows: hours above minutes, no colon | 7s + 2 | 11s + 2 |

If the width of a layout is at most `cols` and its height is at most the rows in use, the layout fits. The watch takes one row with the largest s from 1 to 3 that fits. If one row does not fit at s = 1, it takes two rows with the largest s that fits. The rule gives this result:

| cell px | basalt | emery |
|---|---|---|
| 3 | one row, s = 2 | one row, s = 3 |
| 4 | one row, s = 2 | one row, s = 2 |
| 6 | one row, s = 1 | one row, s = 1 |
| 8 | two rows, s = 1 | one row, s = 1 |
| 12 | two rows, s = 1 | two rows, s = 1 |

On basalt at 8 px, one row needs 19 columns and the grid has 18, so the time shows in two rows.

The rule uses the width of four digits, also for a 12-hour time such as `2:05`. The digit size and the plate size then do not change between `9:59` and `10:00`. A shorter time is centered on the plate. The layout sits on grid cells: the left column is `floor((cols - width) / 2)`, and the top row is `floor((rowsInUse - height) / 2)`.

The backing plate is one flat black rectangle with no seams. It covers the full layout size, also the gaps between the glyphs and the holes in the glyphs.

With no timeline quick view, the rows in use are all rows of the grid. With a quick view, the rows in use are the rows that are fully visible. If no layout fits those rows, the watch keeps the full-screen layout, and the quick view covers a part of the time. This happens for the two-row layout at 12 px, which needs 156 px.

The `digits` module in JS holds the glyph table and the layout rule, and the page preview uses it. The preview shows the full-screen layout. The C code gets its table and its checks from that module (D23).

Alternatives considered:

- Scale the glyph pieces up. A piece that is 2 times larger is not a valid Ministeck piece.
- A system font on a backing plate. It is easier, but it does not look like Ministeck.
- No gap on the sides of the colon (15s + 2). One row then fits on basalt at 8 px, but the colon touches the digits.
- A smaller time under a quick view at 12 px. No layout fits at scale 1, so a smaller time is not possible.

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

`palette.js` holds the standard Ministeck colors with code, letter, name and an sRGB value. German Wikipedia lists the codes and names but no RGB values. The RGB values come from a sample of product photos and are a best guess. At load, the module snaps each color to the nearest Pebble color and merges duplicates. A merged entry keeps the codes and names of all its Ministeck colors.

### D14. Two platforms in every project file

This change sets `targetPlatforms` to `basalt` and `emery` in `watchface/package.json`. It updates the platform lines in `openspec/config.yaml`, `AGENTS.md` and `README.md`. `AGENTS.md` also gets the emulator commands for the settings page and the quick view.

### D15. The clock format comes from `Intl` on the phone, with an override

The shared module `locale.js` reads the format with `new Intl.DateTimeFormat(undefined, {timeStyle: 'short'})`. From `resolvedOptions().hourCycle` it gets the hour cycle (h11, h12, h23 or h24). It formats the time 09:05 with `formatToParts` and reads the `hour` part. An hour part of two characters means a leading zero. This also works for a locale with other digits or another separator. A test in Node gave `09:05` for `nl-NL`, `9:05 AM` for `en-US` and `9:05` for `ja-JP`.

The result is the `CLOCK_FORMAT` byte: the hour cycle in bits 0 and 1, the leading zero in bit 2, and bit 7 for "set".

`locale.js` gives no format in three cases: the runtime has no `Intl`, `resolvedOptions().timeStyle` is not `short`, or `formatToParts` is missing. An older engine can have `Intl` without `timeStyle`. That engine then formats a date, and the hour is wrong. In these cases the caller sends a byte with the "set" bit 0, or sends nothing.

The settings page has a clock format control with three choices: auto, 12-hour and 24-hour. Auto is the default. The choice goes to the watch in settings byte 2 (D6). The watch formats the digits by these rules and no longer reads only `clock_is_24h_style()`:

- Auto with a set `CLOCK_FORMAT` byte: the hour cycle and the leading zero of the byte.
- Auto with no set byte: `clock_is_24h_style()`, with a leading zero for 24-hour and none for 12-hour.
- 12-hour or 24-hour: that hour cycle (h12 or h23). The leading zero comes from the set byte. With no set byte, 24-hour has a leading zero and 12-hour has none.

The settings page sends the format with every send. The phone side also reads it at each `ready` event. If it differs from `steck.clockFormat`, the phone side sends a message with only `CLOCK_FORMAT`, and the watch keeps its other settings. If `locale.js` gives no format, the phone side sends nothing, and the last format from the settings page stays.

Alternatives considered:

- The watch setting from `clock_is_24h_style()`. This was the old behavior, but it does not follow the phone locale.
- Only a manual 12h/24h switch on the settings page. It does not follow a locale change.
- Only the locale, with no override. A user with a 24-hour preference in a 12-hour locale cannot change the format. Some webviews also ignore the 24-hour switch of the phone.
- `{hour: 'numeric', minute: '2-digit'}` in place of `timeStyle`. It works on older engines, but a test gave `9:05` for `nl-NL`, so it loses the leading zero of the locale.

### D16. Saved creations: one JSON document per creation in localStorage

A creation is a JSON document:

```json
{
  "format": "steck-creation", "version": 1,
  "id": "c-1734190000000", "name": "Kat",
  "grid": {"cols": 24, "rows": 28, "cell": 6},
  "plate": "FFFFFF", "palette": "ministeck",
  "pieces": [{"s": "sq4", "t": 0, "x": 3, "y": 5, "c": "AA0000"}],
  "source": {"kind": "photo", "seed": 42, "edited": false},
  "guide": {"pieces": [{"s": "l3", "t": 1, "x": 0, "y": 0, "c": "FFFFFF"}]}
}
```

Colors are hex strings of Pebble colors. The shape codes are `s1`, `s2`, `l3`, `c3` and `sq4`, and `t` is the turn from 0 to 3. `source.edited` is true after a hand change to a photo picture (D22).

`guide` is optional. It holds the template guide as a second piece list on the same grid. A creation from template mode keeps its guide, so the user can save the work, open another creation and continue later. A share link holds no guide (D19).

The module `creation.js` writes, reads and checks the document. It refuses a document in these cases:

- The format name is wrong, or the version is unknown.
- The name is not a string of 1 to 60 characters.
- The cell size is not an allowed size, `cols` is not from 1 to 66, or `rows` is not from 1 to 76.
- A color is not one of the 64 Pebble colors, or the palette value is not `ministeck` or `full`.
- A piece in `pieces` or in `guide` has an unknown shape, lies outside the grid or overlaps another piece of the same list.

The page stores each creation under the key `steck.creation.<id>` and a list of ids under `steck.creations`. One key per creation keeps a save small and a damaged key limited to one creation. A copy and an import always get a new id. A creation keeps no photo. Only the current work keeps the reduced photo (D10), so the storage use stays small. A large creation of about 2000 pieces is about 80 KB of JSON, and about 160 KB with a guide.

If `localStorage.setItem` throws a quota error, the page shows a message and keeps the current work open.

Alternatives considered:

- One key for all creations. Every save then writes all creations, and one bad write can damage all of them.
- IndexedDB. It holds more, but the API is larger, and the JSON documents are small enough for localStorage.
- Keep the photo and the seed in place of the guide. The photo is larger than the guide, and a starter design as a guide has no photo.

### D17. The starter catalog is creation JSON in the site

The starter designs are creation JSON files in `site/catalog/`, with an `index.json` that lists name, theme and file. The build copies them into `dist/catalog/`. The page loads `index.json` first. When the user opens a design, the page loads that design.

We make the designs in the steck editor and save them with the same JSON format. They are original pixel designs. The first design is a penguin. Animals and sets of four small pictures on one theme come later. A new design is a new JSON file and a line in `index.json`, with no code change. No design is traced from a kit, a box photo or a shop image. A photo of a real build can show the look (white plate, piece mix, seams), but it is not a source for the design. Each design fits the basalt grid at its cell size, so it also fits emery (spec: Starter catalog).

A Node test reads every catalog file and checks that it is valid creation JSON and fits the basalt grid.

Alternatives considered:

- Scrape set photos from shops such as ministeck-online.nl. The pages hold only box photos, and the designs belong to the brand or its licensors.
- Generate the designs from photos at build time. The result is a tiler guess, not a designed piece layout.

### D18. interact.js for drag, grid snap and pinch zoom

The editor uses interact.js 1.10.29 (MIT, no dependencies) for the drag and the pinch. interact.js works on Pointer Events (one browser API for touch, mouse and pen). Steck keeps only its own parts: the fit check and the drawing of the outline.

- The pieces in the tray and the placed pieces are `draggable`. A drag ends in a drop on the grid element, which holds the canvas.
- The `snap` modifier with `interact.snappers.grid` snaps the drag point to the cell size at the current zoom. The grid origin is the top left corner of the grid.
- For `pointerType` `touch`, a custom snap target moves the point up before the snap. The offset is fixed at about 1 cm (CSS px from the device pixel ratio). A mouse or pen gets no offset.
- On each `dragmove`, the page draws the outline on the snapped cells. The outline uses the same fit check as `pieces.js`, so the outline and the drop cannot disagree. On `dragend`, the page places a piece that fits.
- The outline shows a fit and no fit by color and by line style: a solid line for a fit and a dashed line for no fit.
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

The `1.` is the link format version. The shared module `share.js` writes and reads the link. It uses fflate 0.8.4 (MIT) for deflate, because the built-in `CompressionStream` is missing in older webviews. `share.js` removes the `guide` before it writes a link, so a link stays small. A test in Node checks the round trip and the size of a large creation.

The share data uses the hash key `c`. The Pebble state uses the keys `p`, `v`, `s`, `pic` and `pending` (D1), so the two do not clash. The part after `#` never goes to the server, so the site never sees the creations.

The page gives the link to the user in the best way that the webview has. If `navigator.share` exists, the page opens the share sheet. If not, the page copies the link with `navigator.clipboard.writeText`, or with `document.execCommand('copy')`. If no copy works, the page shows the link in a text field with the text selected.

Import has two paths:

- The settings page in the Pebble app has an "Import from link" field. The user pastes a link, and the page reads the creation and saves it as a new creation.
- If the page opens with `#c=` and no `p` key, it runs in a normal browser. The page shows a preview, a "Copy link" button and the steps to import in the Pebble app. That page cannot send to the watch, and its localStorage is not the webview storage.

Only `Pebble.openURL` sets the URL in the Pebble app webview, and the phone side never adds `c`. A link that the user taps in a chat app opens the normal browser. An import at page open in the Pebble app is therefore not possible, and this design has no such path.

A share link is untrusted input. `share.js` refuses link data over 64 KB. It inflates in a stream and stops above 512 KB. Then `creation.js` runs all its checks (D16). The page shows the creation name as text only, never as HTML. An import always makes a new creation with a new id and never replaces one.

Alternatives considered:

- Plain base64 with no compression. A large creation gives a link of about 107 KB, which many chat apps cut off.
- The watch picture format in the link. It is small, but it loses the name.
- A deep link into the Pebble app. The Pebble app has no deep link to the settings page of a watchface.
- A share service on the server. Steck has no backend (proposal non-goal).

### D20. The site and the `.pbw` agree through a state version

The site deploys on its own, and a `.pbw` stays on a watch for a long time. An old phone side therefore opens a new page. The state has the version `v` (D1), and the result has the same `v`.

The site supports every state version that a released `.pbw` uses. The page reads `v`, uses the picture format and the settings layout of that version, and answers with the same `v`. If the page gets a `v` that it does not know, it shows "Update the steck watchface" and does not send. The picture has its own version byte (D5), and the watch refuses a version that it does not know (D6).

A change to the state, the settings bytes or the picture format needs a new `v`. The page keeps the code for the old `v`.

Alternatives considered:

- A page per version at its own URL path. It needs no code for old versions in one page, but old pages get no fixes.
- No version. The first format change then breaks every installed watchface.

### D21. Undo and redo in one page session

The page keeps a history of the picture: the piece list, the guide, the grid and the plate color. One user action is one step. A paint stroke, a fill, a drop, a turn, a remove, a split and a join are each one step. A new picture from a photo, a cell size change and a palette snap are also each one step. The history holds 50 steps, and the oldest step drops out. Undo and redo buttons move through the history.

A step holds a full copy of the state. A copy of 2000 pieces is small, so 50 copies cost little memory. The history is in page memory only. A page reload or the open of another creation clears it.

Alternatives considered:

- A list of commands with their reverse. It uses less memory, but each tool needs a correct reverse.
- No undo. A fill or a wrong drop then costs the user real work.

### D22. Edit rules: modes, hand edits and the palette toggle

Photo, place and paint are tools on one picture. A change of mode keeps the pieces. Template mode needs a guide, from a photo or from a starter design, and it keeps the guide in the creation (D16).

A photo picture records a hand change by the user (`source.edited`). The cell size control uses this:

- A photo picture with no hand edits: the page makes the picture again at the new size, with no question.
- A photo picture with hand edits: the page asks first, because the new picture loses the hand edits.
- A hand-built picture: the page asks first, because a new size clears the picture.

The palette toggle never changes placed pieces on its own:

- From Ministeck to full: all pieces keep their colors.
- From full to Ministeck, with only Ministeck colors in the picture: all pieces keep their colors.
- From full to Ministeck, with other colors in the picture: the page asks. On a yes, it snaps those pieces to the nearest Ministeck color. On a no, the full palette stays active.

A photo picture with no hand edits is made again with the new palette, as for the cell size.

Undo (D21) takes back each of these steps.

### D23. The C side gets its table and its tests from the JS modules

The glyph table, the layout rule and the picture decoder exist in JS and in C. Two hand-made copies can drift apart, so the C side takes its data and its test cases from the JS side:

- The script `scripts/gen-digits.mjs` writes `watchface/src/c/digits_table.h` from `digits.js`. A Node test makes the header again and compares it with the file in the repository.
- The decoder and the layout rule live in `watchface/src/c/steck_core.c`, which does not include `pebble.h`. A Node test compiles that file with the host C compiler and a small test program. The test runs the C decoder and the C layout rule on the same inputs as `codec.js` and `digits.js` and compares the results. The layout inputs are all ten grids. The decoder inputs are an empty picture, a full picture, each invalid code and a stream that ends early.

If the machine has no C compiler, the test is skipped with a message.

Alternatives considered:

- A check by eye in the emulator. It finds a wrong glyph, but not a decoder fault on a rare stream.
- Test vectors as files that both sides read. The C side then needs a file reader in the test program, and the host compile already gives a direct comparison.

## Risks / Trade-offs

- [The Pebble app webview has no `<input type="file">` support] → Task 1 is a spike on both phones before the other work. If the file input does not work, stop and decide again with the user before the photo and template modes.
- [A picture above about 2800 pieces does not fit on emery at 3 px] → The page shows the encoded size and blocks the send. The simulation in D5 stays below the limit for photo pictures.
- [The picture uses 3584 of about 4096 persist bytes] → The settings and length keys stay under 64 bytes. New persist data needs a new budget.
- [The webview clears localStorage] → The URL hash also holds the last picture from the phone side (D1). The page can start from that picture.
- [The RGB values do not match the real pieces] → The palette is one data table. A later change can correct it with no code change.
- [Ministeck is a registered brand of Feuchtmann GmbH] → Steck uses the word only for the style and the color names. Steck does not use the logo.
- [The Pebble app JS engine has no `Intl`, or an old `Intl`] → The format from the settings page stays in use. The watch setting is the last fallback, and the user has the override (D15).
- [A catalog design looks like a known commercial kit] → Review each design before it is added. Record the review in the commit message.
- [A chat app cuts a long share link] → The page shows the link length. If the link is long, the page tells the user that some apps cut long links.
- [Touch handling in the Pebble app webview breaks interact.js] → Task 1 tests a drag and a pinch on both phones.
- [The webview has no share sheet and no clipboard access] → Task 1 tests both. The page has a text field as the last fallback (D19).
- [The Pebble app cuts a long hash or close URL] → Task 1 tests a 5 KB hash and a 7 KB result.
- [Slow redraw on emery at 3 px (5016 cells)] → Measure the redraw time on a device. Record it under Findings.
- [The second grid at the commit does not fit in RAM on basalt] → The watch refuses the transfer and keeps the old picture (D6). Measure the free heap on basalt at 3 px and record it under Findings.
- [The time is partly covered by a quick view at 12 px] → The design accepts this (D8). The quick view goes away on its own.

## Migration Plan

Users on chalk and gabbro keep the version that is on their watch. The new version installs only on basalt and emery. Users who update from the hello-world version start with an empty plate and the time always on, until they send a picture.

The site must be live before the `.pbw` is released, because the `.pbw` holds `PAGE_URL`.

To roll back, publish the previous `.pbw` and the previous site.

## Open Questions

- The exact seam color for each Pebble color. Tune it in the emulator.
- The hand-made piece tiling of each digit glyph.

## Findings

## Rollout log
