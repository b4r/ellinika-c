# Ελληνικά-C — Architecture

## Generated-resource flow

```text
docs/catalog.json
      |
      +--> tools/build.py
      |      +--> include/ellinika-c/*.h and *.hpp
      |      +--> docs/site/*
      |      +--> docs/learn.txt
      |      +--> docs/history.txt
      |      +--> man/*
      |      +--> coverage-data.json
      |
      +--> tools/embed.py
             +--> regenerates build artifacts
             +--> embeds catalog/docs/headers/man/project docs
             +--> src/generated.inc
                       |
                       v
                 src/ellinika_c.c
                       |
                       v
                 build/ellinika-c
```

## Runtime responsibilities

The executable contains the vocabulary/reference catalog, Greek wrapper headers,
HTML/CSS/JS site/search, man pages, learning/history material, coverage data and
continuity bundle. It can regenerate those resources with no checkout.

## Compilation path

```text
Greek C source
   |
   v
ellinika-c compile
   |
   +--> private temp directory
   +--> materialize embedded headers
   +--> detect native compiler
   +--> consume Ελληνικά-C-owned long options
   +--> forward remaining native arguments in order
   +--> invoke compiler with selected standard + embedded-header path
   +--> remove temp tree
   v
native host executable
```

The compiler and libc are not embedded in the lightweight tool.

## Native compiler-driver boundary (v0.22)

`compile` and `preprocess` deliberately do **not** mirror the host compiler's option table. The CLI
filters only Ελληνικά-C-owned long options before the first `--`; all other argv elements are retained
in their original sequence and appended to the host compiler invocation. The `--` token itself is not
forwarded, but switches the parser into unconditional pass-through mode for every following argument.

This lets `-I`, `-D`, `-L`, `-l...`, `-pthread`, sanitizer/debug/optimization flags, extra source/object
files and future compiler switches work without Ελληνικά-C needing to know their syntax. `-o` is a
native compiler flag; the wrapper-specific `--output|--έξοδος` spelling remains available for users who
want Ελληνικά-C to select the injected default output argument.

Wrapper defaults are placed before the forwarded native argv where practical, so ordinary driver
last-option-wins behavior remains available to advanced users. The wrapper still owns embedded-header
materialization, UTF-8 input handling, C-standard defaults and the optional diagnostic teaching layer.

## Compiler selection

`find_driver` checks the language-specific override (`CC` or `CXX`), then the executable directory, then `PATH`. `self_executable_path` uses the native executable path on Linux, Windows and macOS. A local `g++` link keeps its original invocation name so that GCC One selects C++. A missing explicit compiler produces an error.

## Translation/explanation tokenizer

`src/translate.inc` scans C and C++ source into token spans. It copies gaps,
comments and literal text verbatim. It selects a direction from the vocabulary
or an explicit `--to`, maps catalog names, and treats qualified `std::` members
as a unit. The C scanner for `explain` and the historical bridge share its C
alias lookups and numeric literal handling. Run `make test-translate` after
changing token recognition, header generation or the C++ namespace wrapper.

## Historical documentation model

`tools/build.py` maintains an original project history timeline and compatibility
notes. They generate both `docs/history.txt` for `ellinika-c history` and
`docs/site/en/standards.html`. Historical information is kept separate from current
primary coverage rather than deleted when C evolves.

## Host capability probe path (v0.13)

```text
ellinika-c features --std c23
   |
   +--> find native compiler
   +--> create private temp workspace
   +--> syntax-compile requested standard mode
   +--> compile/run small macro-report program
   +--> syntax-compile header/API probes
   +--> syntax-compile selected C23 language probes
   +--> remove probe workspace
   v
human-readable host capability report
```

Probe failures are intentionally quiet. `YES` means the fragment was accepted by
that compiler/header combination in that mode; it does not certify the whole standard.

## Coverage model

