# Ελληνικά-C maintenance guide

This guide connects the design principles in `PHILOSOPHY.md` to the implementation and test suite. Start with `README.md` for the build instructions and `PROGRESS.md` for the current inventory.

## Short names and GCC checks

Use the optional `short` field on an existing catalog entry. It inherits the
original alias semantics and lifecycle. Use Greek letters in `greek` and `short`. The `legacy_greek` field
keeps previously published mixed-script names working. It follows the original
entry's availability and never creates a second page or enables a reference-only term. Keep the 1,152 short names
and 1,543 full names distinct in counts. Test with `make gcc-examples` and
report native and adapter results separately. Clang is optional.

## Current handoff for the expanded manual

Read PROGRESS.md, TODO.md and TESTING.md for the current inventory. Earlier dated
counts below document prior checkpoints. All 1,593 entries have notes, history
and related references. The field audit covers 844 callable interfaces including
68 entries marked callable_macro. Its zero counts measure presence alone.
The 1,206 reference pairs, 31 header pairs and 16 lessons have different test
paths. Only promote an expected output to verified after running both variants.
Retain input, alternate outputs, feature requirements and bilingual output scope.
The Node checks do not replace browser or editor validation. Never claim a complete
signing run if the restricted-host option was used. The project owner published 1.0.0. Preserve that release and its tag.

## 1. Identity and non-negotiable aim

**Ελληνικά-C** provides a genuinely Greek-language learning, authoring and documentation experience for **real ISO C**. It is not an effort to write a replacement C compiler. The C preprocessor, standard headers, host compiler, ABI, libc and runtime rules are still in charge. The Greek surface should make the concepts accessible to a Modern Greek speaker **without hiding what C really does**, and should give a clear path back to conventional C spelling.

Design motto: **Greek on the surface; genuine C underneath** (Ελληνικά στην επιφάνεια, πραγματική C από κάτω).

The reference pairs idiomatic Ελληνικά-C with equivalent conventional C. Examples explain pointer and stream behavior, format conversion, object lifetime, feature tests and undefined behavior. Greek names convey meaning while preserving C syntax and semantics.

For example, `αν` maps to `if`, `για` to `for`, `ακέραιος` to `int`, `εμφάνισε` to `printf`, `δέσμευσε` to `malloc` and `αποδέσμευσε` to `free`. Verify spellings in `docs/catalog.json` before using them in examples.

**Do not** silently fix C semantics, change integer promotion or ownership rules, substitute a safer printf or custom malloc and call that ISO C, or claim Unicode-aware `strlen` just because source aliases are Greek. `strlen` counts bytes to the first NUL. Standard `ctype.h` functions classify byte-character values and must receive `unsigned char`-representable values or EOF. All ISO C warnings remain relevant.

## 2. Consolidated distribution and version policy

The single source distribution contains the implementation and documentation for the version in `docs/catalog.json` under `project.version`. Use `make version` to read the current value. The project follows semantic versioning. The Git tag adds a leading `v` to the exact catalog version. The `make source-archive` target creates `ellinika-c-source.zip` from this tree.

The selectable labels **K&R compatibility, C89, C90, C95, C99, C11, C17, C23**, and **C2y draft/WIP** refer to C language/history **profiles**, not multiple versions of Ελληνικά-C. Distinguish edition-level standards claims, GNU/Clang compiler flags, host implementation support and the actual Ελληνικά-C project version. K&R does not have a genuine ISO `-std=knr` mode: `gnu89` is a compatibility bridge, not exact K&R conformance. Do not promise full C2y support.

Record meaningful changes in `docs/maintainer/history/CHANGELOG.md` and set the catalog version before building the release candidate. Confirm it with `make check-version TAG=vX.Y.Z` using the proposed tag. Keep current build instructions in the README.

## 3. Authoritative sources and architecture

