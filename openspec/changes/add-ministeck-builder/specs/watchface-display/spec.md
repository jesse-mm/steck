# Spec Delta

## MODIFIED Requirements

### Requirement: Supported platforms
The watchface SHALL install and run as a watchface on the basalt (144x168) and emery (200x228) platforms.

#### Scenario: Install on each platform
- **WHEN** the developer installs the watchface in the emulator for basalt or emery
- **THEN** the watchface starts without errors and shows its content on that platform

#### Scenario: Watchface in the watch menu
- **WHEN** the user opens the list of watchfaces on the watch
- **THEN** the list shows the steck watchface as a watchface, not as an app

### Requirement: Current time
The watchface SHALL show the current time in hours and minutes, drawn in Ministeck pieces on top of the picture. After the watchface starts or after a wrist flick, the time is visible for the time-on-screen duration from the settings. The default duration is 3 seconds. If the "always show time" setting is on, the time is visible at all times.

#### Scenario: Time at start
- **WHEN** the watchface starts and the duration is 3 seconds
- **THEN** the screen shows the current time immediately
- **AND** the time goes away after 3 seconds

#### Scenario: Time after a flick
- **WHEN** the duration is 5 seconds and the user flicks the wrist while the time is not visible
- **THEN** the screen shows the current time for 5 seconds

#### Scenario: Flick while the time is visible
- **WHEN** the user flicks the wrist and the time is visible
- **THEN** the time stays visible for the full duration from the new flick

#### Scenario: Time at a new minute
- **WHEN** the time is visible and the watch clock goes to a new minute
- **THEN** the screen shows the new time

#### Scenario: Always show time
- **WHEN** the "always show time" setting is on
- **THEN** the screen shows the current time at all times

## ADDED Requirements

### Requirement: Clock format follows the phone locale
The watchface SHALL show the time in the clock format of the phone locale, as the phone side sends it. The format sets the 12-hour or 24-hour clock and the leading zero of the hour. The time shows no AM or PM mark. If the watch has no format from the phone yet, the watchface SHALL use the 12-hour or 24-hour setting of the watch.

If the user chose 12-hour or 24-hour in the settings page, that choice SHALL set the clock in place of the locale. The leading zero still follows the locale.

#### Scenario: Dutch locale
- **WHEN** the phone locale is `nl-NL`, the clock format choice is auto and the time is 09:05
- **THEN** the screen shows `09:05`

#### Scenario: US locale
- **WHEN** the phone locale is `en-US`, the clock format choice is auto and the time is 14:05
- **THEN** the screen shows `2:05`

#### Scenario: Japanese locale
- **WHEN** the phone locale is `ja-JP`, the clock format choice is auto and the time is 09:05
- **THEN** the screen shows `9:05`

#### Scenario: No format from the phone yet
- **WHEN** the watch has no clock format from the phone and the watch uses the 24-hour format
- **THEN** the screen shows the time in the 24-hour format

#### Scenario: 24-hour choice in a 12-hour locale
- **WHEN** the phone locale is `en-US`, the clock format choice is 24-hour and the time is 14:05
- **THEN** the screen shows `14:05`

#### Scenario: 12-hour choice in a 24-hour locale
- **WHEN** the phone locale is `nl-NL`, the clock format choice is 12-hour and the time is 14:05
- **THEN** the screen shows `02:05`

#### Scenario: New locale format keeps the other settings
- **WHEN** the watch gets only a new locale format from the phone
- **THEN** the duration, the "always show time" setting and the clock format choice stay as they were

### Requirement: Time fits the screen
The watchface SHALL show the time digits centered and complete inside the visible area of the screen. If a timeline quick view leaves too few rows for the time at scale 1, the watchface SHALL keep the time at its full-screen place.

#### Scenario: Rectangular screen
- **WHEN** the watchface runs on basalt or emery
- **THEN** the time digits are centered horizontally and fully visible

#### Scenario: Timeline quick view with room for the time
- **WHEN** a timeline quick view covers the bottom of the screen and the time fits in the rows that stay fully visible
- **THEN** the time digits are centered and fully visible in those rows

#### Scenario: Timeline quick view with no room for the time
- **WHEN** the watch is basalt, the cell size is 12 and a timeline quick view covers the bottom of the screen
- **THEN** the time stays at its full-screen place
- **AND** the quick view covers a part of the time

### Requirement: Ministeck picture
The watchface SHALL fill the screen with the stored Ministeck picture. Each piece shows in its color, and empty cells show the plate color. The edges between pieces are visible.