- Core keywords: independent explicit manifest.
- Preprocessor tokens: independent explicit manifest.
- All 31 C23 standard headers: independent primary symbol manifests.
- Historical/legacy/conditional/opt-in profiles: separate manifests.
- Catalog contents never define their own expected denominator.

## Platform model

- Linux: ELF; release goal currently fully static.
- Windows: PE/COFF `.exe`; MinGW-w64/LLVM-MinGW or native MSVC-style compiler.
- macOS: Mach-O with embedded project assets and normal Apple system linkage.

One executable is produced per OS/architecture; there is no one executable format
that natively runs unchanged across Linux, Windows and macOS.

## Unicode lint architecture (v0.14)

`src/lint.inc` is compiled into the native CLI and uses frozen tables in
`src/unicode_tables.inc`. The tables contain canonical decomposition/composition,
canonical combining classes, and identifier ranges generated by
`tools/generate_unicode_tables.py` from the maintainer Python Unicode database.
The checked-in v0.14 table is Unicode 15.1.0 and is an intentional source input.

The scanner validates UTF-8, performs full canonical NFC normalization (including
algorithmic Hangul handling), tokenizes identifiers outside C comments/string/char
literals, and separately scans source-display controls such as bidi characters.
Mixed-script/confusable analysis is conservative and Greek-focused. It never
modifies the input file.

`make unicode-tables` is the explicit table-update operation. Ordinary builds must
not silently regenerate the table, because that would make lint behavior depend on
the build host's Unicode database.


## Diagnostic teaching architecture (v0.15)

`docs/diagnostics.json` is the maintainer source for stable ELDxxx rules.
`tools/build.py` generates `docs/diagnostics.txt` from it;
`tools/embed.py` emits the same rule table into `src/generated.inc`. Runtime matching
lives in `src/diagnostics.inc`.

For normal compile operations the compiler stderr stream is captured once, replayed
byte-for-byte, then analyzed. Matching explanations are printed only after replay.
The compile return code remains the native compiler return code. `--raw-diagnostics`
bypasses capture/analysis and uses the previous direct invocation path.

The first matcher is textual and intentionally conservative. It does not force the
compiler locale or diagnostic-format flags. Windows/MSVC rule/stream behavior must
be refined from real target validation rather than assumed from Linux tests.

## External documentation layer

The binary embeds a canonical empty `community-data.js`. `ellinika-c docs DEST` exports
the site and then builds a new data file from JSON objects found under the local docs
root (`ELLINIKA_C_DOCS_DIR` can override it). Local packs and an optional community Git
checkout are data-only inputs. A strict built-in JSON syntax parser rejects malformed
objects before they are copied into generated JavaScript. The renderer escapes all
community text before insertion into HTML.

CLI command aliases are normalized immediately to one canonical internal command ID.
The same accent-insensitive Greek/Latin normalization feeds the Damerau-Levenshtein
suggestion engine; suggestions are advisory only.

## v0.17 host capability model

`build_feature_report()` is now the single runtime source of truth for host capability
probing. Human `features` output, JSON snapshots, cache files, and the `portability`
source audit consume the same report. Do not create a second independent list of host
claims. Cached JSON is an explicit snapshot; live portability analysis currently probes
the current host.

The portability scanner reuses the existing lexical symbol scanner and independent
standards metadata. ELP001-ELP004 are advisory source/reference findings, not compiler
errors. `ELS001` is layered under the native compiler diagnostic and may suggest
source-local/reference identifiers, but never edits or automatically executes source.

## v0.18 community repository integrity layer

External documentation has three trust levels:

1. **canonical embedded** — versioned with the Ελληνικά-C executable;
2. **local** — JSON installed or edited in the local documentation directory;
3. **community Git** — JSON under `community/packs/`, accepted for rendering only when the
   checked-out repository passes its integrity inventory.

The community repository contract is:

```text
community/
├── community-manifest.json
├── SHA256SUMS
└── packs/
    ├── malloc.json
    ├── stdio.json
    └── ...
```