| Input/source path | Why it exists |
|---|---|
| `docs/catalog.json` | **Single authoritative source** of Greek/C aliases, category, header, standard history, documentation and examples. Current catalog: 1,593 entries; 1,543 aliasable; 50 concepts/doc-only. Do not copy alias lists to editors manually. |
| `docs/header-guides.json` | Bilingual English/Greek introductions and histories for 31 C23 header categories, with a small Greek and ordinary C example; some C23 demos are unverified. |
| `docs/learning-labs/*.c` | Longer side-by-side runnable teaching examples. Naming `*-el.c` is Ελληνικά-C, `*-c.c` the corresponding conventional C; a Python test harness compiles and compares them. |
| `docs/diagnostics.json` | Diagnoses explaining native compiler error messages to Greek learners; original diagnostic output is preserved verbatim. |
| `tools/build.py` | Builds authoritative **generated** public headers, man pages and offline searchable HTML docs from source data. |
| `tools/build_vim.py` | Emits Vim/Neovim syntax, filetype detection, filetype plugin, indent/help from the catalog. |
| `tools/build_editors.py` | Emits Kate, VS Code, Sublime Text and TextMate grammars from shared catalog and lifecycle model. |
| `tools/embed.py` | Generates `src/generated.inc`, a **large derived C literal/resource section**, by running the documentation generators and embedding the current resource tree into a native executable. Never edit `generated.inc`. |
| `src/ellinika_c.c` | Core native C command-line program and compiler driver; **this is the actual C implementation**. |
| `src/lint.inc` | Unicode-aware source diagnostics; inspect for NFC, confusables, bidi/invisible characters, etc.; do not rewrite learner source without permission. |
| `src/diagnostics.inc` | Native GCC/Clang/MSVC-style diagnostic matcher/explainer. |
| `src/community.inc`, `src/sha256.inc` | Offline/local/community extension and content/integrity logic. |
| `src/platform_validate.inc` | Built-in exact-binary native validation behavior. |
| `src/unicode_tables.inc` | Frozen deterministic Unicode tables as C source data (regenerable with `tools/generate_unicode_tables.py` if explicitly updating tables). |
| `tools/standard_profiles.py` | Standard-edition and compiler-flag profile configuration. |
| `tools/package.py` | Deterministic single-source ZIP packaging. Includes readable generated headers/editor grammars but excludes build, HTML/man and generated resource C bulk. |
| `tests/` and `platform-kit/` | Tests, reproducibility and target-native evidence; keep claims scoped to the exact host/toolchain/binary. |

Pipeline, conceptually:

```text
    docs/catalog.json  docs/header-guides.json  docs/diagnostics.json
                \              |                 /
                 +-- tools/build.py ------------+
                 |       |             |         |
                 |   include/*.h    docs/site/   man/
                 +-- tools/build_vim.py / build_editors.py --> editor/
                              |
                          tools/embed.py
                              |
                       src/generated.inc
                              |
                    src/ellinika_c.c + *.inc
                              |
                    host C compiler / linker
                              |
                        build/ellinika-c
```

The executable embeds documentation, headers, editor runtimes and project continuity, and can export them without external Python at runtime. For a **source distribution**, Python 3 and a native C compiler are deliberately acceptable build-time tools. No GNU Make/Python dependency should be imposed at runtime.

## 4. Required project behaviors and compatibility

- **Real C remains authoritative.** Ελληνικά-C should not intercept/modify compiler warnings in the emitted compiler stream. The diagnostic teaching layer follows separately; `--raw-diagnostics` suppresses it. Preserve native return codes.
- **Predictable lexical translation.** `translate` and `explain` map known Ελληνικά-C tokens to conventional C but should not change comments, strings/character literals or arbitrary Greek identifiers. Historical pre-C99 targets have a separate deterministic ASCII-safe bridge; preserve line/source diagnostics and reject unsupported future vocabulary.
- **Unicode care.** Support Greek identifiers and accents correctly; diagnostic lint distinguishes potentially confusing Unicode and should not assume visually similar scripts are identical. Greek accented identifiers in aliases are data, not decoration.
- **Language lifecycle.** Deprecated, removed, conditional and opt-in facilities must remain present in the historical reference (with honest markings) instead of being erased because C23 exists. For example `ATOMIC_VAR_INIT`: introduced in C11, deprecated in C17, removed in C23, with accurate source/status claims.
- **Target feature honesty.** A symbol in the catalog is *not* proof that the current libc provides it. Use compile-probes and platform validation. C23 `stdbit.h` / `stdckdint.h` examples are especially host-dependent.
- **Theme-respecting editor tools.** Editor highlighting uses semantic groups rather than hard-coded foreground/background colors. Vim's UTF-8 keyword-length limitations are handled by regex fallbacks for long Greek identifiers. `.c` filetype recognition depends on Ελληνικά-C include detection or explicit profile selection. Do not replace standard C syntax behavior for ordinary C files.
- **Security and libraries.** No assertions about making `strcpy`, `sprintf`, `scanf`, `system`, or raw pointers intrinsically safe. Document real preconditions and alternatives; don't demonstrate undefined behavior as a success path.
- **Community documentation.** Community/local packs can extend learning notes but must not overwrite canonical ISO C semantics. Keep integrity checks, pinning policy and source provenance transparent.

## 5. Bilingual documentation requirements

Document the C language and each standard header in both English and Modern Greek. Introduce each concept with a complete example using the Greek aliases, show the equivalent conventional C program, and explain the output and relevant constraints in both languages.

For each **standard-library header**, aim for:

