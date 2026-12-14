# Spec Delta

## Purpose

Defines the steck settings page, where the user builds a Ministeck picture and sends it to the watch. The page offers four ways to build: photo, template, place and paint.

## ADDED Requirements

### Requirement: Open from the Pebble app
If the user opens the steck settings in the Pebble app, the settings page SHALL open. The page SHALL build for the screen size of the active watch. If the phone app does not name the watch, the page SHALL ask the user to choose the watch.

#### Scenario: Open on basalt
- **WHEN** the active watch is basalt and the user opens the steck settings
- **THEN** the settings page opens with a grid for a 144x168 screen

#### Scenario: Open on emery
- **WHEN** the active watch is emery and the user opens the steck settings
- **THEN** the settings page opens with a grid for a 200x228 screen

#### Scenario: Unknown watch
- **WHEN** the phone app gives no watch platform and the user opens the steck settings
- **THEN** the page asks the user to choose basalt or emery before it shows a grid

### Requirement: Old watchface with a new page
The settings page SHALL work with every released version of the steck watchface. The phone side sends a state version, and the page SHALL answer in the format of that version.

#### Scenario: Older watchface
- **WHEN** a watchface with state version 1 opens a page that also knows a newer version
- **THEN** the page sends its result in the format of version 1

#### Scenario: Unknown state version
- **WHEN** the page gets a state version that it does not know
- **THEN** the page tells the user to update the steck watchface
- **AND** the page does not send

### Requirement: Grid size control
The settings page SHALL let the user choose the cell size from the allowed cell sizes. A smaller cell size gives more detail. Before a new cell size removes work that the user did by hand, the page SHALL ask the user to confirm.

#### Scenario: Change the cell size of a photo picture
- **WHEN** the picture came from a photo, has no hand edits, and the user changes the cell size
- **THEN** the page makes the picture again from the same photo at the new cell size

#### Scenario: Change the cell size of a photo picture with hand edits
- **WHEN** the picture came from a photo, the user changed pieces by hand, and the user changes the cell size
- **THEN** the page asks the user to confirm before it makes the picture again
- **AND** a cancel keeps the picture and the cell size

#### Scenario: Change the cell size of a hand-built picture
- **WHEN** the user built the picture by hand and changes the cell size
- **THEN** the page asks the user to confirm before it clears the picture

### Requirement: Palette toggle
The settings page SHALL use the Ministeck palette by default. A toggle SHALL switch to the full Pebble palette and back. The toggle SHALL NOT change the color of a placed piece without a yes from the user.

#### Scenario: Default palette
- **WHEN** the user opens the settings page for the first time
- **THEN** the color choices are the Ministeck palette

#### Scenario: Full palette for a photo
- **WHEN** the user turns on the full palette and makes a picture from a photo
- **THEN** the picture can contain any of the 64 Pebble colors

#### Scenario: Switch to the full palette
- **WHEN** the picture has pieces and the user turns on the full palette
- **THEN** all pieces keep their colors

#### Scenario: Switch back with other colors in the picture
- **WHEN** a hand-built picture has colors outside the Ministeck palette and the user turns off the full palette
- **THEN** the page asks the user to confirm a snap of those pieces to the nearest Ministeck color
- **AND** a cancel keeps the colors and keeps the full palette on

### Requirement: Plate color
The settings page SHALL let the user choose the plate color that empty cells show. The default plate color is white.

#### Scenario: Default plate
- **WHEN** the user starts a new picture
- **THEN** empty cells show white

### Requirement: Photo mode
In photo mode, the user SHALL be able to choose a photo from the phone. The page turns the photo into a Ministeck picture that fills the grid. The picture uses only colors of the active palette and only valid pieces.

#### Scenario: Make a picture from a photo
- **WHEN** the user chooses a photo in photo mode
- **THEN** the page shows a Ministeck picture of the photo that fills the grid
- **AND** every piece in the picture has a valid shape and a color of the active palette

#### Scenario: Photo stays on the phone
- **WHEN** the user chooses a photo
- **THEN** the page keeps a reduced copy of the photo on the phone only
- **AND** the page sends no photo data to a server

### Requirement: Template mode
In template mode, the page SHALL show a picture made from a photo as a guide. The user places the pieces by hand. The guide is not part of the picture that goes to the watch. A saved creation SHALL keep its guide, so that the user can continue the work later.

#### Scenario: Guide views
- **WHEN** the user is in template mode
- **THEN** the user can show the guide under the grid, next to the grid, or as color codes in the cells

#### Scenario: Progress
- **WHEN** the user places a piece that matches the guide in shape, place and color
- **THEN** the count of matching pieces goes up by one

#### Scenario: Wrong piece
- **WHEN** the user places a piece that does not match the guide
- **THEN** the page marks the piece as different from the guide
- **AND** the piece stays in the picture

