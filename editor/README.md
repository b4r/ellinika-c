# Ελληνικά-C editor integrations

All editor vocabulary is generated from the same authoritative `docs/catalog.json` (3,350 usable aliases). Editor packages may express the semantic categories differently, but they do not maintain independent word lists.

Generated targets:

- Vim / Neovim — native Vim syntax, filetype detection, indentation and help.
- Kate / KSyntaxHighlighting — XML definitions layered over the built-in C syntax.
- Visual Studio Code — extension with TextMate grammars plus ordinary `.c` include detection.
- Sublime Text 4 — inherited C syntax plus ordinary `.c` include detection plugin.
- TextMate — `.tmbundle` with K&R/C89/C90/C95/C99/C11/C17/C23 TextMate grammars.

The default lifecycle profile is C23. Historical/older profiles and the C2y draft profile are generated separately for editors that cannot change a grammar dynamically.
