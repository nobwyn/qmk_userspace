# QMK keyboard firmware workspace

This repo is a QMK **userspace**: it holds only my keymaps and user code. The full QMK
firmware source lives in `$QMK_HOME` (`/home/qmk/qmk_firmware`), and builds overlay this repo on top of it.

## Layout
- `keyboards/<keyboard>/keymaps/<keymap>/`: keymaps (`keymap.c` or `keymap.json`, `config.h`, `rules.mk`)
- `users/<name>/`: shared user code used by several keymaps
- `qmk.json`: list of build targets for `qmk userspace-compile`
- `$QMK_HOME`: upstream firmware. Read it for reference (drivers, keycodes, keyboard
  definitions in `keyboards/`, docs in `docs/`), but **don't edit it**. Changes there are not
  part of this repo and are lost when the volume is recreated.

## Commands
- Build one target: `qmk compile -kb <keyboard> -km <keymap>`
- Build all targets in qmk.json: `qmk userspace-compile`
- Register a target: `qmk userspace-add -kb <keyboard> -km <keymap>`
- Start a new keymap: `qmk new-keymap -kb <keyboard> -km <keymap>`
- Lint: `qmk lint -kb <keyboard> -km <keymap>`
- Format C code: `qmk format-c <files>`
- IntelliSense: `qmk compile --compiledb -kb <keyboard> -km <keymap>` (writes compile_commands.json for clangd)
- List keyboards: `qmk list-keyboards | grep <name>`

Build output (`.hex`, `.bin`, `.uf2`) goes to the root of this repo.

## Rules
- After any change, run `qmk compile` for the affected keyboard and fix errors and warnings before finishing.
- Prefer QMK's documented features (layers, tap dance, combos, `process_record_user`) over custom hacks.
  Check `$QMK_HOME/docs/` for the current API, because QMK APIs change between releases.
- Flashing is done by me on the host (QMK Toolbox or `qmk flash`). Don't try to flash from the container.
- Git (commits, branches, pushes) is done by me outside the devcontainer. Don't run git commands
  that change the repo, and don't suggest committing or mention uncommitted changes.
  Read-only git (`git diff`, `git log`, `git status`) for inspecting changes is fine.
