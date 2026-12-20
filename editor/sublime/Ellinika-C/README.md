# Ελληνικά-C for Sublime Text 4

Generated from `docs/catalog.json` (3,315 usable aliases). The syntax definitions inherit Sublime Text's built-in C grammar and prepend Ελληνικά-C semantic scopes; no colors are hard-coded.

## Install

Copy this whole `Ellinika-C` directory into Sublime Text's `Packages` directory. The package name must remain `Ellinika-C` because the tiny auto-detection plugin refers to that package path.

`*.ellinika.c` / `*.ελληνικά.c` use the C23 syntax directly. The plugin also inspects ordinary `.c` files for an Ελληνικά-C include. Set `standard` in `Ellinika-C.sublime-settings` to any of `knr`, `c89`, `c90`, `c95`, `c99`, `c11`, `c17`, `c23`, or `c2y` for newly auto-detected ordinary `.c` files; commands are also provided to switch the current view's lifecycle profile, and an explicit switch is not reset on save.

This package targets Sublime Text 4 because syntax inheritance via `extends` is used.