1. Describe the purpose, common use cases and place of each header in ISO C in English and Modern Greek.
2. Which standard introduced it and how it evolved; distinguish C90/C99/C11/C17/C23 and legacy/draft cases. Explain removed/deprecated interfaces and motivations, not only dates.
3. Types, macros and function groups with cross-links to concrete entries, typical failure modes, implementation-defined differences and platform requirements.
4. A progressive teaching sequence: first use, intermediate realistic use, idiomatic advanced use and safe negative/error-handling paths where relevant. Teach object lifetime, byte vs text, streams vs descriptors, locale, rounding and overflow as appropriate.
5. **Paired complete C programs**: Ελληνικά-C first (`#include <ellinika-c/ελληνικά.h>`, Greek aliases from the catalog), then conventional C, with output and *why* explained in **both languages**. Do not manufacture Greek names simply to maximize density. Preserve literal C syntax and standard-library symbols where no correct alias exists.
6. Explicit portability and test status. Some programs require locale, filesystem access, C99 complex arithmetic, C11 threads or C23 libc; label these honestly, without pretending host-independent expected output.

For each **function/macro/type** applicable in the catalog: real English + Greek descriptions (not copied Greek prose in `summary_en`), complete declaration and Greek usage, parameters with both language descriptions, return contract and error signaling, warnings/UB, standards evolution and multiple sensible examples for nontrivial functions. Include expected output and explain it. Sufficiently trivial constants may need fewer examples; don't add filler solely to meet a quota.

### `printf` is an instructive model, not a special-case exception

The expanded `printf` entry includes **five progressive lessons** about integer bases, `%%` and `%zu`, width/precision/alignment, dynamic formatting, unsafe untrusted format strings, and return values. Future complex interfaces should reach comparable depth. `%d`, `%u`, `%x`, `%p`, `%s`, `%f`, `%zu`, length modifiers and `*` parameters must be explained accurately; variadic argument types and mismatches matter. For example `%zu` is for `size_t`, `%%` emits `%`, and untrusted text must be supplied to `"%s"` rather than used directly as the formatting specification.

### Current scope, honestly stated

The recovered code contains **1,593** catalog entries, but high-quality English/Greek documentation was upgraded for **70** selected library interfaces and header-level guides were added for **31** C23 headers. Even those header guides can be expanded substantially beyond one small introductory demonstration. **1,593 catalog entries does not mean 1,593 exhaustive tutorials.** Full documentation coverage remains unfinished; never claim otherwise. Maintain distinct metrics for catalog/alias coverage, conceptual docs coverage, runnable sample validation, header coverage and native platform testing.

The catalog and paired labs incorporate the earlier documentation work. Maintain both in the same source tree.

## 6. Practical build and verification instructions

From the root (on a machine with Python 3, Make and an available C compiler):

```sh
make                               # compile real native source; regenerates all required assets
./build/ellinika-c --help
./build/ellinika-c show εμφάνισε
./build/ellinika-c compile examples/euler1.c -o euler1
./euler1                           # expected 233168
python3 docs/learning-labs/test.py # compare paired Greek and conventional C examples
make test                          # full original regression (can take time)
make docs                          # export offline HTML
make editor-support                # regenerate text editor grammar sources
make source-archive                # produce ONE ellinika-c-source.zip
```

On Linux the default Makefile tries static linking; for a nonstatic host build use `make HOST_LDFLAGS=`. `make clean` removes generated trees including `editor/` and `include/`, which may be supplied as readable source in the archive; `make` regenerates them. Vim use requires copying `editor/vim/` subdirectory contents into the appropriate Vim/Neovim runtime tree, or exporting via built executable.

When changing catalog or generator source:

1. Edit the canonical JSON and corresponding generator(s), not derived HTML or `src/generated.inc`.
2. Regenerate with `make` (or `python3 tools/build.py` for lightweight docs, `make editor-support` for editor sources).
3. Run targeted lab tests and then the full suite; check both Greek and ordinary C behavior.
4. Inspect the HTML pages for readable bilingual typography and code blocks; check format and escaping so code is not truncated. Verify keyboard accessibility/search and no accidental English-only examples.
5. If alias behavior changes, verify all editor targets and language profiles. If history changes, audit actual target C editions and host compiler mappings.
6. Update `README.md`, this continuity file, `TODO.md`, `PROGRESS.md` and recorded test evidence; report failures/untested areas. Do not imply a release bump unless authorized and qualified.
7. Package using the deterministic source archiver, inspect ZIP contents for no executable binaries, no redundant source archives, and presence of `src/`, `docs/catalog.json`, `include/`, `editor/vim/`, `tools/`, `tests/`.

## 7. Evidence and known limits at this checkpoint

Evidence recovered from the previous worktree (historical, **not automatically a test pass of this exact archive**):

