# Spec Delta

## Purpose

Defines the Ministeck rules that steck uses: the grid, the piece shapes, the colors and the picture format. The settings page and the watch both follow these rules.

## ADDED Requirements

### Requirement: Grid of square cells
A picture SHALL be a grid of square cells. One cell size in pixels applies to the full grid. The allowed cell sizes are 3, 4, 6, 8 and 12 pixels. The grid has floor(screen width / cell size) columns and floor(screen height / cell size) rows of the target watch. The grid is centered on the screen.

#### Scenario: Grid size on basalt
- **WHEN** the target watch is basalt (144x168) and the cell size is 4
- **THEN** the grid has 36 columns and 42 rows

#### Scenario: Grid size on emery with a margin
- **WHEN** the target watch is emery (200x228) and the cell size is 8
- **THEN** the grid has 25 columns and 28 rows
- **AND** the grid is centered, with 2 pixels left over at the top and 2 at the bottom

### Requirement: Piece shapes
Each piece SHALL have one of five shapes. A single is 1 cell, and a two is 2 cells in a line. A line three is 3 cells in a line, and a corner three is 3 cells in an L. A square four is 2 by 2 cells. A piece can turn in steps of 90 degrees. This gives 10 placements: 1 single, 2 twos, 2 line threes, 4 corner threes and 1 square four.

#### Scenario: Valid shapes
- **WHEN** a group of joined cells has the outline of one of the 10 placements
- **THEN** the group is a valid piece

#### Scenario: Invalid shape
- **WHEN** a group of joined cells is 4 cells in a line
- **THEN** the group is not a valid piece

### Requirement: Placement rules
Each piece SHALL have exactly one color and SHALL lie fully inside the grid. Two pieces SHALL NOT share a cell. A cell that no piece covers is an empty cell, and it shows the plate color of the picture.

#### Scenario: Overlap
- **WHEN** the user places a piece on a cell that another piece covers
- **THEN** the picture does not contain both pieces on that cell

#### Scenario: Piece outside the grid
- **WHEN** a placement puts a cell of the piece outside the grid
- **THEN** the piece is not placed

#### Scenario: Empty cell
- **WHEN** no piece covers a cell
- **THEN** the cell shows the plate color

### Requirement: Visible piece edges
The rendered picture SHALL show the edge between two touching pieces. This rule applies to pieces of the same color too. Cells inside one piece SHALL show no edge between them.

#### Scenario: Two red pieces side by side
- **WHEN** two red twos touch along one side
- **THEN** the rendered picture shows an edge between the two pieces

#### Scenario: Inside a square four
- **WHEN** a square four is rendered
- **THEN** the 4 cells show as one block with no edge inside it

### Requirement: Ministeck palette
The Ministeck palette SHALL contain the standard Ministeck colors. Each color is snapped to the nearest of the 64 Pebble colors, and colors that snap to the same Pebble color merge into one entry. An entry keeps the Ministeck code and name of each color that it holds. The metallic colors and the glow color are not in the palette.

#### Scenario: Two colors snap together
- **WHEN** two Ministeck colors snap to the same Pebble color
- **THEN** the palette shows one entry for that Pebble color
- **AND** the entry holds the codes and names of both Ministeck colors

#### Scenario: Color name
- **WHEN** the user selects a palette entry
- **THEN** the page shows the Ministeck code and name, for example `31601 A Schwarz`

### Requirement: Full Pebble palette
The full palette SHALL contain all 64 Pebble colors.

#### Scenario: Full palette size
- **WHEN** the full palette is active
- **THEN** the user can choose from 64 colors

### Requirement: Color limit of one picture
A picture that goes to the watch SHALL use at most 63 colors. The limit applies to the piece colors. The plate color does not count.

#### Scenario: Photo with 64 colors
- **WHEN** the page makes a picture from a photo and the result has 64 colors
- **THEN** the page merges the least used color into its nearest color in the picture
- **AND** the picture has 63 colors

