# Changelog

## 1.15.0 — Time, files and concurrency

- Add 289 C++ library names and 73 optional method names. Each has a full and short Greek spelling. Include 170 new bilingual reference programs and 22 new method examples.
- Group the guides for atomic operations, calendars and filesystem paths by task. Check 337 more header and name combinations against 14 independent lists.
- Show a bilingual description and example command for individual method lookups. Explain Greek method calls after the optional header, including calls through pointers. Keep the example's C++ mode separate from source portability warnings.

## 1.14.0 — Text, streams and error handling

- Add 232 C++ library names, each with a full and short Greek spelling. Include 149 paired examples for strings, streams, numeric conversion, error handling, optional values, variants, tuples, comparisons, concepts and callable objects.
- Add 48 optional method names and 12 paired examples. Link header guides to the relevant programs, group examples by task and display each example’s C++ mode in the method table and search results.
- Preserve explicit alternative headers on translation back to C++. For example, using `std::get` with `<variant>` no longer adds `<tuple>`. Test both spelling styles and scoped enumerators.
- Check 336 more header and name combinations in 25 independent inventories.

## 1.13.0 — C library names in C++

- Add 414 C++ library names with full and short Greek spellings and 198 paired examples for math, character handling, text conversion, streams, memory, time and other C compatibility facilities.
- Link 471 corresponding C and C++ entries in both directions in each edition. Revise 86 Greek summaries and group the math functions by use and precision.
- List shared names under each applicable header, including the two meanings of `std::remove`. Check 16 additional header inventories against the C++23 working draft.

## 1.12.0 — Windows ZIP downloads and C++ vocabulary

- Package both Windows architectures as ZIP files. Keep tar.gz for Linux, Linux with musl and macOS. Check the contents of all eight archives and generate SHA256SUMS before publishing.
- Add 324 C++ library names with full and short Greek spellings and 177 bilingual example pairs. Cover type traits, iterators, smart pointers, concepts, containers and polymorphic allocators. Check 231 names from the C++23 type traits synopsis.
- Add 43 optional method names and 14 examples covering all 80 methods. Use `cpp .release --example` or `cpp .release --example=en` and follow each method to its example in either edition of the manual.

## 1.11.0 — Standard algorithms and numeric types

- Add 201 pairs of full and short Greek names and 201 bilingual C++ examples. Cover the iterator and range forms of standard algorithms, numeric operations, bit operations, mathematical constants and integer types.
- Browse names with `cpp --header [HEADER] [--std MODE]` or `συνσυν --κεφαλίδα [HEADER] [--πρότυπο MODE]`. Compare related algorithms by task in both editions.
- Check 272 names against independent lists. Show the use of each name and explain the return behavior of 218 entries.
- Isolate names with the same spelling in different namespaces in compiler checks. Support the extra include for `std::ranges::iota` on GCC 14. Check partial C++23 implementations before running examples.

## 1.10.0 — C++ header guides and Greek member calls

- Add 107 bilingual C++ header guides with practice tasks. Extend the library catalog from 171 to 412 names and document the reserved status of register.
- Translate nested names such as std::chrono::seconds and std::filesystem::path. Add 37 optional method spellings with long and short forms and select receivers with --members.
- Probe each header independently of its mapped declarations. Report unavailable C++23 facilities and provide strict compiler checks.
- Add 11 optional C11 Annex K string and memory functions. Track fallback executions separately from native checks.

## 1.9.0 — Full catalog examples and C++ host checks

- Add 50 C example pairs and 17 header exercises. Every catalog entry now has a paired example and every C header guide has a practice section.
- Add 32 C++ library names and 24 programs. Give all 94 C++ language names their own reference pages. Search for `c++ auto` to distinguish type deduction from C storage duration.
- List C++ modes with `standards` and check language features, headers and declarations with `features`. Keep `portability` available without a compiler.
- Export examples with `show NAME --example` and `cpp NAME --example=en`. Honor exact C spelling before normalized searches, including PRIx32 and PRIX32.
- Keep module and import declarations intact during translation. Verify both Greek spelling styles with a GCC module consumer.

## 1.8.0 — C++ source tools and modern library examples