- Core recovered compiler baseline: version `0.25.0` and source-side target profile support to C23, with C2y marked WIP.
- Latest reported source/documentation worktree: **70** improved library entries, **31** header guides, and **206 paired GCC/Clang lab checks / 412 compilations** with corresponding Ελληνικά-C vs conventional C outputs matching. Native Linux x86-64 build reported successful.
- A wider `make test` run did not finish in the **previous** allotted execution time; **the clean extracted consolidated source archive was subsequently retested and all 27 native self-contained test checkpoints passed on Linux x86-64**, along with 206 paired GCC/Clang lab checks. This does not prove any other platform.
- C23-only header demos needing newer libc/compiler support were labeled pending. No native Windows, macOS or ARM64 evidence is established by these documentation checks; runtime editor validation beyond Vim requires real target editors.

Never report a successful build, platform check, reproducibility audit, docs equality check or release status without evidence from the appropriate run. For verification history details see `docs/maintainer/history/` and `PLATFORM-STATUS.md`; that history predates this consolidated archive and must be described accordingly.

## 8. Future development priorities and open questions

1. Build a systematic coverage report across **all** applicable catalog records for EN/EL completeness, correctness, historical precision, warnings, and runnable examples. Empty/duplicated English fields deserve special attention.
2. Expand header-specific lessons into real tutorials with error handling and progressive difficulty; connect them to individual symbols and search results. This is especially needed for `<stdio.h>`, `<stdlib.h>`, `<string.h>`, `<ctype.h>`, `<math.h>`, `<complex.h>`, `<fenv.h>`, `<locale.h>`, `<time.h>`, `<threads.h>`, `<stdatomic.h>`, `<uchar.h>`, C23 headers and Unicode/encoding distinctions.
3. Audit standard history and library availability separately for ISO C90, C99, C11, C17, C23, and opt-in/conditional behavior; don't extrapolate from one Debian compiler or musl/glibc pairing.
4. Improve CLI and man renderers to expose all relevant bilingual structured fields, not only HTML, when missing.
5. Run full native regressions and inspect generated HTML in Firefox; test Vim+Neovim highlighting under real themes, and other editor grammar activation in their actual UI environments.
6. Validate other platforms when hardware/toolchains are available. Never invent test results to make a release appear complete.
7. Retain Linux as a strong first-class target, with portability intentions recorded; build tools should remain straightforward and documentation understandable to a learner with GNU Make + GCC/Clang.

## 9. Maintenance and distribution

Check `README.md`, `START-HERE.txt`, `PHILOSOPHY.md` and `TODO.md` alongside the source files and catalog version. The design rationale is in `docs/maintainer/reference/`. Earlier implementation records are in `docs/maintainer/history/`.

For each documentation change, verify the catalog entries and generators, update both language editions and paired examples, and record the tests and open issues. Check the existing aliases before extending the vocabulary.

Produce one source archive with the C sources, catalog, header guides, paired labs, tests, build tools, documentation, public headers and editor packages. Exclude compiled programs, object files, `src/generated.inc`, `docs/site/`, generated man pages, nested archives and temporary logs. Keep the README and this guide in sync with the build.

## 10. Philosophy in a sentence

**Ελληνικά-C succeeds when Greek-speaking learners can learn and write real C in Greek, see the equivalent conventional C, understand the underlying semantics and historical evolution, and compile reliably—without the tooling concealing the risks and richness of the original language.**


## December 16, 2026 documentation development snapshot

At this historical checkpoint the catalog still reported 0.25.0. All catalog summaries are now distinct EN/EL text; math-family signatures and parameters have been expanded. This is coverage of reference summaries and selected structured fields, not complete technical review of all C APIs. `tools/manual_model.py` renders CLI/man sections; HTML has the same structured catalog inputs and header/source links. `tests/docs-validate.py` audits generated local navigation and bilingual summary presence. The paired lab harness validates expected stdout and stderr conditions, isolates executions, and tests both C23 header examples where available. See `TODO.md` for unfinished technical depth, standards audits, platform checks and browser/editor review.

## December 17, 2026: localized manual milestone

The manual follows the PHP manual layout. It has separate language editions, compact indexes for categories, headers and functions, a contextual sidebar, breadcrumbs, previous and next links, and numbered example pairs with output. Omit the issue-reporting panel. Optional local and community notes retain their original attribution. Preserve ISO C semantics and existing aliases. Linux remains the primary qualification target. The automated release workflow publishes the six-platform bundle only after all build jobs pass.

The offline editions use `tools/localized_manual.py`, `tools/manual_lessons.py` and `docs/manual-assets/`. Run `tests/manual-lessons.py` to check the examples and `tests/docs-validate.py` to check navigation and symmetry across editions. The generated `manual-coverage.json` tracks missing fields. Full technical review is still pending.