#### Scenario: Picture at start
- **WHEN** the watchface starts and a picture is stored
- **THEN** the screen shows the stored picture

#### Scenario: New picture
- **WHEN** the watch gets a new picture from the phone
- **THEN** the screen shows the new picture without a restart of the watchface

### Requirement: Picture survives a restart
The watch SHALL store the last picture and settings that it received. The stored picture SHALL stay after the watchface closes and starts again.

#### Scenario: Back from the menu
- **WHEN** the user opens the watch menu and goes back to the watchface
- **THEN** the screen shows the same picture as before

### Requirement: Safe picture transfer
If the full picture arrived and the picture is valid for this watch, the watch SHALL accept the new picture. In every other case the watch SHALL keep its current picture. The watch SHALL report to the phone side that it stored or refused the picture. The watch SHALL never show or store a mix of two pictures.

#### Scenario: Transfer stops
- **WHEN** the phone side stops in the middle of a transfer
- **THEN** the screen keeps the picture that it had

#### Scenario: Picture for another watch
- **WHEN** an emery watch gets a picture with the grid of basalt
- **THEN** the watch refuses the picture and keeps the picture that it had
- **AND** the watch tells the phone side that it refused the picture

#### Scenario: Damaged picture
- **WHEN** the watch gets picture data with an invalid piece code
- **THEN** the watch refuses the picture and keeps the picture that it had

#### Scenario: Stored picture
- **WHEN** the watch stored a full and valid picture
- **THEN** the watch tells the phone side that it stored the picture

#### Scenario: Watchface closes during the write
- **WHEN** the watchface closes while it writes a new picture to its storage
- **THEN** the next start shows the "no picture" state, not parts of two pictures

### Requirement: No picture yet
If no picture is stored, the watchface SHALL show an empty plate and SHALL show the time at all times.

#### Scenario: First install
- **WHEN** the watchface starts for the first time after installation
- **THEN** the screen shows an empty plate with the current time

### Requirement: Time digits in pieces
The watchface SHALL draw each time digit as a fixed shape of 3 by 5 digit cells, built from valid Ministeck pieces. Each digit cell is a block of s by s grid cells. The digits sit on a flat backing plate with no edges. The plate covers the digits, the gaps between them and one grid cell on each side.

#### Scenario: Digit built from pieces
- **WHEN** the time shows the digit 1
- **THEN** the digit is made of valid pieces with visible edges between them

#### Scenario: Readable on a busy picture
- **WHEN** the time shows on top of the picture
- **THEN** the digits and their backing plate cover the picture under them

#### Scenario: Same plate for a short time
- **WHEN** the time changes from `9:59` to `10:00`
- **THEN** the digit size and the plate size stay the same

### Requirement: Time digit layout
The watchface SHALL show the time in one row with the largest scale s from 1 to 3 that fits the grid. If one row does not fit at scale 1, the watchface SHALL show the hours above the minutes with the largest scale that fits.

A gap of one digit cell lies between two digits, and on each side of the colon. One row is 17s + 2 grid cells wide and 5s + 2 grid cells high. Two rows are 7s + 2 grid cells wide and 11s + 2 grid cells high. The layout sits on whole grid cells.

#### Scenario: One row on basalt at cell size 4
- **WHEN** the watch is basalt and the cell size is 4
- **THEN** the time shows in one row at scale 2

#### Scenario: Two rows on basalt at cell size 12
- **WHEN** the watch is basalt and the cell size is 12
- **THEN** the hours show above the minutes at scale 1

#### Scenario: Two rows on basalt at cell size 8
- **WHEN** the watch is basalt and the cell size is 8, with 18 columns
- **THEN** the hours show above the minutes at scale 1, because one row needs 19 columns

#### Scenario: Largest scale on emery at cell size 3
- **WHEN** the watch is emery and the cell size is 3
- **THEN** the time shows in one row at scale 3

## REMOVED Requirements

### Requirement: Greeting text
**Reason**: The Ministeck picture replaces the "Hello, world" text.
**Migration**: None. Users see their picture instead of the text.

### Requirement: Content fits the screen
**Reason**: Steck no longer supports round screens, and the greeting goes away. The requirement "Time fits the screen" replaces this requirement.
**Migration**: None. Chalk and gabbro users can no longer install steck.

### Requirement: Clock format follows the watch
**Reason**: The clock format now comes from the phone locale. The requirement "Clock format follows the phone locale" replaces this requirement.
**Migration**: None. Before the phone sends a format, the watch setting still applies.