`src/sha256.inc` contains the self-contained SHA-256 implementation. `src/community.inc` owns
JSON pack installation/enumeration, `docs rehash`, `docs verify`, `docs status`, Git provenance
inspection and the fail-closed renderer gate. `docs rehash` is a **maintainer** operation; users
should never “fix” a failed verification by rehashing an untrusted download.

SHA-256 verifies content consistency only. Optional `git verify-commit HEAD` is delegated to the
host Git/GPG trust configuration and is reported separately. A future official publisher-key policy
can tighten authenticity without changing the local/offline editable-pack design.

## v0.18 native platform evidence

`tests/native-validate.py` is intentionally a maintainer/release harness rather than runtime code.
It runs against the exact target executable and writes `PLATFORM-VALIDATION.json` plus a human-readable
text summary. The JSON schema is embedded as `docs/platform-validation.schema.json`.

The harness verifies:

- exact executable SHA-256 and version;
- Unicode Greek command-line argument handling;
- `doctor` and machine-readable C23 feature probing;
- Unicode source lint;
- native compile bridge using Greek command/long-option aliases;
- execution of the compiled test program;
- offline HTML documentation generation;
- embedded project-continuity export.

`PLATFORM-STATUS.md` is embedded because it contains claims/status, not a self-referential hash.
The per-release `PLATFORM-VALIDATION.json` evidence remains external because it hashes the exact
binary being validated.

## v0.19 community publisher pin

The configured external community repository has two independent gates:

```text
packs + SHA256SUMS + manifest
            |
            v
      integrity verified
            |
            +---- no local signer pin ----> render as `integrity-only`
            |
            +---- local signer pin exists
                       |
                       v
             docs working tree == HEAD
                       |
                       v
             good Git signature on HEAD
                       |
                       v
             exact fingerprint == local pin
                       |
                       v
                 render as `pinned-signer`
```

The pin is stored under the external documentation data root, not in the community repository.
That prevents a repository from changing the trusted signer identity. A dirty,
untracked, staged, or otherwise different manifest/checksum/pack tree fails the pinned-signer gate.

## Exportable native-validation kit

`platform kit DIR` exports the embedded `platform-kit/` resources: the cross-platform Python harness,
a maintainer README, a POSIX shell launcher and a PowerShell launcher. The kit is deliberately
maintainer tooling and may use Python 3; the Ελληνικά-C runtime itself remains a self-contained native
binary. The output evidence still binds to the SHA-256 of the exact executable that ran.

## v0.20 generated Vim/Neovim runtime

Editor support is a generated resource surface, not a second language definition.
`tools/build_vim.py` reads `docs/catalog.json` and produces `editor/vim/`:

```text
editor/vim/
├── plugin/ellinika-c.vim
├── ftdetect/ellinika-c.vim
├── syntax/ellinika-c.vim
├── ftplugin/ellinika-c.vim
├── indent/ellinika-c.vim
├── doc/ellinika-c.txt
├── doc/tags
├── README.md
└── manifest.json
```

`tools/embed.py` regenerates this tree before `tools/build.py`, embeds it, and the runtime
`editor|επεξεργαστής vim|nvim DIR` command exports the same bytes from the isolated binary.
The generated syntax first loads Vim's standard C syntax, then layers Greek aliases by semantic
kind. It uses standard highlight links and contains no hard-coded color values.

v0.23 adds a runtime-reality layer to generation. Vim documents an 80-character maximum for
`:syntax keyword`; on the validated UTF-8 Vim 9.1 build this behaves as an 80-byte practical
boundary for Greek names. The generator therefore partitions aliases by UTF-8 byte length:

```text
catalog alias
    |
    +-- <= 80 UTF-8 bytes --> :syntax keyword   (1,418 aliases)
    |
    `-- >  80 UTF-8 bytes --> :syntax match     (125 aliases)