#### Scenario: Send before the picture is complete
- **WHEN** the picture does not match the guide yet and the user sends it
- **THEN** the watch gets the picture as the user built it

#### Scenario: Continue after another creation
- **WHEN** the user saves a template creation, opens another creation and then opens the template creation again
- **THEN** the page shows the same guide, the same placed pieces and the same count of matching pieces

### Requirement: Place mode
In place mode, the user SHALL choose a color and drag a piece shape from the piece tray onto the grid. The user SHALL be able to drag a placed piece to a new place. If the turned piece fits, a tap on a placed piece SHALL turn it 90 degrees. The remove tool SHALL remove a piece.

#### Scenario: Place a piece
- **WHEN** the user drags a red corner three from the tray and releases it where the piece fits
- **THEN** the picture has a red corner three at that place

#### Scenario: Piece does not fit
- **WHEN** the user releases a piece where it overlaps another piece or goes outside the grid
- **THEN** the page does not place the piece
- **AND** the picture stays as it was

#### Scenario: Move a placed piece
- **WHEN** the user drags a placed piece and releases it where it fits
- **THEN** the piece is at the new place and its old cells are empty

#### Scenario: Turn a placed piece
- **WHEN** the user taps a placed line three and the turned piece fits
- **THEN** the line three turns 90 degrees

#### Scenario: Remove a piece
- **WHEN** the user taps a placed piece with the remove tool
- **THEN** the cells of that piece become empty

### Requirement: Drop outline
While the user drags a piece, the settings page SHALL show an outline of the piece. The outline snaps to the grid cells where the piece will drop. The outline SHALL show a fit and no fit by color and by line style, not by color alone. For touch input, the outline SHALL show above the fingertip, so the finger does not cover it.

#### Scenario: Outline snaps to the grid
- **WHEN** the user drags a piece over the grid
- **THEN** an outline of the piece covers the exact cells where the piece will drop

#### Scenario: Outline shows a fit
- **WHEN** the outline is at a place where the piece fits
- **THEN** the outline shows as a fit, with a solid line

#### Scenario: Outline shows no fit
- **WHEN** the outline overlaps another piece or goes outside the grid
- **THEN** the outline shows as no fit, with a dashed line

#### Scenario: Finger offset
- **WHEN** the user drags a piece with a finger
- **THEN** the outline shows above the fingertip, not under it

#### Scenario: Mouse
- **WHEN** the user drags a piece with a mouse
- **THEN** the outline shows at the pointer, with no offset

#### Scenario: Release outside the grid
- **WHEN** the user releases a dragged piece outside the grid
- **THEN** the drag is canceled and the picture stays as it was

#### Scenario: Turn during a drag
- **WHEN** the user presses the turn button during a drag
- **THEN** the outline and the piece turn 90 degrees, and the drag goes on

#### Scenario: Match in template mode
- **WHEN** the user drags a piece in template mode and the outline matches the guide in shape, place and color
- **THEN** the outline shows that the drop matches the guide

### Requirement: Grid zoom
The settings page SHALL let the user zoom the editor grid with a two-finger pinch and move the zoomed grid with two fingers. A one-finger drag SHALL stay a piece drag or a paint stroke.

#### Scenario: Pinch to zoom
- **WHEN** the user pinches out on the grid
- **THEN** the grid cells show larger, around the point between the two fingers

#### Scenario: Pan
- **WHEN** the grid is zoomed and the user moves two fingers
- **THEN** the visible part of the grid moves with the fingers

#### Scenario: One finger after zoom
- **WHEN** the grid is zoomed and the user drags one finger from the tray
- **THEN** the page drags a piece and does not move the grid

### Requirement: Paint mode
In paint mode, the user SHALL paint cells with a brush, a fill and an eraser. The page cuts the painted cells into valid pieces. Each piece covers cells of one color only.

#### Scenario: Paint and tile
- **WHEN** the user paints a group of cells in one color
- **THEN** the page covers the group with valid pieces of that color

#### Scenario: Fill
- **WHEN** the user uses the fill on a cell
- **THEN** all joined cells with the same color as that cell get the new color

### Requirement: Split and join pieces
The settings page SHALL let the user split a piece into smaller pieces and join touching cells of one color into one piece. A join SHALL give a valid shape only.

#### Scenario: Split a square four
- **WHEN** the user splits a square four
- **THEN** the 4 cells become smaller valid pieces of the same color

#### Scenario: Join into an invalid shape
- **WHEN** the user tries to join 4 cells in a line
- **THEN** the page does not join the cells

### Requirement: Undo and redo
The settings page SHALL let the user undo and redo changes to the picture. One user action is one step, and the page keeps the last 50 steps. The history lasts for one page session.