- Extend `explain`, `lint` and `portability` to C++ sources and headers. Report the first use of a known name that needs a newer C++ mode.
- Add 45 mappings and 12 paired programs for C++17, C++20 and C++23. Keep C++17 as the default. Only enable newer macros in the matching or a later mode.
- Show minimum modes in both manuals, search and CLI lookup. Add examples for integer parsing, references, concepts, spans, bit operations and value-or-error results.
- Preserve C++ identifiers that resemble C-only decimal helpers. Handle quoted content in raw strings and continued line comments during lint checks. Include C2y and C++ profiles in the portability schema.

## 1.7.1 — Compiler lookup and translation fixes

- Find GCC One beside the running CLI even when invoked from another folder. Honor `CC` and `CXX` first and report an invalid explicit selection. Fall back to the system search path when no override or companion is available.
- Apply `--short` and `--full` to existing Greek names in C and C++, including namespace prefixes, legacy aliases and literal helpers.
- Restore native header imports in place when translating C wrapper includes. Preserve conditional branches, comments and continued include lines.
- Add compiler discovery tests, a full translation check for the reference examples, and a manual Linux validation workflow that exercises editor runtimes and community signatures.

## 1.7.0 — Translate C and C++ in both directions

- Added conventional C and C++ to Greek translation, including qualified `std::` names and optional `--short` spellings. Greek source still translates to conventional code. Use `--to greek` or `--to english` for mixed files.
- Added a vocabulary header for translated C files that retains the original include choices. Translation leaves comments and strings intact and refuses to overwrite the input.
- Aligned the bilingual help, removed the duplicate coverage entry and added compiler selection, translation and C++20 examples to both quick starts.
- Added `make test-translate` and release-binary checks for translated C and C++ programs.

## 1.6.0 — Release helpers and C++ examples

- Added `make help` and a short command guide after a default build. `make bump` previews versions. Explicit bumps update the catalog and regenerate resources.
- Added optional Git reminders for the staged version and mismatched tags. `make tag-preview` checks the committed version and `make tag` creates a local annotated tag.
- Added 25 C++ library names with full and short Greek spellings and nine paired examples. These cover bit sets, numeric limits, fractions, variant values and algorithms.
- Added release workflow tests in a temporary Git repository and release instructions in both languages.

## 1.5.0 — Full and short Greek C++ names

- Added 62 standard library names for a total of 85, each with a full and a short spelling. Both namespace forms combine with either spelling. Unqualified names remain available.
- Added 13 C keyword shortcuts, 12 of them shared with C++, and 10 additional C++ keyword and specifier shortcuts.
- Added English and Greek member pages with independent spelling selectors, a lesson mixing all four forms of `std::cout` and 22 more runnable example pairs.
- Updated CLI lookup and offline search. Tests cover each qualified combination and both versions of each example.

## 1.4.0 — Greek namespace and numeric literals

- Added `τυπ::` and `τυπική_βιβλιοθήκη::` for C++ library names, with 12 additional library mappings and three new paired examples. The earlier unqualified spellings continue to work.
- Added Greek spellings for hexadecimal, octal and binary integers in C and C++, plus the optional C decimal suffixes DF, DD and DL. Added CLI lookup and a bilingual guide.
- Updated 19 Greek examples and expanded the `quantum` example to compare the scale of `1.0DD` and `1.00DD`.

## 1.3.0 — C++ starter vocabulary and one bilingual manual

- Added separate Greek C++ headers with 89 mappings and 46 short forms. The driver selects C++17 by suffix and accepts explicit C++17, C++20 and C++23 modes.
- Added five paired examples in both languages and a searchable C++ vocabulary. The C tools and 3,315 C spellings retain their existing scope.
- Removed the duplicate HTML generator, obsolete root pages and two superseded validation reports. Both localized editions, the source register, the changelog and C standards history remain available.

## 1.2.0 — Short names and worked examples

- Added 362 Greek shorthand aliases while preserving the previous 2,953 spellings. All 196 integer format macros have short names, including `διάβ_16_γ32` for `SCNxFAST32`.
- Added 352 paired examples and a bilingual guide to reading and printing integers. The examples distinguish fixed widths, minimum widths and fast integer types.

## 1.1.1 — Linux packaging

- Added separate static musl builds for Linux AMD64 and ARM64 to the GitHub Actions build and release workflow. The six existing archive names are unchanged.

