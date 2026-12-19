# Ελληνικά-C — Archived status

**Version target:** 0.25.0
**Date:** 2026-09-02

## Working now

- One self-contained static Linux x86-64 `ellinika-c` binary.
- Embedded Greek C headers, CLI reference, man pages, searchable static HTML,
  catalog, learning/history material, project continuity bundle, native-validation kit,
  and generated Vim/Neovim, Kate, VS Code, Sublime Text and TextMate editor packages.
- `compile`, `preprocess`, `translate`, `explain`, `learn`, `history`, `standards|πρότυπα`, `features`, `lint`,
  `diagnostics`, `show`, `search`, `header`, `coverage`, `doctor`, `docs`, `man`, `headers`,
  `catalog`, `project`, `export`, `portability|φορητότητα`, `platform|πλατφόρμα`, and
  `editor|επεξεργαστής`.
- C17 default compile mode; K&R/C89/C90/C95/C99/C11/C17/C23 are first-class profiles across standards/host/portability/compile paths; C2y is explicitly draft/WIP.
- Greek API aliases over the actual platform C implementation; libc is not reimplemented.
- Reference: **1,593 entries / 1,543 usable aliases / 50 docs-only entries**.

## Historical C profiles (v0.25)

The profile system now spans K&R, C89, C90, C95, C99, C11, C17 and C23, with C2y kept visible as a draft/WIP target. GCC/Clang mappings are explicit: K&R uses `gnu89` only as a compatibility backend and C95 uses `iso9899:199409`. Pre-C99 Greek source compiles through an ASCII identifier bridge without changing comments/strings, while too-new known vocabulary is rejected at the selected historical boundary. The same profile ages drive editor unavailable/deprecated/removed overlays.

## Multi-editor syntax ecosystem (v0.24)

`tools/build_editors.py` now derives Kate, VS Code, Sublime Text and TextMate packages from the
same catalog/classification model as Vim. Every package covers all **1,543 usable aliases** and has
C11/C17/C23 lifecycle profiles. No literal foreground/background colors are generated.

```text
ellinika-c editor kate ./kate-syntax
ellinika-c editor vscode ./ellinika-c-vscode
ellinika-c editor sublime ./Ellinika-C
ellinika-c editor textmate ./Ellinika-C.tmbundle
ellinika-c editor all ./all-editors
```

Kate XML, VS Code JSON/TextMate grammars, Sublime syntax/plugin files and TextMate plists are
structurally validated in the release suite. JavaScript/Python helpers are syntax-checked and the
TextMate-family regexes are compile-checked when the maintainer host provides the corresponding
interpreter. These checks do **not** substitute for opening the packages in the actual GUI editors;
Vim 9.1 remains the editor with full runtime syntax-engine evidence on the current Linux host.

VS Code and Sublime can inspect ordinary `.c` files for the Ελληνικά-C include. Kate and TextMate
use dedicated `*.ellinika.c` / `*.ελληνικά.c` associations plus manual C11/C17 selection because
their declarative grammar metadata does not provide the same arbitrary-file content hook.

## Vim automatic detection fix (v0.23.1)

The installed runtime now performs ordinary `.c` content detection through Vim's canonical
`ftdetect/` path. A file containing an Ελληνικά-C include should therefore open directly as
`filetype=ellinika-c`; `:setfiletype ellinika-c` is no longer expected for existing source files.
A plugin fallback covers plugin-enabled configurations that deliberately keep `filetype off`, and
new `.c` buffers are rechecked after their first save. Tests include a real fake-home `~/.vim`
installation/startup path rather than manually sourcing the detector.

## Complete Vim syntax highlighting (v0.23)

The Vim generator now distinguishes between what is merely emitted and what Vim can really
highlight. Vim's `:syntax keyword` has an 80-character documented limit whose practical UTF-8
boundary on the validated Vim 9.1 build is 80 bytes. Of the 1,543 usable aliases, 1,418 fit that
fast path and 125 longer Greek aliases are emitted as boundary-safe `:syntax match` rules.

The test suite opens a generated 1,543-line alias corpus under real headless Vim and requires
every alias to resolve to an `ellinikaC*` group. It also verifies that comments/strings keep their
normal C syntax groups and that an arbitrary Greek user identifier remains unclassified.

Lifecycle highlighting defaults to C23 and can be changed globally or per buffer:

```vim
let g:ellinika_c_standard = 'c17'
:EllinikaCStandard c11
:EllinikaCStandard c17
:EllinikaCStandard c23
```

For example, `αρχική_τιμή_ατομικού` is ordinary in C11, deprecated in C17 and removed in C23.
The warning/removal groups link to colorscheme-owned Vim groups; no literal colors are embedded.

## Native compiler argument pass-through (v0.22)

`compile` and `preprocess` no longer maintain an allow-list of native compiler flags. Before `--`,
Ελληνικά-C consumes only its own documented long options; every other argument is forwarded to the
host compiler unchanged and in order. After `--`, every argument is forwarded without interpretation.

```text
ellinika-c compile πρόγραμμα.c -I./include -DDEBUG -O2 -pthread -o πρόγραμμα
ellinika-c compile πρόγραμμα.c --raw-diagnostics -- -fsanitize=address -I./vendor
ellinika-c preprocess πρόγραμμα.c -I./include -DDEBUG
```

