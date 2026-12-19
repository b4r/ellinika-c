# Ελληνικά-C — Archived validation record

**Target release:** 0.25.0
**Date:** 2026-09-02
**Host:** Linux 6.18.35 x86-64

## Toolchain observed

- Build/default compiler probe: GCC 14.2.0
- C library exposed by probe: glibc 2.41
- Example regression compilers: GCC 14.2.0 and Clang 17.0.0
- Editor runtime exercised natively: Vim 9.1
- Neovim executable on this validation host: not installed; native Neovim execution remains pending

## v0.25 historical C profile matrix

The release suite now validates K&R/C89/C90/C95/C99/C11/C17/C23 profile selection plus the C2y draft/WIP profile. On the current GCC host the exact/compatibility backend probes pass for `gnu89`, `c89`, `c90`, `iso9899:199409`, `c99`, `c11`, `c17` and `c23`; unsupported `c2y` is reported honestly rather than treated as a release failure. Header-age probes cover 15 C90-era headers, 18 through C95, 24 through C99, 29 through C11/C17 and 31 through C23.

The pre-C99 compile regression builds Greek-authored programs under K&R compatibility, C89, C90 and C95, including Greek user-defined identifiers. It also verifies ASCII encoding in preprocessed output, preservation of Greek string contents, K&R old-style function definitions, and rejection of a C99-only `inline` alias when targeting C90.

## v0.24 multi-editor syntax ecosystem

The isolated binary exports the complete generated editor tree and separate Kate, VS Code, Sublime
Text and TextMate packages. The v0.25 release regression requires exact coverage of all **1,543 usable
aliases** across K&R/C89/C90/C95/C99/C11/C17/C23 plus the C2y draft profile, with age-aware
unavailable/deprecated/removed lifecycle overlays, ordinary-C grammar layering and no literal
foreground/background palette.

Validated structurally on this host:

- Kate / KSyntaxHighlighting XML is well-formed and each base alias list exactly equals the catalog;
- VS Code package/grammar JSON parses, the detector JavaScript passes `node --check`, and each
  grammar layers over C scopes;
- Sublime Text 4 syntax YAML parses on the maintainer host, the detector Python byte-compiles, and
  each syntax extends the built-in C syntax;
- TextMate bundle/plist grammars parse and retain `source.c.*` root scopes;
- generated TextMate/Sublime regexes compile under the available Ruby/Onigmo engine;
- `editor all` output byte-matches the source-generated editor tree and individual exports contain
  their required package files.

The VS Code and Sublime helpers content-detect ordinary `.c` files from an Ελληνικά-C include. A
manual profile selection is not reset on save. Kate and TextMate ship dedicated filename/manual
profiles instead of pretending their declarative syntax formats provide the same arbitrary-file
content hook.

These are **generated + structurally validated** packages, not fabricated GUI runtime evidence.
No `kate`, `code`, `subl`, `nvim`, or TextMate executable is present on this Linux validation host;
real-editor feedback remains a separate evidence track. Vim 9.1 remains runtime-proven.

## v0.23.1 installed-runtime detection regression

The Vim regression no longer manually sources `plugin/ellinika-c.vim` before opening the source.
It validates content detection through `ftdetect/`, installs the generated package into a fake
`~/.vim` and starts Vim against a normal `.c` file, and separately validates the plugin fallback
with built-in filetype detection disabled. All paths PASS under the validated Vim 9.1 host.

## v0.23 complete Vim syntax runtime coverage

The old generator correctly listed all 1,543 usable aliases, but the deeper v0.23 audit discovered
that this was not equivalent to actual Vim runtime highlighting. Real Vim 9.1 silently failed to
highlight 125 long UTF-8 Greek aliases when they were emitted with `:syntax keyword`; those names
exceeded the implementation's practical 80-byte keyword boundary.

The generator now emits 1,418 aliases through fast keyword tables and 125 long aliases through
boundary-safe `:syntax match` rules. A generated corpus containing every usable alias is opened in
headless Vim, and the regression requires **1,543/1,543** tokens to resolve to an `ellinikaC*`
syntax group.

The same runtime regression proves:

- Ελληνικά-C header paths receive `ellinikaCHeader`;
- C comments and strings keep their ordinary C syntax regions rather than receiving Greek alias
  groups;
- arbitrary Greek user identifiers remain ordinary/unclassified;
- C23 marks `αρχική_τιμή_ατομικού` removed and C23-deprecated APIs as deprecated;
- `:EllinikaCStandard c17` changes that atomic alias to deprecated while leaving `ctime` ordinary;
- `:EllinikaCStandard c11` restores the atomic alias to its ordinary macro group.

The embedded `editor test` smoke test also covers a >80-byte alias and lifecycle switching, so the
target-native validator can catch this class of regression without the project source tree.

## v0.22 native compiler argument pass-through

The release regression now proves that `compile` accepts real host-compiler arguments that Ελληνικά-C
does not parse itself. A temporary external include directory and macro definition are supplied with
`-I` and `-D`; the compiled Greek program must execute with the expected value. The same arguments are
validated through `preprocess`, and the compile is repeated with those flags after `--`.