#### Scenario: Undo a fill
- **WHEN** the user uses the fill and then chooses undo
- **THEN** the picture is as it was before the fill

#### Scenario: Redo
- **WHEN** the user chooses undo and then redo
- **THEN** the picture is as it was before the undo

#### Scenario: Undo a new cell size
- **WHEN** the user changes the cell size, and the page makes or clears the picture, and the user chooses undo
- **THEN** the picture and the cell size are as they were before the change

#### Scenario: New action after an undo
- **WHEN** the user chooses undo and then places a piece
- **THEN** redo is no longer possible

#### Scenario: Page reload
- **WHEN** the user closes the page and opens it again
- **THEN** the picture is restored, and undo has no steps

### Requirement: Piece count
The settings page SHALL show how many pieces of each shape and each color the picture uses.

#### Scenario: Count after a change
- **WHEN** the user adds or removes a piece
- **THEN** the piece count shows the new numbers

### Requirement: Watch preview
The settings page SHALL show a preview of the picture as the watch shows it, with the time in pieces on top.

#### Scenario: Preview with time
- **WHEN** the user turns on the time in the preview
- **THEN** the preview shows the time digits in pieces on the picture
- **AND** the digits have the same place and size as on a watch with no timeline quick view

### Requirement: Always show time setting
The settings page SHALL have an "always show time" switch. The switch is off by default.

#### Scenario: Switch on
- **WHEN** the user turns on "always show time" and sends the settings
- **THEN** the watch shows the time at all times

### Requirement: Time-on-screen duration
The settings page SHALL let the user choose how long the time stays on the screen after a start or a flick. The choices are 1 to 10 seconds in steps of 1 second. The default is 3 seconds.

#### Scenario: Change the duration
- **WHEN** the user chooses 5 seconds and sends the settings
- **THEN** the watch shows the time for 5 seconds after each flick

#### Scenario: Default duration
- **WHEN** the user opens the settings page for the first time
- **THEN** the duration is 3 seconds

### Requirement: Clock format from the phone locale
The settings page and the phone side SHALL read the clock format of the phone locale and send it to the watch. The clock format holds the 12-hour or 24-hour clock and the leading zero of the hour. Each time the phone side starts, it SHALL read the format and send it to the watch after a change. If the phone cannot give a locale format, the phone side SHALL send no format.

#### Scenario: Locale change
- **WHEN** the user changes the phone locale from `en-US` to `nl-NL` and the phone side starts again
- **THEN** the watch gets the 24-hour format with a leading zero

#### Scenario: Preview follows the locale
- **WHEN** the phone locale is `en-US` and the clock format choice is auto
- **THEN** the page preview shows the time in the 12-hour format

#### Scenario: Phone with no locale format
- **WHEN** the JS engine of the phone cannot give the short time format of the locale
- **THEN** the phone side sends no format, and the watch keeps the format that it had

### Requirement: Clock format choice
The settings page SHALL have a clock format control with the choices auto, 12-hour and 24-hour. The default is auto, which follows the phone locale.

#### Scenario: Default choice
- **WHEN** the user opens the settings page for the first time
- **THEN** the clock format choice is auto

#### Scenario: 24-hour choice
- **WHEN** the phone locale is `en-US`, the user chooses 24-hour and sends the settings
- **THEN** the watch shows 14:05 as `14:05`

#### Scenario: Preview follows the choice
- **WHEN** the user chooses 24-hour
- **THEN** the page preview shows the time in the 24-hour format

### Requirement: Saved creations
The settings page SHALL let the user save the current picture as a named creation on the phone, in the creation JSON format. The user SHALL be able to list, open, rename, copy and delete saved creations. The saved creations stay after the page closes.

#### Scenario: Save and open
- **WHEN** the user saves a creation as "Kat", closes the page and opens the page again
- **THEN** the list of saved creations shows "Kat"
- **AND** opening "Kat" shows the same picture

#### Scenario: Copy
- **WHEN** the user copies the saved creation "Kat"
- **THEN** the list shows a second creation with the same picture
- **AND** a change to the copy does not change "Kat"

#### Scenario: Delete
- **WHEN** the user deletes a saved creation and confirms
- **THEN** the creation is no longer in the list

#### Scenario: Storage full
- **WHEN** the phone storage for the page is full and the user saves a creation
- **THEN** the page tells the user that the creation was not saved
- **AND** the current picture stays open

### Requirement: Share by link
The settings page SHALL let the user share a saved creation as a link in the share link format. The page SHALL open the share sheet of the phone or copy the link. If the page can do neither, it SHALL show the link as text that the user can copy. The link data stays in the URL hash and does not go to a server.

#### Scenario: Share a creation
- **WHEN** the user chooses share on the saved creation "Kat"
- **THEN** the page gives a link that holds "Kat" in the URL hash