## 1.1.0 — Greek names and release version checks

- Added 258 all-Greek spellings and seven bitwise abbreviations, preserving all 2,688 earlier aliases. Six additional reference-only terms now have all-Greek names.
- Updated the bilingual reference, bitwise examples, search, translation and editor support. Header generation now stages files before replacement.
- Unified the version shown by the executable, offline manuals and editor packages. Numbered GitHub release tags must agree with the catalog, including any prerelease suffix.

## 1.0.0 — Published GitHub baseline

The project owner published this version on GitHub. Earlier source snapshots
still displayed 0.25.0. Earlier changes are listed below.

## 0.25.0 — Historical C profiles + pre-C99 Greek source bridge

- Added shared first-class profiles for K&R, C89, C90, C95, C99, C11, C17 and C23; C2y is explicitly draft/work-in-progress.
- Mapped GCC/Clang modes factually: K&R uses `gnu89` only as a compatibility backend; C95 uses `iso9899:199409`; no fictitious `-std=knr` mode is claimed.
- Extended `standards`, `features`, `portability`, `compile` and `preprocess` to the full profile set.
- Added a pre-C99 translation bridge that converts Greek aliases and user identifiers to compiler-safe ASCII while preserving comments/string contents and original diagnostic line mapping.
- Rejects known vocabulary newer than the selected profile before native compilation.
- Extended Vim, Kate, VS Code, Sublime Text and TextMate generation to all profiles and highlights not-yet-available vocabulary separately from deprecated/removed vocabulary.

## 0.24.0 — Generated syntax ecosystem: Kate, VS Code, Sublime Text, TextMate

- Adds one shared multi-editor generator (`tools/build_editors.py`) that reuses the exact semantic
  classifier and C11/C17/C23 lifecycle metadata already proven by the Vim generator.
- Generates all **1,543 usable aliases** for Kate/KSyntaxHighlighting, Visual Studio Code,
  Sublime Text 4 and TextMate without maintaining independent vocabulary lists.
- Kate receives C11/C17/C23 XML definitions layered over KDE's built-in C rules and theme-owned
  semantic styles; C23 owns `*.ellinika.c` / `*.ελληνικά.c`.
- VS Code receives C11/C17/C23 TextMate JSON grammars plus a small extension that content-detects
  ordinary `.c` files in the first 120 lines. Explicit per-editor standard selection is not reset
  on save.
- Sublime Text 4 receives inherited C syntaxes, ordinary `.c` include detection and commands for
  C11/C17/C23 lifecycle profiles; explicit profile changes survive saves.
- TextMate receives a `.tmbundle` containing C11/C17/C23 plist grammars. The root scope remains
  under `source.c` so ordinary C scope selectors remain meaningful.
- No editor package hard-codes foreground/background colors. Removed/deprecated names use each
  editor ecosystem's semantic warning/error conventions where available.
- Adds `ellinika-c editor kate|vscode|sublime|textmate|all [DIR]`; all editor packages are embedded
  in the self-contained binary and can be regenerated without a source checkout.
- Adds structural regression for exact 1,543-alias coverage, lifecycle counts, JSON/XML/plist
  parsing, C-grammar inheritance, package export equality, JavaScript/Python syntax checks and
  Oniguruma-compatible regex compilation. Vim remains the runtime-proven reference editor; the new
  GUI integrations are reported as generated/structurally validated until run in their real hosts.

## 0.23.1 — Vim automatic filetype detection fix

- Moves ordinary `.c` content detection into Vim's canonical `ftdetect/` startup path so an
  Ελληνικά-C include automatically selects `filetype=ellinika-c` without manually sourcing a plugin.
- Retains a plugin-side fallback for plugin-enabled Vim configurations that explicitly disable
  built-in filetype detection.
- Re-runs detection after `BufWritePost`, so a newly created `.c` file can become Ελληνικά-C after
  its include is added and the file is first saved.
- Fixes the v0.23 regression methodology: tests no longer manually `:runtime plugin/ellinika-c.vim`
  before opening the source file.
- Adds a real fake-home `~/.vim` installation/startup regression and a `filetype off` fallback test.
- No vocabulary, C semantics, highlighting groups, or compiler behavior changes from v0.23.0.

