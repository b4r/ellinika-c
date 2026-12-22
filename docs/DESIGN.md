# Design notes: Ελληνικά-C

## Invariant

Ελληνικά-C is a lexical/teaching layer over ISO C. Its central invariant is:

> After preprocessing, aliasable Ελληνικά-C source is ordinary C with ordinary C semantics.

That is why punctuation, pointer operators, object representation, calling conventions, storage duration, integer rules, and undefined behavior are not redesigned.

## Choosing Greek vocabulary

A candidate term is evaluated in this order:

1. Prefer an established Modern Greek computing or mathematical term.
2. Prefer a word that communicates the operation to someone who has not memorized the English spelling.
3. Keep the phrase readable where the C token actually appears.
4. Keep neighboring concepts distinct.
5. Prefer a clear compound over a short but semantically misleading translation.
6. Keep the conventional C spelling visible in every reference surface.

Examples:

- `if → αν`: direct and natural.
- `while → όσο`: reads as “for as long as this is true.”
- `switch → επίλεξε`: describes the control decision.
- `typedef → ορισμός_τύπου`: explicitly says that a type name is being defined.
- `malloc → δέσμευσε` and `free → αποδέσμευσε`: intentionally paired actions.
- `NULL/nullptr → ουδέν`: teaches “no pointed-to object/value” while the reference explains exact C null-pointer rules by standard version.

Ancient/learned Greek is not rejected, but it is used only when it is immediately intelligible to a modern Greek reader and semantically better than a forced transliteration.

## Aliasable vs documentation-only

Not every noun or verb in a C reference is a macro-replacement surface.

### Aliasable

Ordinary identifiers/tokens can often be mapped safely:

```c
#define αν if
#define όσο while
#define ακέραιος int
#define δέσμευσε malloc
```

### Documentation-only

Preprocessor directive names (`#include`, `#define`, `#if`, `#pragma`, etc.) are recognized as directive syntax and cannot be renamed reliably with a header macro. Conceptual topics such as scope, lifetime, linkage, sequencing, or undefined behavior are not tokens at all.

Those entries remain first-class documentation/search items but are marked `aliasable: false`. The manual must never imply a syntactic capability the implementation does not possess.

## C version policy

- C17 is the default compile target for broad portability.
- C23 facilities are documented with explicit standard badges.
- `ellinika-c compile --std c23` enables a C23-oriented compiler mode when the host toolchain supports it.
- Optional/newer headers in the umbrella header are guarded with `__has_include`.
- The catalog may document a feature even when the current host compiler cannot provide it; portability notes must say so.

## Coverage policy

The project distinguishes three kinds of coverage:

1. **Core language keyword names** — machine-audited against a C23 manifest.
2. **Preprocessor tokens** — machine-audited, including documentation-only directives/operators.
3. **Standard library** — tracked per header and expanded symbol-by-symbol.

A header having one or more entries means “represented,” not “complete.” The generated coverage page explicitly preserves that distinction.

v0.7 represents all 31 C23 standard headers and audits all current core keyword/preprocessor names, while standard-library completion remains ongoing.

## Documentation design

The two main inspirations serve different purposes:

### PHP-manual influence: page anatomy

Function-like entries should be approachable in this order when relevant:

1. Description
2. Signature / syntax
3. Parameters
4. Return value
5. Examples
6. Notes
7. Warnings
8. Portability / standard version
9. Ελληνικά-C mapping
10. See also

A beginner should be able to understand what a function does before encountering edge cases.

### cppreference influence: information architecture

The generated site separates:

- learning/tutorial material;
- C language/keywords/concepts;
- preprocessing;
- standard library by header;
- header coverage;
- searchable individual symbol pages;
- standards/portability metadata.

The ordinary C spelling remains prominent so that Ελληνικά-C is a bridge to conventional C documentation rather than a closed dialect.

## Examples as tested documentation

The English and Greek editions share the same C example sources and expected outputs. The C++ chapter reads the programs in `examples/cpp-*.cpp`. Its conventional counterparts substitute only complete tokens in those examples. The C++ regression test compiles both variants directly from the exported manual.

C++ names live under `cpp` in the catalog. Shared names reuse the C spellings but can expand differently, such as `λογικός` expanding to `bool` in C++. The C++ header imports no C aliases implicitly. The driver calls `CXX` for C++ files and `CC` for C files. Only C files use the historical translation bridge.

The Greek namespace keeps existing unqualified library macros working. For example, `τυπ::διάνυσμα` expands to `τυπ::std::vector`. Within the Greek namespace, `std` is an alias of `::std`. This also keeps library declarations out of global scope. The numeric helpers paste the written digits directly to a prefix or suffix. The C bridge preserves these bytes in translation, including the scale in `δ64(1.00)`.

## Single-binary distribution

The editable JSON/Python files are maintainer inputs only. Build time produces headers, HTML/JS/CSS, a terminal learning guide, man pages, search/coverage data, and then embeds all of them into `ellinika-c`.

The installed release can therefore regenerate its own support material:

```text
ellinika-c learn
ellinika-c docs
ellinika-c man
ellinika-c headers
ellinika-c catalog
ellinika-c export
```