#### Scenario: No share sheet and no clipboard
- **WHEN** the webview has no share sheet and refuses a copy to the clipboard
- **THEN** the page shows the link in a text field with the text selected

#### Scenario: Long link
- **WHEN** the share link is long
- **THEN** the page shows the link length and tells the user that some apps cut long links

### Requirement: Import from link
The settings page SHALL import a creation from a share link that the user pastes, and SHALL save it as a new creation. If the page opens with a share link in a normal browser, the page SHALL show a preview. It SHALL also show the steps to import the link in the Pebble app.

#### Scenario: Paste a valid link
- **WHEN** the user pastes a valid share link in the import field
- **THEN** the page saves the creation as a new creation and opens it

#### Scenario: Existing creation with the same name
- **WHEN** the user imports a creation with the name of a saved creation
- **THEN** the page saves the import as a new creation and keeps the saved creation

#### Scenario: Import of an own link
- **WHEN** the user imports the share link of a creation that is still in the list
- **THEN** the list shows both creations

#### Scenario: Damaged link
- **WHEN** the user pastes a link with damaged data
- **THEN** the page does not import the creation
- **AND** the page tells the user that the link cannot be read

#### Scenario: Name with HTML
- **WHEN** an imported creation has the name `<img src=x onerror=alert(1)>`
- **THEN** the page shows the name as plain text and runs no script

#### Scenario: Link opened in a normal browser
- **WHEN** a user opens a share link in a normal phone browser
- **THEN** the page shows a preview of the creation, a button to copy the link and the steps to import it in the Pebble app
- **AND** the page shows no send button

### Requirement: Starter catalog
The settings page SHALL offer a starter catalog of original designs. The first design is a penguin. More designs, for example animals and sets of four themed pictures, can come later with no code change. The user can open a design as a picture to edit or as a template guide. The catalog contains no designs copied from commercial kits.

#### Scenario: Open as a picture
- **WHEN** the user opens a starter design as a picture
- **THEN** the picture shows the design, and the user can edit and send it

#### Scenario: Open as a template
- **WHEN** the user opens a starter design as a template
- **THEN** template mode shows the design as the guide on an empty grid

#### Scenario: Fits both watches
- **WHEN** the user opens any starter design on basalt or emery
- **THEN** the full design fits in the grid

### Requirement: Creation on a different grid
The grid size of a design can differ from the current watch grid. A design is a creation, a starter design, the work in progress or the last sent picture. In that case the settings page SHALL place the design centered on the plate. If the design is larger than the grid, the page SHALL offer the largest cell size at which the design fits.

#### Scenario: Smaller design
- **WHEN** the user opens a 24x28 design on emery at 6 px (33x38 cells)
- **THEN** the design shows centered, with empty plate cells around it

#### Scenario: Larger design
- **WHEN** the user opens a 36x42 design on basalt at 6 px (24x28 cells)
- **THEN** the page offers the 4 px cell size, at which the design fits

#### Scenario: Second watch on the same phone
- **WHEN** the user sent a picture to a basalt watch and then opens the settings page for an emery watch
- **THEN** the page shows that picture centered on the emery grid

### Requirement: Work in progress
The settings page SHALL keep the current picture, mode and settings on the phone. If the user opens the page again, the page SHALL restore the picture, the mode and the settings. If the page has no kept work, it SHALL start from the last picture and settings that the phone side holds.

#### Scenario: Close without sending
- **WHEN** the user closes the page without sending and opens it again
- **THEN** the page shows the same picture, mode and settings

#### Scenario: Storage of the page was cleared
- **WHEN** the phone cleared the storage of the page and the user opens the page
- **THEN** the page shows the last picture and settings that the user sent

### Requirement: Send to the watch
If the user chooses to send, the settings page SHALL send the picture and the settings to the watch. The page SHALL NOT send at any other time. If the user cancels, the watch keeps its current picture. If a send did not reach the watch, the page SHALL tell the user at its next open.

#### Scenario: Send
- **WHEN** the user chooses to send a picture within the size limit
- **THEN** the watch shows the new picture

#### Scenario: Cancel
- **WHEN** the user closes the page with cancel
- **THEN** the watch keeps the picture it had

#### Scenario: Picture too detailed
- **WHEN** the encoded picture is over the size limit
- **THEN** the page does not send the picture
- **AND** the page tells the user to choose a larger cell size or fewer pieces

#### Scenario: Watch not in reach
- **WHEN** the user sends a picture and the watch is not connected
- **THEN** the phone side keeps the picture and sends it again at its next start

#### Scenario: Notice after a failed send
- **WHEN** the last send did not reach the watch, or the watch refused the picture, and the user opens the page
- **THEN** the page tells the user that the last send did not reach the watch
- **AND** the user can send again