## 0.23.0 — Complete Vim syntax highlighting

- Fixes a real Vim UTF-8 limitation that caused 125 long Greek aliases to be present in the
  generated syntax file but not actually highlighted. Aliases up to Vim's practical 80-byte
  `:syntax keyword` boundary use keyword tables; longer aliases use boundary-safe `:syntax match`.
- Adds a real headless-Vim probe for every one of the 1,543 usable aliases, so generated presence
  is no longer confused with runtime highlighting success.
- Adds C-edition-aware lifecycle highlighting. The default editor target is C23; users can set
  `g:ellinika_c_standard` or use `:EllinikaCStandard c11|c17|c23` per buffer.
- Historical `αρχική_τιμή_ατομικού` (`ATOMIC_VAR_INIT`) is normal under C11, highlighted as
  deprecated under C17, and highlighted as removed under C23.
- C23-deprecated usable aliases are layered onto `WarningMsg`; removed aliases use `Error`.
  No literal colors are hard-coded, so the active colorscheme remains authoritative.
- Highlights the Ελληνικά-C include path itself while continuing to inherit Vim's ordinary C
  strings, comments, preprocessor syntax, ftplugin behavior and indentation.
- Regression coverage proves aliases do not leak into comments/strings and arbitrary Greek user
  identifiers are not falsely classified as Ελληνικά-C vocabulary.
- Strengthens the embedded `editor test` native validator with long-alias, header and lifecycle
  checks against a real installed Vim/Neovim executable.

The release roadmap now treats Linux as the primary validated platform. Additional Windows,
macOS and ARM64 evidence remains desirable but is a post-primary feedback/evidence track rather
than a blocker. The next active feature track is syntax integration for Kate, VS Code and other
editors using the same authoritative catalog.

## 0.22.0 — Native compiler argument pass-through

- `compile` and `preprocess` now forward unrecognized/native arguments to the detected host compiler instead of rejecting them.
- Forwarded arguments retain their original order, including paired forms such as `-I DIR` and `-L DIR`.
- Added `--` as an explicit pass-through boundary; everything after it bypasses Ελληνικά-C option interpretation.
- `-o` is now treated as a conventional compiler flag and reaches the native compiler; Ελληνικά-C-owned `--output|--έξοδος` remains available.
- Added real compile/preprocess regressions for external include directories and `-D` macros plus a capture-compiler regression for filtering/order.
- Carried forward the late-v0.21 standards-evolution audit that post-dated the earlier packaged v0.21 snapshot: C11 15/15 major changes, C17 54/54 incorporated DRs, C23 54/54 major changes, and C23 lifecycle 8 removed / 9 deprecated groups.
- Restored the historical `αρχική_τιμή_ατομικού → ATOMIC_VAR_INIT` alias/profile (C11 available, C17 deprecated, C23 removed) without changing the primary C23 `<stdatomic.h>` 88/88 count.
- Added `standards|πρότυπα c11|c17|c23`; extended `features` and `portability` to C11 while excluding facilities newer than the selected standard from host probes.
- Current catalog is 1,593 entries / 1,543 usable aliases / 50 documentation-only entries.
- The v1.0 weighted estimate remains approximately 91% complete / 9% remaining because this is compiler-driver usability/hardening, not new non-Linux validation evidence.

## 0.21.0 — Dependency-free native validation + reproducibility hardening

- Added built-in `platform validate|επικύρωση` with JSON/text output tied to the exact running executable SHA-256.
- Built-in native validation recursively exercises Greek CLI arguments, `doctor`, C23 feature JSON, Unicode lint, Greek compile options, native smoke-program execution, offline docs, editor export/runtime tests, and project export.
- Updated platform-kit shell/PowerShell launchers to use the built-in validator; Python is no longer required for baseline target evidence.
- Kept `tests/native-validate.py` as an independent second implementation that cross-checks the built-in exact-binary hash and then runs its own matrix.
- Added `editor test|δοκιμή all|vim|nvim`; installed editors run the generated runtime, absent editors are `SKIP` under `all`, and explicit missing-editor requests fail.
- Added `src/platform_validate.inc` as a first-class build dependency.
- Added `tests/reproducible-build.py` for same-source/same-toolchain two-directory byte-identity checks of the binary, generated resources, editor manifest and HTML index.
- Added deterministic `tools/package.py source` and `make source-archive`; source ZIP metadata/order are normalized and ordinary generated outputs are excluded.
- `make clean` now removes generated include/man/HTML/editor/resource trees; added `make reproducible`, `make release-check`, dependency-free `make validate-native`, and `make validate-native-python`.
- Weighted v1.0 estimate moves conservatively to approximately 91% complete / 9% remaining; real non-Linux platform validation score is unchanged.