```

The regex fallback uses keyword boundaries, so a long standard alias highlights as a whole token
without matching the same bytes inside a longer user identifier. A headless Vim corpus test asks
the editor's syntax engine to classify every usable alias; textual presence in the generated file
is no longer accepted as sufficient coverage evidence.

The syntax layer also computes C-edition lifecycle overlays from the catalog's version-labelled
reference metadata. The default editor target is C23; `g:ellinika_c_standard` or the buffer command
`:EllinikaCStandard c11|c17|c23` selects the informational lifecycle view. These overlays never
change compiler mode.

Content-aware detection for ordinary `.c` files is intentionally conservative: it scans only the
first 120 lines and upgrades filetype `c`/empty to `ellinika-c` only when an Ελληνικά-C include
marker appears. Explicit `*.ellinika.c` and `*.ελληνικά.c` names are also supported.

C indentation is inherited rather than reimplemented because Ελληνικά-C keeps C grammar. The
regression suite exports the runtime from the isolated executable and, when Vim is installed,
runs a headless editor session against `examples/hello.c`. Neovim uses the same Vimscript runtime,
but is not marked native-validated until an actual `nvim` run passes.

## v0.21 built-in native validation path

The baseline native-validation matrix is now implemented in `src/platform_validate.inc` and
compiled into the self-contained executable:

```text
exact ellinika-c binary
       |
       +--> resolve own executable path
       +--> SHA-256 exact bytes
       +--> recursively invoke `βοήθεια`
       +--> recursively invoke `doctor`
       +--> recursively invoke `features --std c23 --json`
       +--> write UTF-8 Greek smoke source
       +--> `έλεγχος` lint
       +--> `μεταγλώττιση --πρότυπο c17 --έξοδος ...`
       +--> execute compiled native smoke program
       +--> export offline HTML
       +--> export Vim runtime
       +--> `editor test all` for installed editors
       +--> export project continuity bundle
       v
PLATFORM-VALIDATION.json / text
```

This design removes Python as a **target prerequisite**. The Python
`tests/native-validate.py` implementation remains on purpose: it acts as an independent
maintainer cross-check and verifies that the built-in report refers to the same executable
hash before running its own matrix.

`PLATFORM-VALIDATION.json` remains external to the binary because it records that binary's exact
SHA-256. Embedding the evidence inside the object being hashed would create recursive identity.

## v0.21 editor runtime self-test

`editor test all|vim|nvim` creates a private temporary runtime by invoking the same embedded editor
export used for installation, writes a minimal UTF-8 Ελληνικά-C file and launches each installed
editor in headless/ex mode. The v0.23 smoke test validates filetype, syntax marker, a >80-byte
generated alias, header highlighting, lifecycle switching and C indentation. Missing editors are
`SKIP` under `all`, while explicitly asking
to test an unavailable editor returns an error.

The editor test is kept separate from syntax generation: generation proves the catalog/runtime
contract; native execution proves that a particular editor build actually consumes the runtime.

## v0.21 reproducibility / deterministic source packaging

`tests/reproducible-build.py` creates two independent clean source copies in different directory
paths and builds both under the same host/toolchain/environment. It compares byte identity for the
native executable, `src/generated.inc`, generated Vim manifest and generated HTML index.

`tools/package.py source` creates the clean source ZIP directly from versioned inputs. Archive member
order, ZIP timestamp, UTF-8 filename bit and executable/file permission metadata are normalized.
Generated runtime/documentation/build products and release-side validation/reproducibility evidence
are excluded.

These mechanisms intentionally make a **scoped** reproducibility claim. Path-independent repeated
builds under the same compiler/environment are expected to match; cross-compiler or cross-OS byte
identity is not an architectural requirement.


## Multi-editor generation (v0.24)

`tools/build_vim.py` remains the reference semantic classifier. `tools/build_editors.py` imports that
classifier and lifecycle predicate rather than reimplementing category decisions. It emits Kate, VS
Code, Sublime Text and TextMate packages under `editor/`; `tools/embed.py` embeds the entire tree.
The CLI exports one package or the complete tree. No editor-specific generator may hand-maintain the
Greek alias inventory, and structural validation remains distinct from real-editor runtime evidence.