`compile` and `preprocess` materialize embedded headers into a private temporary directory, invoke a local native C compiler, and remove the temporary tree.

## Platform model

The same source/resources produce one native executable for each platform/architecture:

- Linux: ELF, preferably fully static for releases.
- Windows: PE/COFF `.exe`, cross-buildable with MinGW-w64/LLVM-MinGW.
- macOS: Mach-O with all Ελληνικά-C resources embedded but normal Apple system linking.

The tool compiles source for the platform on which that native build is running. It is not a universal executable format and does not embed an entire compiler backend in the lightweight distribution.

## Transition invariant (introduced in v0.6)

`translate` converts known identifier tokens in either direction between Greek and conventional C or C++. It preserves comments, strings and character literals. It uses the original includes plus a vocabulary header when generating Greek C and recognizes supported qualified `std::` names for C++. When converting handwritten Greek code back, it removes wrapper includes and infers standard headers. For C++, `explain` and `portability` reuse the translation lexer and alias lookup. Both match qualified standard names and Greek macros. Bare English library names can be local variables, so they are ignored. C++ portability compares minimum project modes and leaves `host_probed` false. The separate `features` command invokes `CXX`. It groups declarations by header and isolates failures by splitting a failed group. A header can be available while particular declarations are absent. These commands work without a compiler. Compile and test any conversion involving macros or library names that also appear as local identifiers.

Major-header coverage percentages are based on explicit primary-symbol manifests. Optional/conditional library extensions must never be silently treated as mandatory when computing 100%.

## v0.7 header-manual invariant

Every standard header receives a generated HTML page under `headers/`, even when its exact primary-symbol audit is still pending. Audited headers show a machine-derived covered/total count; unaudited headers say so explicitly. The CLI mirrors this with `ellinika-c header HEADER`.

The v0.7 fixed-width-integer work treats the `PRI*` and `SCN*` families as real teaching vocabulary rather than incidental macros: learners should be able to print and scan `stdint.h` types without abandoning the Greek API surface.

## v0.9 continuity invariant

Each release includes the maintenance records. The root documentation bundle (`START-HERE.txt`, philosophy,
status, roadmap, decisions, architecture, terminology, compatibility, coverage
and testing records) is embedded into the executable and recoverable with:

```text
ellinika-c project ./project-state
```

This is intentionally separate from `ellinika-c docs`, which generates the
end-user HTML reference. `project` is the maintainer/LLM handoff surface.

## v0.9 floating-limit policy

`<float.h>` now has an explicit primary C23 manifest. The manifest covers the
ordinary C23 synopsis used by the project, including `__STDC_VERSION_FLOAT_H__`
and signaling-NaN macros. Conditional IEC decimal-floating extension families
are not silently counted as mandatory primary names.

`INFINITY` and `NAN` are recognized for the `<float.h>` C23 audit but remain
cataloged primarily under `<math.h>` so C17-default source translation continues
to infer the portable historical header. This trade-off is recorded in
`DECISIONS.md` and may be revisited if the catalog gains multi-header ownership.


## v0.10 audit-dimension invariant

Exact standard-library manifests are **standards-facing inputs independent of the catalog**. A missing documentation entry therefore lowers coverage rather than shrinking the denominator.

Coverage is multidimensional:

- **primary**: interfaces in the project's chosen mandatory/ordinary C23 surface;
- **conditional/opt-in**: standardized interfaces requiring feature macros or implementation support;
- future profiles may separately track decimal floating-point, Annex K or implementation-specific compatibility layers.

For `<math.h>`, v0.10 records 358/358 primary non-decimal names and 15/15 opt-in IEC 60559 BFP interfaces. These numbers say the vocabulary/reference is documented; they do **not** assert that the current host libc implements every C23 name. Host feature probing belongs to `doctor` and portability diagnostics.

## Historical reference architecture (v0.13)

The terminal and HTML references share a single source for the history of C.
`HISTORY_TIMELINE` and `HISTORICAL_NOTES` in `tools/build.py` generate both the
terminal `docs/history.txt` and `docs/site/en/standards.html`. Removed/deprecated
interfaces remain searchable at symbol level through the main catalog where they
exist, while timeline prose explains why standards changed.

The reference distinguishes:

1. current primary standard surface;
2. historical/legacy surface;
3. conditional/opt-in surface;
4. actual local host support.

These four dimensions must not be collapsed into one percentage.

## Host feature detection architecture (v0.13)

`ellinika-c features --std knr|c89|c90|c95|c99|c11|c17|c23` uses the same native compiler discovery as
`compile`, then creates a private probe workspace. It performs syntax-only probes
for headers/APIs and language constructs applicable to the selected standard, plus a tiny executable that
prints standard/compiler/libc capability macros. Probe compiler errors are
suppressed so the report is a clean YES/NO matrix.

The feature report is deliberately descriptive rather than normative: a `YES`
means the supplied fragment compiled in that environment. Future portability
warnings may consume the same probe model, but the standard-reference catalog
remains independent.

## Unicode linting design (v0.14)