## 0.20.0 — First-class Vim/Neovim editor tooling

- Added `tools/build_vim.py`; Vim/Neovim syntax is generated from the authoritative `docs/catalog.json`.
- Added `editor|επεξεργαστής vim|nvim [DIR]` to export the embedded editor runtime.
- Added content-aware filetype detection for ordinary `.c` files containing the Ελληνικά-C include plus explicit `*.ellinika.c` / `*.ελληνικά.c` patterns.
- Added semantic syntax groups covering all 1,542 usable aliases.
- Syntax links to standard Vim highlight groups and intentionally contains no hard-coded colors.
- Added C-derived indentation/ftplugin behavior and `:help ellinika-c` documentation/tags.
- Added generated `editor.html` to the offline PHP-style manual.
- Added manifest regression proving generated syntax exactly equals the catalog's alias set.
- Added real headless Vim 9.1 regression for filetype detection, Greek Type/Function/Conditional/Statement groups, C indentation and help.
- Neovim export is available but native Neovim runtime validation remains pending on a host with `nvim`.
- Weighted v1.0 estimate moves to approximately 90% complete / 10% remaining; non-Linux native platform score is unchanged.

## 0.19.0 — Pinned community publisher trust + portable validation kit

- Added `docs trust status|pin|clear` (`εμπιστοσύνη κατάσταση|όρισε|καθάρισε`) for a user-controlled exact Git signer fingerprint.
- When a signer pin exists, community docs render only if repository SHA-256 integrity passes, the relevant working tree exactly matches `HEAD`, and `HEAD` has a good signature from the pinned fingerprint.
- Added regression proving that modifying + rehashing a signed repository still fails authenticity until the tree returns to the signed commit.
- Community generated-data provenance now records `local-user-controlled`, `integrity-only`, or `pinned-signer`.
- Fixed community Git subprocesses to resolve the host `git` executable explicitly rather than assuming an executable path.
- Added embedded/exportable `platform-kit/` with native validation harness, README, Unix launcher, and PowerShell launcher.
- Added `ellinika-c platform kit DIR` / `πλατφόρμα κιτ DIR`.
- Updated community repository schema/example with a non-authoritative authenticity-policy hint; the trusted fingerprint remains local/user-controlled.
- Weighted v1.0 estimate moves conservatively to approximately 86% complete / 14% remaining; real target-validation score is unchanged because no new native target was available in this environment.

## 0.18.0 — Community integrity and native platform evidence

- Added a self-contained SHA-256 implementation used for external documentation integrity metadata.
- `docs install` and `docs list` expose local-pack fingerprints; new `docs hash FILE` fingerprints arbitrary files.
- Added community repository metadata schema/example plus `community-manifest.json` + `SHA256SUMS` repository contract.
- Added `docs rehash [REPO]`, `docs verify [REPO]`, and `docs status`; Git community packs fail closed and are omitted from generated HTML when integrity verification fails.
- `docs update` verifies a cloned/pulled repository before allowing its packs to render.
- `docs status` reports Git origin/commit and optional local `git verify-commit HEAD` result, while documentation explicitly distinguishes integrity from publisher authenticity.
- Added `tests/native-validate.py`, `docs/platform-validation.schema.json`, and `PLATFORM-STATUS.md` for exact-binary native platform evidence.
- Added `platform|πλατφόρμα` and `platform --schema|--σχήμα`.
- Generated manual gains a Platform validation page and updated community trust workflow.
- Linux x86-64 now has formal native-validation evidence; other target claims remain deliberately unchanged until real target runs exist.
- Weighted v1.0 estimate moves to approximately 85% complete / 15% remaining.

# Ελληνικά-C — Changelog

## 0.17.0 — machine-readable host model, portability audit, contextual typo help

