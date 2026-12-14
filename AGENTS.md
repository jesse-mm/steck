# Notes for agents

Start with [README.md](README.md). Planned and live behavior is in
[openspec/](openspec/).

## Running the watchface in the emulator

```sh
cd watchface
pebble build && pebble install --emulator basalt --logs   # or chalk, emery, gabbro
pebble screenshot --emulator basalt shot.png --no-open
pebble emu-time-format --emulator basalt --format 12h      # or 24h
pebble emu-button --emulator basalt click select           # opens the menu; `click back` returns
pebble emu-tap --emulator basalt                           # a wrist flick
```

- Opening the menu closes a watchface. Coming back starts it again (`init()`).
- The watchface reads the 12h/24h format at start and at each new minute. After
  `pebble emu-time-format`, the time changes at the next minute, or at once
  after `pebble install` starts the face again.
- Check every change on all four platforms: basalt and emery are rectangular,
  chalk and gabbro are round.

## Commits

Commit messages are Conventional Commits (`feat(watchface): ...`).
