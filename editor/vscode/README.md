# Ελληνικά-C for Visual Studio Code

Generated from `docs/catalog.json` (3,350 usable Greek aliases).
The extension layers Ελληνικά-C scopes over VS Code's ordinary C TextMate grammar and does not hard-code colors.

## Install

Copy this folder to a VS Code extension directory (for example `~/.vscode/extensions/ellinika-c-1.14.0` on desktop VS Code), then restart VS Code.

Files named `*.ellinika.c` and `*.ελληνικά.c` select Ελληνικά-C directly.  The small extension host also inspects the first 120 lines of ordinary `.c` documents and switches them when it finds an Ελληνικά-C include.

## C edition highlighting

`ellinikaC.standard` defaults to `c23` and controls the profile chosen when an ordinary `.c` file is auto-detected. Run **Ελληνικά-C: Select C Standard** to override the current editor explicitly; that manual choice is not reset on save.
This changes lifecycle coloring only; compilation remains controlled by your compiler invocation.

The eight generated grammars reuse standard TextMate scopes so the active VS Code theme chooses the actual colors. Removed names use `invalid.illegal.removed.ellinika-c`; deprecated names use `invalid.deprecated.ellinika-c`.