- Expanded `features` to compile-probe all 31 standard C headers in the selected mode.
- Added stable JSON output with `--json`, explicit snapshots with `--save`, and platform cache snapshots with `--cache` / `--cached`.
- Added `portability|φορητότητα SOURCE --std c17|c23 [--json]` with ELP001-ELP004 findings for newer-standard, conditional, unavailable-header and historical/deprecated concerns.
- Reused the same live host capability model for portability analysis rather than maintaining a second probe implementation.
- Added `ELS001` source-local fuzzy identifier suggestions beneath preserved compiler diagnostics, including decoding GCC `\UXXXXXXXX` identifier spellings.
- Extended HTML/man/learning documentation with portability and machine-readable host-report guidance.
- Cross-target preflight found `clang-cl` targeting x86_64 Windows, but no Windows SDK/CRT headers are installed in this validation environment; this is explicitly **not** counted as real Windows validation.
- Updated weighted v1.0 estimate to about 82% complete / 18% remaining.

## 0.16.0 — documentation layers, bilingual CLI and suggestions

- Restyled offline HTML toward PHP-manual readability with System/Light/Dark themes.
- Added type/predict/run/change learning prompts to reference examples.
- Added external community/local JSON documentation packs and optional Git update workflow.
- Added Greek/English CLI command and long-option aliases.
- Added typo suggestions for commands/reference symbols; suggestions never auto-execute.
- Added PROGRESS.md and CLI progress output; current planning estimate is 76% complete / 24% remaining to the planned 1.0 scope.

## 0.15.0 — Native compiler diagnostics + Greek teaching layer

- Added `docs/diagnostics.json` as the authoritative ELDxxx teaching-rule source.
- Added ELD001-ELD017 for common declaration/type/pointer/format/flow/memory warnings.
- Normal `compile` now replays captured native compiler stderr unchanged and appends
  a separate Greek teaching section only when a rule matches.
- Added `--raw-diagnostics`; compiler exit status is never changed by teaching help.
- Added `ellinika-c diagnostics --rules` and `diagnostics FILE.log`.
- Added generated `diagnostics.html`, terminal guide and man-page documentation.
- Added byte-for-byte regression comparing direct compiler stderr with the raw prefix
  emitted by Ελληνικά-C, plus format-warning and raw-mode tests.
- Fixed a duplicate `native C compiler` line in `doctor`.


## 0.14.0 — Unicode-aware Greek source linting

- Added `ellinika-c lint SOURCE.c`, `--warnings-ok`, and `lint --rules`.
- Added ELU001–ELU009 UTF-8/NFC/mixed-script/confusable/bidi/invisible/whitespace/
  normalization-collision/punctuation-lookalike diagnostics with line/column output.
- Added full NFC normalization and frozen Unicode 15.1.0 canonical/XID tables.
- Added explicit `make unicode-tables` maintenance target; normal builds consume the
  checked-in frozen table for deterministic behavior.
- Official Ελληνικά-C aliases are trusted by mixed-script/confusable rules.
- Added generated `lint.html`, learning material, man/CLI docs and linter regressions.
- Bundled examples are required to lint cleanly.


## 0.13.0 — history retention + host capability probing

- Added `ellinika-c history` and generated `history.html`.
- Added an explicit C evolution timeline from early/K&R C through C89/C90,
  C95, C99, C11, C17 and C23/ISO 9899:2024.
- Added historical compatibility notes for `<stdbool.h>`, `<stdalign.h>`,
  `<stdnoreturn.h>`, `<iso646.h>`, removed `gets`, and old-style functions.
- Historical/deprecated/removed knowledge is now a formal project invariant.
- Added `ellinika-c features --std c17|c23`.
- Feature detection compile-probes the actual host compiler/headers and reports
  implementation macros rather than assuming documentation coverage equals support.
- Added C23 language probes and C11/C23 header/API probes.
- Added static HTML `features.html` explaining reference coverage vs host support.
- `doctor` now points users toward the deeper feature audit.
- Updated man page, continuity bundle and regression tests for history/features.



## 0.12.0 — 2026-08-29

- Completed explicit primary standards-facing manifests for all 31 C23 standard headers.
- Added/finished compatibility-aware audits for `<iso646.h>`, `<stdbool.h>`,
  `<stdalign.h>`, `<stdnoreturn.h>` and `<tgmath.h>`.