This keeps the Ελληνικά-C teaching/header layer small while allowing the installed GCC/Clang/MSVC-style
driver to remain authoritative for its own current and future options. The wrapper still provides its
embedded-header path, UTF-8 handling, standard selection and diagnostic teaching layer.

## Dependency-free native validation (v0.21)

```text
ellinika-c platform validate
ellinika-c platform validate --json
ellinika-c platform validate --output PLATFORM-VALIDATION.json --text PLATFORM-VALIDATION.txt
ellinika-c πλατφόρμα επικύρωση --έξοδος ... --κείμενο ...
```

The exact executable resolves and hashes itself, then recursively exercises Greek CLI arguments,
`doctor`, host feature JSON, Unicode lint, native compilation through Greek command/options,
execution of the compiled smoke program, offline documentation export, editor export/runtime tests
for installed editors, and project-continuity export. The report uses the same embedded
`platform-validation.schema.json` contract as the older Python harness.

Python is no longer a target prerequisite for the baseline validation kit. The retained
`native-validate.py` is an independent maintainer cross-check and verifies that the built-in
validator names the same executable SHA-256.

## Vim / Neovim tooling

```text
ellinika-c editor vim ~/.vim
ellinika-c editor nvim ~/.config/nvim
ellinika-c editor test all
ellinika-c επεξεργαστής δοκιμή vim
```

The exported runtime contains filetype detection, syntax, ftplugin, C-derived indentation,
help tags and a manifest. Syntax is generated from `docs/catalog.json` and runtime-proven for all
**1,543 usable aliases** with no hard-coded colors.

On the Linux release host, real Vim 9.1 passes both the full regression and the new binary-side
`editor test` command. Neovim is still not installed here, so it is explicitly reported as `SKIP`
and remains unvalidated rather than being inferred from Vim compatibility.

## Reproducibility/release hardening (v0.21)

- `make clean` removes all ordinary generated resources (`build`, generated include/man/HTML,
  editor runtime and `src/generated.inc`).
- `make reproducible` performs two independent clean builds in different directories and compares
  the executable, generated resource blob, Vim manifest and generated HTML index byte-for-byte.
- `tools/package.py source OUT.zip` creates a deterministic clean source archive with normalized
  member order, timestamp and permission metadata.
- `make release-check` combines the isolated behavioral suite with the reproducible-build check.

The reproducibility evidence is intentionally scoped to **same source + same toolchain + same
host/environment**. It is not a claim that GCC, MSVC and Apple Clang must emit identical binaries.

## Documentation UX and layered notes

- HTML uses a PHP-manual-like reading rhythm with System/Light/Dark theme controls.
- `docs install/list/path/update/verify/status/rehash` supports local/community JSON notes outside the binary.
- Community Git packs are integrity-checked and optionally bound to a locally pinned signer fingerprint.
- Installed packs are visibly labeled and never replace canonical reference material.
- Commands/long options accept Greek and English Ελληνικά-C-owned aliases.
- Fuzzy suggestions cover mistyped commands, catalog names and source-local identifiers without auto-execution.
- `progress|πρόοδος` reports the weighted 1.0 roadmap estimate (currently ~1% remaining under the revised Linux-primary scope).

## Host feature / portability state

`features` compile-probes all 31 standard headers and selected language/API facilities and can emit
stable JSON/cache snapshots. `portability|φορητότητα` reuses that model for ELP001-ELP004 findings.
A successful probe means only that the local toolchain accepted the tested fragment in that mode.

## Platform validation

- Linux x86-64: **validated** with exact-binary native evidence; built-in and independent Python
  validators agree on the release-binary SHA-256.
- Windows x86-64: preflight only in this environment; `clang-cl` target exists but Windows SDK/CRT
  headers are absent.
- Windows ARM64: not yet validated.
- Linux ARM64: not yet validated.
- macOS Apple Silicon: not yet validated.
- macOS Intel: not yet validated.
- Vim 9.1: native editor runtime validated on Linux x86-64.
- Neovim: package export available, native runtime validation pending.

## Standards/reference state

All 31 C23 standard headers have independent primary manifests. Historical/legacy/conditional
surfaces remain separate and are deliberately retained. The separate edition-history audit records
C11 15/15 major changes, C17 54/54 incorporated defect reports (with no major edition changes),
C23 54/54 major changes, and C23 lifecycle groups at 8/8 removed plus 9/9 deprecated.

`αρχική_τιμή_ατομικού → ATOMIC_VAR_INIT` is retained in a separate 1/1 historical
`<stdatomic.h>` profile (C11 available, C17 deprecated, C23 removed), while the primary C23
`<stdatomic.h>` audit remains 88/88. `features` and `portability` accept c11/c17/c23; the C11
capability report intentionally omits C23-only headers/APIs such as `<stdbit.h>` and
`<stdckdint.h>`. Unicode source behavior stays frozen at Unicode 15.1.0 until an explicit
release-level table update.

## Current v1.0 estimate

Approximately **99% complete / 1% remaining** under the revised Linux-primary v1.0 scope. Real
Windows/macOS/ARM64 evidence remains valuable but non-blocking. The initial multi-editor set
is generated and structurally validated; the remaining release work is actual GUI-editor smoke
feedback as environments become available plus final v1.0 documentation/version/package review.
