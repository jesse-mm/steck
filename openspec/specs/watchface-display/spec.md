# watchface-display Specification

## Purpose

Defines what the steck watchface shows on the watch screen and how that content stays correct and readable on every supported Pebble platform.

Design and history: [openspec/changes/archive/2026-12-14-add-hello-watchface/design.md](../../changes/archive/2026-12-14-add-hello-watchface/design.md)

## Requirements

### Requirement: Supported platforms
The watchface SHALL install and run as a watchface on the basalt (144x168), chalk (180x180 round), emery (200x228) and gabbro (260x260 round) platforms.

#### Scenario: Install on each platform
- **WHEN** the developer installs the watchface in the emulator for basalt, chalk, emery or gabbro
- **THEN** the watchface starts without errors and shows its content on that platform

#### Scenario: Watchface in the watch menu
- **WHEN** the user opens the list of watchfaces on the watch
- **THEN** the list shows the steck watchface as a watchface, not as an app

### Requirement: Current time
The watchface SHALL show the current time in hours and minutes.

#### Scenario: Time at start
- **WHEN** the watchface starts
- **THEN** the screen shows the current time immediately

#### Scenario: Time at a new minute
- **WHEN** the watch clock goes to a new minute
- **THEN** the screen shows the new time

### Requirement: Clock format follows the watch
The watchface SHALL show the time in the 24-hour or 12-hour format that the user selected in the watch settings.

#### Scenario: 24-hour format
- **WHEN** the watch uses the 24-hour format and the time is 14:05
- **THEN** the screen shows `14:05`

#### Scenario: 12-hour format
- **WHEN** the watch uses the 12-hour format and the time is 14:05
- **THEN** the screen shows `2:05`

### Requirement: Greeting text
The watchface SHALL show the text `Hello, world` together with the time.

#### Scenario: Greeting visible
- **WHEN** the watchface shows the time
- **THEN** the screen also shows `Hello, world`

### Requirement: Content fits the screen
The watchface SHALL show the time and the greeting centered and complete inside the visible area of rectangular and round screens.

#### Scenario: Round screen
- **WHEN** the watchface runs on chalk or gabbro
- **THEN** no part of the time or the greeting is cut off by the round edge

#### Scenario: Rectangular screen
- **WHEN** the watchface runs on basalt or emery
- **THEN** the time and the greeting are centered horizontally and fully visible