The linter is a source-quality layer, not a compiler or source rewriter. It validates
UTF-8, calculates NFC using frozen Unicode 15.1.0 canonical tables, identifies C-like
identifier tokens, and reports script/display hazards with stable ELU rule IDs.
Bidi controls are scanned regardless of comment/string context because they can alter
how source is visually presented. Identifier-specific mixed-script/confusable rules
are applied to user identifiers while official Ελληνικά-C aliases are trusted.


## Compiler diagnostics design (v0.15)

Compiler diagnostics are educational input, not a replacement language layer. The
rule source is `docs/diagnostics.json`; generated CLI/HTML and runtime matching share
that catalog. Runtime captures stderr for one native compiler invocation, replays
the captured bytes unchanged, and then prints matching rule explanations.

The matching surface is deliberately textual and bounded. A rule can fail to match
without affecting compilation. This favors honest partial assistance over brittle
claims that Ελληνικά-C understands every compiler message.

## Documentation presentation

The site deliberately combines PHP-manual-like reading flow (strong sections, runnable
examples, notes/warnings, practical remarks) with cppreference-like C organization
(headers, standards, symbol maps and cross-links). Colors/branding/prose are original.
The page theme supports System, Light and Dark explicitly.

## v0.17 machine-readable capability and portability model

`features` constructs one live capability report per invocation. The human table, JSON
output, saved/cache snapshot and `portability` audit all consume the same model. The JSON
schema is embedded as `docs/features.schema.json`; portability output has a parallel
`docs/portability.schema.json`.

A cached feature report is an explicit historical snapshot. `portability` currently probes
the live host rather than silently trusting cache state. This keeps “what works now”
separate from “what worked when this JSON was recorded”. ELP findings remain advisory and
do not redefine C semantics or compiler conformance.

`ELS001` is a contextual layer after the compiler diagnostic. It can decode common GCC
Unicode universal-character-name spellings and compare the undeclared identifier with
source-local identifiers/reference entries. It never edits source or changes compiler exit
status.

## v0.19 external documentation trust gate

The canonical embedded manual never depends on external content. Local JSON is explicitly
user-controlled. Git-distributed community packs have an integrity gate and an optional stronger
publisher gate. Local settings can pin one Git signing fingerprint outside the repository. In pinned
mode, `community-manifest.json`, `SHA256SUMS`, and `packs/` must be clean against signed `HEAD`; the
HEAD signature must be good and its fingerprint must equal the local pin. The downloaded repository
cannot change the locally pinned fingerprint.

## Target-validation kit (v0.19, upgraded in v0.21)

`platform-kit/` is embedded as data and exported by `ellinika-c platform kit DIR`. It contains POSIX
and PowerShell launchers plus the independent Python maintainer harness. Since v0.21 the launchers
use the executable's built-in `platform validate` command, so baseline target validation requires no
source checkout **and no Python installation**. Python remains optional for the independently
implemented maintainer cross-check.

## Editor integration

Vim/Neovim support is generated from the catalog by `tools/build_vim.py`. `tools/build_editors.py`
imports the same classifier/lifecycle helpers and emits Kate/KSyntaxHighlighting XML, VS Code
TextMate JSON + detector extension, Sublime Text 4 inherited syntaxes + detector plugin, and a
TextMate `.tmbundle`. The executable embeds the entire `editor/` tree and exports individual targets
with `ellinika-c editor TARGET DIR` or all of them with `editor all DIR`.

The catalog is the only vocabulary authority. Editor packages may encode categories differently, but
they may not create independent word lists. Actual colors remain owned by the host theme/colorscheme.
C grammar/indent behavior is reused wherever the host format permits it. Structural package tests are
separate from runtime-editor evidence: a parsed grammar is not called runtime-validated until the real
editor executes it.


## v0.21 dependency-free native validation and reproducibility

The baseline target-side validation path is now implemented inside the Ελληνικά-C binary:
`ellinika-c platform validate`. It computes the exact running executable SHA-256, exercises
the Greek CLI, host feature probing, Unicode linting, compiler bridge, generated program,
offline documentation, editor runtime self-test/export and project-continuity export, then
emits schema-compatible JSON and human-readable evidence. The POSIX and PowerShell launchers
in `platform-kit/` call this built-in path, so Python is no longer required on a target machine.

`tests/native-validate.py` remains intentionally independent. Maintainers can run it where
Python is available to hash the binary independently and cross-check the built-in report before
running its own smoke matrix. This gives two implementations rather than having the external
validator merely trust the binary's own claim.

Editor runtime validation follows the same evidence rule. `editor test all|vim|nvim` exports the
embedded runtime into a private directory and starts installed editors headlessly. An unavailable
editor is `SKIP` under `all`, never `PASS`; explicitly requesting an unavailable editor is an error.

Reproducibility is a scoped release property. `tests/reproducible-build.py` compares two clean builds
under the same source, toolchain and environment and requires byte identity for the executable and
selected generated resources. It does not claim that GCC, Clang, Windows and macOS must produce the
same bytes. `tools/package.py` creates the clean source ZIP with stable ordering, timestamps and
permission metadata while excluding ordinary generated outputs.