#### Scenario: Hand-built picture with 64 colors
- **WHEN** the user built a picture with 64 colors by hand and chooses to send
- **THEN** the picture is not sent
- **AND** the settings page tells the user that a picture can hold at most 63 colors

### Requirement: Picture format size limit
The encoded picture SHALL contain the grid size, the plate color and every piece with its shape, its place and its color. The encoded picture SHALL be at most 3584 bytes, so that it fits in the watch storage. An empty cell costs 4 bits, and a piece costs 10 bits.

#### Scenario: Picture within the limit
- **WHEN** an encoded picture is 3584 bytes or smaller
- **THEN** the phone can send the picture to the watch

#### Scenario: Full picture on the largest grid
- **WHEN** a picture on emery at cell size 3 has 2000 pieces and no empty cell
- **THEN** the encoded picture is 3584 bytes or smaller

#### Scenario: Picture over the limit
- **WHEN** an encoded picture is larger than 3584 bytes
- **THEN** the picture is not sent
- **AND** the settings page tells the user that the picture is too detailed for this watch

#### Scenario: Round trip
- **WHEN** a picture is encoded and then decoded
- **THEN** the decoded picture has the same grid size, plate color, pieces and colors

#### Scenario: Damaged picture data
- **WHEN** encoded picture data has an unknown version, an invalid piece code, a piece outside the grid or an early end
- **THEN** the decoder refuses the data and gives no picture

### Requirement: Creation JSON format
A creation SHALL be stored as one JSON document. The document holds a format name, a format version and a name. It holds the grid (columns, rows, cell size), the plate color and the palette choice. It holds every piece with its shape, turn, position and color. The document can also hold a template guide as a second list of pieces on the same grid. The saved creations and the starter catalog SHALL use the same format.

#### Scenario: Round trip
- **WHEN** a creation is written to JSON and read back
- **THEN** the creation has the same name, grid, plate color, palette choice and pieces

#### Scenario: Round trip with a guide
- **WHEN** a creation with a template guide is written to JSON and read back
- **THEN** the creation has the same guide pieces

### Requirement: Creation JSON is tested at read
The page SHALL refuse a creation JSON with an unknown format version or an invalid piece. The page SHALL refuse a name that is empty or longer than 60 characters. The page SHALL refuse a grid outside the allowed sizes and a color that is not a Pebble color. The same rules apply to the pieces of a template guide.

#### Scenario: Unknown version
- **WHEN** the page reads a creation JSON with a format version that it does not know
- **THEN** the page does not open the creation
- **AND** the page tells the user that the creation is from a newer version of steck

#### Scenario: Invalid pieces
- **WHEN** a creation JSON holds a piece with an invalid shape or an overlap
- **THEN** the page does not open the creation

#### Scenario: Grid outside the allowed sizes
- **WHEN** a creation JSON has a cell size of 5, or more than 66 columns, or more than 76 rows
- **THEN** the page does not open the creation

#### Scenario: Color that is not a Pebble color
- **WHEN** a creation JSON holds a piece with the color `123456`
- **THEN** the page does not open the creation

### Requirement: Share link format
A share link SHALL hold one creation in the URL hash under the key `c`. The value is a link format version, a dot and the compressed creation JSON in base64url. The link data SHALL be at most 64 KB, and the creation JSON after decompression SHALL be at most 512 KB. A share link holds no template guide.

#### Scenario: Round trip
- **WHEN** a creation is written to a share link and read back
- **THEN** the creation has the same name, grid, plate color, palette choice and pieces

#### Scenario: Creation with a guide
- **WHEN** a creation with a template guide is written to a share link and read back
- **THEN** the creation has the same pieces and no guide

#### Scenario: Unknown link version
- **WHEN** a share link has a link format version that the page does not know
- **THEN** the page does not import the creation
- **AND** the page tells the user that the link is from a newer version of steck

#### Scenario: Data too large
- **WHEN** the link data or the decompressed JSON is over its limit
- **THEN** the page does not import the creation