- Added type-generic math behavior regression tests.
- Kept historical/conditional profiles separate from primary C23 counts.

## 0.11.0 — 2026-08-29

- Audited locale/signal/setjmp/stdarg, C11 atomics/threads, C23 stdbit and
  checked-integer arithmetic.
- Corrected `<inttypes.h>` for C23 binary format families and `<complex.h>` for
  its C23 header-version macro.
- Added examples for variadic arguments/locale, atomics, and C23 bit/checked arithmetic.


## 0.10.0 — 2026-08-28

- Completed explicit `<math.h>` primary C23 audit: 358/358.
- Added separate IEC 60559 BFP opt-in `<math.h>` audit: 15/15.
- Added 111 missing primary math interfaces and 15 optional BFP interfaces to the Greek reference.
- Corrected `<float.h>` primary audit from 46 to 52 names.
- Corrected `<fenv.h>` primary audit from 29 to 35 names.
- Added exact `<limits.h>` 34/34 and `<stddef.h>` 9/9 manifests.
- Added conditional-audit rendering to CLI/header pages/coverage HTML.
- Added numerical teaching material and `stddef_limits.c` tested example.
- Updated continuity documentation and regression expectations.
## 0.9.0 — 2026-08-28

- Added the permanent project-continuity documentation bundle: README,
  START-HERE, PHILOSOPHY, STATUS, ROADMAP, ARCHITECTURE, DECISIONS, TERMINOLOGY,
  COMPATIBILITY, COVERAGE, TESTING and TEST-RESULTS.
- Added binary export of embedded project-state documents.
- Completed a 46/46 primary `<float.h>` C23 manifest.
- Added missing floating characteristics/round-trip/exponent/true-min/signaling-
  NaN vocabulary and richer explanatory notes.
- Added `examples/float_limits.c`.
- Kept `INFINITY`/`NAN` catalog ownership C17-friendly while documenting their
  C23 `<float.h>` overlap.
- Continued `<math.h>` work but intentionally did not mark it complete.

## 0.8.0

- Expanded the numerical reference substantially.
- Added explicit precision-family Greek names for many math functions.
- Audited `<complex.h>` 72/72 and `<fenv.h>` 29/29.
- Added numerical/complex examples.

## 0.7.0

- Expanded fixed-width integers, formatting/scanning macro families, time and
  wide/Unicode facilities.
- Added per-header manual pages and `ellinika-c header`.
- Audited `<stdint.h>`, `<inttypes.h>`, `<time.h>`, `<uchar.h>`, `<wctype.h>`,
  `<wchar.h>` plus earlier major headers.

## 0.6.0

- Added lexical `translate` and `explain` bridge to conventional C.
- Added richer PHP-manual-style pages and transition documentation.

## 0.5.0

- Expanded catalog to broad C17/C23 language/library coverage.
- Added learning path and coverage page.

## 0.4.0

- Added cross-platform runtime/build abstraction and native-host compiler model.

## 0.3.0

- Refactored distribution into one self-contained static/native executable with
  embedded docs/catalog/headers and binary-side generation commands.

## 0.2.0

- Initial structured Ελληνικά-C project with Greek aliases, examples, CLI/man/
  HTML documentation and generated catalog.

## 0.12.0 — 2026-08-29

- Added exact primary manifests for `errno.h`, `locale.h`, `signal.h`, `setjmp.h`,
  `stdarg.h`, `stdatomic.h`, `threads.h`, `stdbit.h`, and `stdckdint.h`.
- Corrected the C23 `inttypes.h` audit to include the header-version macro and
  binary `PRI*`/`SCN*` families; optional uppercase `PRIB*` is a separate profile.
- Corrected `complex.h` to include `__STDC_VERSION_COMPLEX_H__`.
- Expanded atomic types, lock-free macros, explicit operations and thread typedefs.
- Added complete C23 `stdbit.h` generic/typed Greek vocabulary and checked arithmetic aliases.
- Added tested examples for variadic arguments/locale, atomics and C23 bit/checked arithmetic.
- Extended the learning guide with variadics, locale global state, memory ordering and C23 bit arithmetic.
- Updated release tests so `bits_checked.c` is genuinely compiled as C23 under GCC/Clang.
