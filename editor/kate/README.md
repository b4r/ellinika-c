# Ελληνικά-C for Kate / KSyntaxHighlighting

Generated from `docs/catalog.json` (2,953 usable Greek aliases) and layered over KDE's built-in C syntax via `IncludeRules context="##C"`.
No colors are hard-coded; KDE's default semantic styles and your active theme remain authoritative.

## Install

Copy the XML files into your user KSyntaxHighlighting directory. On a typical Linux desktop:

```sh
mkdir -p ~/.local/share/org.kde.syntax-highlighting/syntax
cp ellinika-c*.xml ~/.local/share/org.kde.syntax-highlighting/syntax/
```

Kate's current documentation also lists platform-specific locations for Flatpak, Snap, Windows and macOS. Restart Kate, or use `reload-highlighting` from Kate's command line after updating an existing definition.

`ellinika-c.xml` is the default C23 profile for `*.ellinika.c` / `*.ελληνικά.c`. K&R, C89, C90, C95, C99, C11, C17 and C2y profiles are available as separate highlighting modes so lifecycle warnings are deterministic. Ordinary `.c` files are intentionally not globally claimed by the syntax definition; choose **Ελληνικά-C (C23)** in Tools → Highlighting or use a Kate document variable when you want a conventional `.c` filename.