A capture compiler separately verifies argv filtering/order: Ελληνικά-C-owned long options disappear,
unknown/native arguments remain consecutive in input order, and an Ελληνικά-C-looking option after
`--` is forwarded rather than consumed.

## v0.21 dependency-free native validation

`platform validate|επικύρωση` is now part of the exact native executable rather than a Python-only
maintainer harness. The release regression requires the isolated binary to emit schema-1 JSON and
human text evidence while recursively exercising its own Greek CLI, feature probes, Unicode lint,
native compiler bridge, compiled-program execution, offline docs, editor package/runtime checks and
project-continuity export.

The JSON report must identify the independently computed SHA-256 of the exact executable under test.
The portable shell and PowerShell validation launchers now call this command directly, so baseline
Windows/macOS/Linux-ARM64 evidence does not require Python to be installed.

`tests/native-validate.py` remains as an independent cross-check. It first runs the built-in validator,
requires `passed=true` and the same executable hash, then performs its own smoke matrix. This preserves
two independently implemented paths rather than replacing one test with a self-assertion.

## v0.21 editor runtime self-test

The new command:

```text
ellinika-c editor test all
ellinika-c επεξεργαστής δοκιμή vim
```

exports the generated runtime to a private temporary directory and runs installed editors headlessly.
On this host:

```text
Vim     PASS (/usr/bin/vim)
Neovim  SKIP (not installed)
```

The Vim path verifies `filetype=ellinika-c`, the Ελληνικά-C syntax marker, generated Greek Type and
Conditional groups, and inherited C indentation. The existing deeper Vim regression still verifies
content-aware `.c` detection, explicit suffix detection, comment false-positive avoidance, function/
statement groups and `:help ellinika-c`.

## v0.21 reproducibility / source-package hardening

A same-source/same-toolchain reproducibility run performs two independent clean builds under different
directory paths and requires byte identity for:

- the native executable;
- `src/generated.inc`;
- `editor/manifest.json` and the Vim/Kate/VS Code/Sublime/TextMate manifests;
- `docs/site/index.html`.

`tools/package.py source` creates deterministic source ZIPs with sorted members and normalized ZIP
timestamps/permissions. The source archive intentionally omits ordinary generated output and is then
extracted/rebuilt/tested as an artifact of its own.

This evidence is explicitly **same-toolchain/environment reproducibility**. It does not assert that
GCC, MSVC and Apple Clang or different libc/SDK versions must produce byte-identical binaries.

## Community integrity / publisher authenticity

The v0.19 fail-closed model remains green: SHA-256 inventories, Git tree cleanliness, exact pinned
signer fingerprints, signed-tree enforcement, tamper rejection, local/offline JSON independence and
trusted-rendering restoration are regression-tested with an ephemeral signed Git repository.

## Full isolated regression scope

The v0.25 suite protects:

- static Linux linkage;
- embedded CLI/manual/search/learning/history/project resources;
- bilingual CLI and Unicode-aware typo suggestions;
- dependency-free exact-binary platform validation and platform-kit export;
- runtime-proven 1,543/1,543 Vim alias highlighting, filetype/lifecycle/indent/help and installed-editor self-test;
- catalog-generated Kate/VS Code/Sublime Text/TextMate packages with exact 1,543-alias structural coverage and K&R/C89/C90/C95/C99/C11/C17/C23/C2y availability/lifecycle profiles;
- machine-readable/cached host capability reports;
- host-aware source portability auditing;
- all standards-facing primary/conditional/historical audits;
- independent standards evolution: C11 15/15, C17 incorporated DRs 54/54, C23 54/54, lifecycle 8 removed / 9 deprecated;
- historical `ATOMIC_VAR_INIT` retained separately from the primary C23 `<stdatomic.h>` audit;
- Unicode lint and no-rewrite invariants;
- native compiler diagnostic preservation plus Greek ELD/ELS teaching layer;
- fail-closed community integrity and pinned publisher authentication;
- binary-generated HTML/man/headers/catalog/project resources;
- translate/explain bridge;
- K&R/C89/C90/C95/C99/C11/C17/C23/C2y standards/host/portability profiles plus historical pre-C99 and C17/C23 compilation, including Greek command/long-option aliases and ordered native compiler pass-through;
- stdbit/stdckdint and tgmath probes;
- every bundled example under GCC and Clang.

## Platform status

Linux x86-64 has formal native evidence and native Vim 9.1 editor-runtime evidence. Windows x86-64/
ARM64, macOS Apple Silicon/Intel and Linux ARM64 remain **not validated** until the same built-in
native evidence matrix passes on those targets, but these additional target runs are now a
non-blocking feedback/evidence track for the Linux-primary release. Neovim runtime execution also
remains pending rather than being inferred from Vim.

## Progress state

The revised Linux-primary v1.0 roadmap is approximately **99% complete / 1% remaining**. The initial
multi-editor syntax set is implemented; the remaining work is real GUI-editor smoke feedback
when those applications are available plus final Linux-primary v1.0 version/package/documentation
polish. Non-Linux native evidence remains valuable but no longer blocks this scope.
