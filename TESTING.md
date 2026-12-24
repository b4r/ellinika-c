# Ελληνικά-C — Testing and regression policy

## Principle

Tests protect **intended current behavior**. When the standard-facing definition
or intended project behavior changes deliberately, update implementation, tests,
documentation and changelog/decisions together.

## Source translation

Run `make test-translate` for the bilingual help, explicit and automatic directions, C and C++ round trips, namespace spellings, protected text, include handling and file safety. The test compiles the original and the translated programs and compares their output. The full suite can skip C++ compilation when there is no C++ compiler. Release builds also exercise both directions with the packaged executable outside the checkout.

### Compiler discovery and full example checks

- `make test-drivers` runs the CLI from a different directory and checks local compiler names, overrides, missing executables and `PATH` lookup. On Linux it uses real GCC and G++ through links. Testing the standalone GCC One distribution itself requires its downloaded launcher.
- `make test-translation-examples CXX=g++` builds the original C and Greek programs, translates Greek to C and generates both full and short Greek variants from the C original. It compares stdout, stderr and exit status using the lab inputs. See `build/gcc-translations.json` for counts, feature probes and test-only adapters. The same target checks all C++ examples in the manual with the selected C++ driver.
- On GitHub, choose **Actions → Full Linux validation → Run workflow** to run the Debian checks, including a temporary signing fixture, installed Vim and Neovim, translation examples and reproducible builds. The workflow has read-only repository access. It runs separately from release publishing.

## Release helpers

`make test-version` uses a temporary repository with a private Git configuration. It checks read-only previews, all three numeric increments, prerelease ordering, invalid requests, staged versus unstaged versions, annotated and lightweight tags and preservation of existing hooks. The test only installs hooks in that temporary repository. The build checks the actual CLI, guides, manuals and editor package versions through `tests/version.py`.

## Standalone examples and host checks

`make test-reference` verifies both source variants for every C and C++ lookup without a compiler. `make test-cpp-features CXX=g++` checks the three modes and compares header and declaration results with the vocabulary. Use the strict commands below to require all cataloged names. The standard test run checks for missing C++23 declarations before deciding whether to skip a program. The CLI itself reports individual unavailable names even when the selected mode succeeds.

`python3 tests/cpp-modules.py build/ellinika-c` checks that translation preserves module control lines. On GCC with module support it also builds translated short and long module interfaces and links a separate consumer. The optional GnuPG signing fixture and installed editor checks still require suitable local tooling.

## C++ examples

`ELLINIKA_TEST_JOBS=4 make test-cpp CXX=g++` runs up to four pairs at once. The default is two. Each pair gets separate input and output paths. Missing recent C++23 declarations are checked independently and printed as unavailable. To require every declaration and run every translation, use both strict commands below.

```sh
CXX=g++ python3 tests/cpp-features.py build/ellinika-c --require-all
CXX=g++ python3 tests/cpp.py build/ellinika-c --translations --require-all
```

`tests/cpp-members.py` checks the optional member header and named receivers. `tests/annex-k.py` compares the C host report with compiler results and type-checks the optional branches against the documented prototypes. Those syntax checks never count as native library execution. The C example report records `annex_k_fallback_pairs` separately.


Run `make test-cpp CXX=g++` with a compiler that accepts C++17, C++20 and C++23. The tests export the manual and headers to a temporary directory, compare the code in both languages, compile and execute both sides of each pair, verify all alias definitions and check profile selection and error handling. The C++23 tests use `std::expected`, `std::unexpected` and `std::to_underlying`. The test checks each spelling in every supported mode to catch aliases exposed too early.

`python3 tests/cpp-tools.py build/ellinika-c` tests C++ source analysis with both compiler environment variables pointing to missing tools. This runs as part of `make test` even on a C-only installation.

The C++ tests cover nine introductory pairs and 1,044 reference and header pairs. Another 48 pairs demonstrate all 201 optional method names. Each method supports example lookup by its native name and both Greek spellings. The tests compile the sources and compare outputs for the original, conventional C++ and both Greek translation styles. They check all four combinations for each of the 1,872 library names in both the driver and C++ source, including `τυπική_βιβλιοθήκη::έξ_κ`. The offline UI test exercises the two independent selectors and checks the search paths to the member pages.

`make test` skips the optional C++ tests if there is no C++ compiler. With a C++17 compiler it also probes the newer modes before running them. The Linux glibc CI jobs run the stricter target. Each binary job separately runs C++17 namespace and number examples with a host C++ compiler. For musl jobs the wrapper is linked against musl and the sample uses the runner’s host C++ toolchain.

The time, filesystem and concurrency checks cover 337 header and name combinations across 14 headers. See the N4950 synopses for [time](https://timsong-cpp.github.io/cppwp/std23/time.syn), [filesystems](https://timsong-cpp.github.io/cppwp/std23/fs.filesystem.syn), [atomics](https://timsong-cpp.github.io/cppwp/std23/atomics.syn) and [futures](https://timsong-cpp.github.io/cppwp/std23/future.syn). The chrono inventory covers clocks, durations and calendars. Time zone databases and leap-second services remain outside this check. Filesystem examples use unevaluated expressions for operations that would modify files. The thread tests avoid relying on a particular scheduling order.

The build compares 61 sets of C++ names with separate inventories in `tools/cpp_coverage.py`. The inputs follow [algorithm.syn](https://timsong-cpp.github.io/cppwp/std23/algorithm.syn), [numeric.ops.overview](https://timsong-cpp.github.io/cppwp/std23/numeric.ops.overview), [bit.syn](https://timsong-cpp.github.io/cppwp/std23/bit.syn), [numbers.syn](https://timsong-cpp.github.io/cppwp/std23/numbers.syn), [cstdint.syn](https://timsong-cpp.github.io/cppwp/std23/cstdint.syn) and [meta.type.synop](https://timsong-cpp.github.io/cppwp/std23/meta.type.synop). Another 16 inventories follow the corresponding C compatibility header synopses in N4950, including [cmath.syn](https://timsong-cpp.github.io/cppwp/std23/cmath.syn) and [cstdio.syn](https://timsong-cpp.github.io/cppwp/std23/cstdio.syn). They cover 518 header and name combinations for 509 distinct names. The scope excludes individual overloads, macros, transitive includes, the forward declaration of `tm` in `<cwchar>` and conditional maximum-width overloads in `<cinttypes>`. `std::move` appears in the guides for both headers that supply it and counts once in the library total.

The other 25 inventories check 336 header and name combinations across text, streams, errors, wrappers, concepts, comparisons and callable objects. They follow the [C++23 library synopses](https://timsong-cpp.github.io/cppwp/std23/), including [string.syn](https://timsong-cpp.github.io/cppwp/std23/string.syn), [concepts.syn](https://timsong-cpp.github.io/cppwp/std23/concepts.syn), [functional.syn](https://timsong-cpp.github.io/cppwp/std23/functional.syn) and [compare.syn](https://timsong-cpp.github.io/cppwp/std23/compare.syn). Each check compares a fixed set of names with the catalog. See `ellinika-c coverage` for the individual counts. These checks cover selected names and provide no overall percentage for the standard library.

Run `python3 tests/cpp-tools.py build/ellinika-c` to verify header memberships in each language mode. The C++ example tests check both directions of all 471 cross-language links per edition. Examples that read standard input include the exact input in the manual. File examples use temporary streams or open their own source for reading. Tests for `tmpnam`, `rename` and `perror` inspect their types in unevaluated expressions.

## Numeric literals

`make test-literals` runs the exported examples with GCC, checks strict C90 and C17 through the bridge, tests integer bases and invalid digits, and compares preprocessed decimal tokens when the target supports them. The C++ tests also compile every library member using both Greek namespace forms. `make gcc-examples` records separately whether the native C library provides `quantum`. A test-only adapter never becomes part of a distributed header.

## Release downloads

Run `python3 tests/ci-archives.py` on Linux with Bash, tar, unzip and sha256sum. The test packages sample files, runs the same archive checks as the release job, and verifies all eight checksums. The two Windows ZIPs contain `ellinika-c.exe` and `LICENSE` at the root. Linux and macOS keep their six tarballs. Native compilation and execution run separately on the platform runners.

## Main release test

```bash
make clean
make
python3 tools/audit.py
make test
```

`tests/run.sh` copies only the final executable into a fresh temporary directory.
That isolated copy must regenerate its own HTML/man/headers/catalog/project bundle
and must compile the examples without reading resources from the source checkout.

## Static musl builds on Linux

On a native Debian or Ubuntu host with the usual build tools, install
`musl-tools` and `binutils`. Run the following from the source directory.
Use `arm64` in place of `amd64` on an ARM64 host.

```sh
make linux-musl
CC=musl-gcc python3 tools/ci_binary.py linux-musl amd64
```

The target builds `build/ellinika-c-musl` and a separate linker map without
overwriting `build/ellinika-c`. The packaging check reads the ELF headers,
rejects a dynamic interpreter or shared dependencies, and checks that GNU ld
selected members from the matching musl development archive. It runs the
usual isolated CLI, manual and C17 tests with `CC=musl-gcc`. The release
archive contains `ellinika-c`, `LICENSE` and `musl-COPYRIGHT`. The linker map
stays in the build directory.

## Regression areas

- static Linux release invariant;
- embedded CLI/search/manual/learning/history;
- exact standards-facing coverage manifests and independent C11/C17/C23 evolution audits;
- K&R/C89/C90/C95/C99/C11/C17/C23 selectable profiles plus explicit C2y draft/WIP reporting;
- historical pre-C99 Greek-source bridge, user-identifier encoding and standard-age rejection;
- HTML/man/header/catalog/project regeneration;
- lexical `translate`/`explain` behavior;
- profile-aware standard-mode analysis plus C17/C23 bundled-program compilation;
- Project Euler/reference examples;
- GCC examples with an optional Clang pass using `ELLINIKA_TEST_CLANG=1 make test`;
- host feature detection (`features`) and real compile probes.

## Host capability test rule

A feature probe passes when the local compiler accepts the specific fragment in
the requested standard mode. Tests must not reinterpret that as full C23
conformance. Compiler-wide version macros may lag individual facilities.

## Platform-specific testing

The Linux release currently requires static linkage. Windows/macOS validation
must use target-appropriate single-file expectations rather than copying the ELF
linkage rule mechanically.

## Unicode lint regression (v0.14)

The suite verifies a clean bundled source file, each major Unicode hazard class,
invalid UTF-8, warning-vs-error exit behavior, and `--warnings-ok`. Every bundled
example is linted before compilation and is expected to report zero warnings.
Regression tests must also ensure the linter never rewrites source and that frozen
Unicode-table behavior remains an explicit release input.


## Compiler diagnostic regression (v0.15)

The test suite compiles a deliberately invalid conventional C file both directly
with `cc` and through `ellinika-c compile`. It splits the Ελληνικά-C stderr at the
Greek teaching marker and requires the prefix to be **byte-for-byte identical** to
the direct compiler stderr. It then requires ELD001 to appear after that prefix.

A second compile with `--raw-diagnostics` must match direct compiler stderr exactly
and must contain no ELD help. A successful build containing a deliberate `printf`
format warning verifies that warnings can receive ELD005 without changing the native
success exit status. `diagnostics FILE.log` is also regression-tested.


## Documentation/community/CLI regression (v0.16)

The suite validates the new manual/documentation layer without weakening earlier
invariants:

- Greek and English command aliases resolve to the same internal command;
- Greek long-option aliases work while short/compiler flags remain conventional;
- an unknown command produces advisory typo suggestions but is never auto-executed;
- misspelled reference symbols receive catalog suggestions;
- `docs install` accepts a valid local JSON documentation pack and `docs list` sees it;
- `docs DEST` merges installed packs into generated `community-data.js`;
- generated HTML contains the System/Light/Dark theme controller, community renderer,
  Community page, Progress page, and PHP-manual-like reference-page sections;
- the project-state export contains `PROGRESS.md`;
- the progress command exposes the current embedded inventory.

Community packs are data only. Tests must not allow an external pack to replace the
canonical embedded reference or inject unescaped HTML through the generated renderer.

## v0.17 capability/portability regressions

The isolation suite validates JSON parsing, 31-header host probing, explicit cache/save
round trips, C23-vs-C17 portability findings, clean C23 portability, and `ELS001` local
identifier suggestions. Release tests must continue proving that native compiler stderr
before the Ελληνικά-C teaching marker is byte-for-byte unchanged. Cross-target toolchain
preflight does not count as native platform validation.

## v0.18 community-integrity regressions

The isolated binary tests its built-in SHA-256 against Python `hashlib`, then builds a temporary
community repository and requires `docs rehash` + `docs verify` to agree. The suite deliberately
modifies a verified pack afterward: verification must fail and `docs DEST` must omit the tampered
community layer while still generating the canonical site. After restoring/re-hashing, the verified
community note must appear together with the user-controlled local note.

Tests therefore protect these separate semantics:

- local/manual JSON remains editable and is fingerprinted rather than blocked;
- Git/community JSON fails closed if repository integrity fails;
- SHA-256 is content-integrity evidence, not a claim of publisher authenticity;
- canonical embedded docs never depend on community availability.

## v0.18 native platform evidence

`tests/native-validate.py` is the target-native evidence harness. Run it against the **exact final
executable** on each OS/architecture. It writes `PLATFORM-VALIDATION.json` and `.txt`, recording the
binary SHA-256 and target environment plus tests for Unicode CLI arguments, feature JSON, lint,
native compile+execution, HTML export and project-memory export.

A cross-compiler/preflight result must never be substituted for this native run. The JSON evidence is
kept outside the binary because it includes the exact hash of that binary; embedding that hash would
create recursive artifact identity.

## v0.19 publisher-authenticity and validation-kit regressions

The isolated suite exports `platform kit` from the binary and requires its README, Python harness,
POSIX launcher and PowerShell launcher to exist; executable modes are checked for the POSIX/Python
files and the exported harness must parse/run its own `--help`.

When Git and GPG are available, the suite generates an ephemeral signing key, creates a signed
community-doc repository, pins the exact signer fingerprint, and requires `docs verify` plus HTML
provenance to report the pinned-signer path. It then modifies a pack and recomputes `SHA256SUMS`:
integrity alone is now internally consistent, but publisher authenticity must still fail because the
rendered working tree no longer matches signed `HEAD`. The renderer must omit that community layer.
A hard reset to the signed commit must restore verification.

## v0.23 Vim/Neovim regressions

The isolated executable must export complete `vim` and `nvim` runtime trees. A Python regression
compares the base generated alias rules against the aliasable entries in `docs/catalog.json` and
requires exact set equality: currently 3,350 aliases. It understands both the normal
`:syntax keyword` fast path and the long-alias `:syntax match` fallback. The syntax file is rejected
if it contains hard-coded foreground/background color directives.

Generated presence is not sufficient. When `vim` is available, the suite creates a source corpus
containing every usable alias on its own line, opens it under real Vim with only the exported runtime
prepended to `runtimepath`, and asks Vim's syntax engine for the group at every alias. All
**3,350/3,350** must resolve to an `ellinikaC*` group. This specifically protects the 191 UTF-8
aliases that exceed Vim's practical 80-byte `:syntax keyword` boundary and therefore use
boundary-safe regex rules.

The ordinary sample regression still verifies content-aware `ellinika-c` filetype detection,
Greek type/function/conditional/return groups, C indentation and `:help ellinika-c`. A separate
lifecycle/containment probe verifies the Ελληνικά-C include-path group, C23 removed/deprecated
overlays, live `:EllinikaCStandard c17|c11` switching, comment/string containment and the invariant
that an arbitrary Greek user identifier is not falsely treated as Ελληνικά-C vocabulary.

The binary-side `editor test` smoke test independently checks a >80-byte alias and lifecycle
switching inside an installed editor executable. Neovim remains a separate native-validation item;
exporting the same runtime is not sufficient to claim it tested when `nvim` is absent.


## v0.24 multi-editor syntax regressions

The isolated executable exports `editor all` and the release suite validates the resulting Kate, VS
Code, Sublime Text and TextMate packages against the authoritative catalog. Every standard profile
must contain all **3,350 usable aliases**, carry the expected C17/C23 lifecycle overlays, and layer
over ordinary C rather than replacing C semantics.

Kate XML and TextMate plists must parse; VS Code JSON must parse; Sublime/VS Code helper scripts are
syntax-checked when their interpreters are available. Generated TextMate-family regular expressions
are compile-checked on the maintainer host where an Oniguruma-compatible engine is available.
Individual CLI exports must byte-match the corresponding subtree in `editor all`. No generated file
may contain a literal foreground/background palette.

These are structural/package regressions, not a fabricated claim that each GUI editor ran. Real
editor execution remains a separate evidence step.

## Standards-evolution regressions carried into v0.22

The isolated binary must report C11 15/15 major edition changes, C17 54/54 incorporated defect
reports with zero major edition changes, C23 54/54 major edition changes, and the C23 lifecycle
cross-check at 8/8 removed plus 9/9 deprecated groups. The Greek `πρότυπα` command is exercised.

The catalog must contain 1,604 entries / 3,350 usable aliases and retain
`αρχική_τιμή_ατομικού → ATOMIC_VAR_INIT` in the historical `<stdatomic.h>` 1/1 profile while the
primary C23 profile stays 88/88. C11 feature JSON must not expose `<stdbit.h>`, `<stdckdint.h>`,
`stdc_count_ones`, or `ckd_add`, and C11 portability analysis is regression-tested.

## v0.22 native compiler argument pass-through regressions

The isolated binary creates an external header outside the embedded include tree and must compile and
run a Greek source using native `-I DIR`, `-DNAME=value`, and `-o` arguments. The same `-I`/`-D` pair
must work through `preprocess`. A second compile places the native flags after `--` to prove the
explicit pass-through boundary.

A temporary fake `CC` captures argv and proves that Ελληνικά-C-owned `--std`, `--output`, and the first
`--raw-diagnostics` are consumed, while unknown arguments remain consecutive and ordered. A
`--raw-diagnostics` placed after `--` must reach the fake compiler, proving the escape boundary is
semantic rather than just documentation.

## v0.21 dependency-free native validation regressions

The isolated executable itself must now produce a valid native evidence report with:

```text
ellinika-c platform validate --json
ellinika-c πλατφόρμα επικύρωση --έξοδος REPORT.json --κείμενο REPORT.txt
```

The regression computes the SHA-256 of the exact isolated executable independently and requires
both the stdout JSON and saved JSON report to name that same hash, schema 1, the version in `docs/catalog.json` and
`passed=true`. The report must contain the `installed Vim/Neovim runtime self-test` result. This
protects the new requirement that baseline target validation needs no Python interpreter.

`tests/native-validate.py` remains a second implementation rather than being deleted. It invokes
the built-in validator, checks the built-in report's binary hash against Python `hashlib`, and then
runs its own native smoke matrix. Disagreement is a failure rather than being papered over.

The portable kit shell/PowerShell launchers must call `platform validate` directly. The Python
harness is optional maintainer cross-check tooling.

## v0.21 editor self-test regressions

`editor test all|vim|nvim` exports the generated runtime into a private temporary directory and
actually starts each installed editor headlessly. For Vim the test requires:

- `filetype=ellinika-c` for an explicit `*.ellinika.c` source;
- `b:current_syntax=ellinika-c`;
- Greek type and conditional tokens in the generated semantic groups;
- inherited C indentation.

A missing editor is `SKIP` when `all` is requested. An explicitly requested missing editor returns
an error instead of being counted as validated. Report Vim and Neovim as tested only if their respective runtimes executed.

## v0.21 reproducibility/package regressions

`tests/reproducible-build.py` copies the clean source into two independent directory paths, performs
`make clean && make` in each under the same host/toolchain/environment and requires byte equality for:

- `build/ellinika-c`;
- `src/generated.inc`;
- `editor/vim/manifest.json`;
- `docs/site/index.html`.

The report is stored outside the binary as `REPRODUCIBILITY.json/.txt`. This evidence has an explicit
scope: it demonstrates path-independent repeatability with the same source/toolchain/environment, not
cross-compiler equivalence.

`tools/package.py source OUT.zip` is separately checked by producing the source ZIP twice and requiring
identical archive hashes. The archive excludes ordinary generated outputs (`build`, generated HTML,
man pages, `src/generated.inc`, validation/reproducibility evidence) while including readable
headers, editor text sources and
retaining intentional versioned inputs such as `src/unicode_tables.inc`.

## Current bilingual reference checks

Run these commands in the source root after building.

```sh
make test
python3 docs/learning-labs/test.py --jobs 4
make validate-native validate-native-python
make reproducible
make docs
make source-archive
```

The teaching example runner defaults to GCC. Clang is optional. It checks matching source
files against the catalog and header guides before compiling. Its JSON report lists
missing compilers and individual feature probes. A successful declaration probe
makes any subsequent compilation, linking, execution or output mismatch a failure.
Each program receives fixed input and an isolated working directory. Expected output
is checked even when an example was previously untested. Six host-sensitive header
examples compare output between the two languages and display a sample in the manual.

Use `--compilers gcc clang` for optional cross-compiler testing. Use `--require-all` when testing a toolchain
expected to implement every interface, including optional decimal facilities and
draft C2y rotations. The default result distinguishes PASS from PASS_WITH_SKIPS.
The example report is written to DOCS-EXAMPLE-TEST-OUTPUT.json outside the package.

The default native regression attempts the signing test when git and gpg are present.
A restricted workspace that cannot create a GnuPG agent socket can run
`ELLINIKA_SKIP_SIGNING_TEST=1 make test`. This is a partial run. The switch
affects only the test fixture. It never changes signature enforcement in the
executable. The release-check target rejects this override.

The build, binary packaging and offline manual work without Node.js.
When `node` is already available, `make test` also checks the VS Code
extension syntax and runs `tests/offline-ui.js` against the generated manual.
These optional JavaScript checks exercise navigation, filtering and themes
without browser rendering. Git and GnuPG enable the signing fixture.
Vim and Neovim enable their respective editor checks.
For an interactive check, open each edition from the filesystem, search for
ΕΜΦΑΝΙΣΕ, follow the printf result, change language and theme, and use the keyboard
to reach the examples. Inspect narrow screens and long Greek names for clipping.

## GCC example targets and short spellings

Run `make gcc-examples` on a GCC 14 or newer Linux host with C23 headers,
GCC BID decimal support and libm. It builds the adapter controls, verifies each
printed source against the catalog and compiles the conventional and Greek programs.
For each reference example with a short spelling it compiles a third copy with only
the featured identifier shortened. All variants must agree on stdout, stderr and
success. Six header examples compare the two variants without a fixed output.

A clean native feature probe runs first. Only the named interfaces in the adapter
allowlist may use the additional test code when that probe fails. A successful
probe always commits the runner to the host implementation. Each missing feature
and substitute is named in `build/gcc-examples.json`. An unhandled skip or any
program failure fails the target. Counts of expected output checks for pairs and
abbreviations are separate. No extra header reaches installed programs.

`make gcc-native` uses only the host and requires all probes to succeed. Its report
is `build/gcc-native.json`. On a host lacking any features this strict target exits
nonzero. For the same native test with skips reported but allowed, run
`python3 docs/learning-labs/test.py --shorts`. The GCC targets need no Clang.

The adapters under `tests/gcc-labs/` exercise the particular example inputs only.
The math group uses existing libm operations for small positive arguments.
The memory group checks the allocation sizes and uses free, writes through a
volatile byte pointer and checks address alignment. Decimal tests rely on GCC
decimal arithmetic and finite BID decimal64 values. They cover exactly representable
intermediate results only. The draft rotations use unsigned C23 operations.
A successful adapter run does not establish platform support, special-value behavior,
rounding guarantees or conformance of an unavailable library function.

Run `python3 tests/shorthand.py` after building to compare all abbreviated macro
expansions with the originals, check translated tokens, verify lookup and run
the mixed example in both languages. `python3 tests/manual-colors.py` checks color
contrast against declared CSS backgrounds and verifies the bilingual name layout.


## Types, limits and layout

The reference validator checks every keyword, type and structure tag for paired examples. The count of folded examples on each page must match the catalog, and the text inside each one must match the abbreviated source used by the GCC runner. The C17 type demo mixes long and short forms in one translation unit. GCC runs the original and the translated version and checks for `3 1`. The optional imaginary-type example prints `unsupported` on GCC and `1` on a system with imaginary support.

For a visual check, open `docs/site/en/reference/wint-max.html` and switch to Greek. At 320, 390, 768 and 1297 CSS pixels check that the search button stays on one line, the field fits, the history table remains within the page and the short form expands. Check both themes and the coverage table. The CSS tests cover layout rules and palette contrast. They do not measure browser rendering.
