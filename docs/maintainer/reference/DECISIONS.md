# Ελληνικά-C — Design decisions

## D001 — Preserve real C semantics

**Decision:** Ελληνικά-C is a vocabulary/teaching layer, not a new language VM.

**Reason:** learners should acquire transferable C knowledge and produce normal
native binaries with the actual host compiler/ABI.

## D002 — Do not reimplement the C standard library

**Decision:** names such as `δέσμευσε → malloc` and `εμφάνισε → printf` map to the
host libc implementation.

**Reason:** replacing libc would turn a terminology/teaching project into a
platform runtime implementation project and introduce large correctness/security
obligations unrelated to the teaching goal.

## D003 — C17 default, C23 opt-in

**Decision:** `ellinika-c compile` defaults to C17; `--std c23` is explicit.

**Reason:** C17 has broad compiler/libc portability while C23 implementation
coverage is still uneven. Documentation may describe C23 ahead of a host's libc,
so portability notes are mandatory.

## D004 — Do not rename preprocessor directive syntax dishonestly

**Decision:** `#include`, `#define`, `#if`, etc. are documented with Greek
conceptual names but remain normal C directive spellings.

**Reason:** ordinary macro replacement cannot rename directive names.

## D005 — Precision suffixes become semantic Greek phrases

**Decision:** families such as `sqrt/sqrtf/sqrtl` use explicit names such as
`ρίζα`, `ρίζα_απλής_ακρίβειας`, `ρίζα_εκτεταμένης_ακρίβειας`.

**Reason:** the longer name teaches the float/double/long-double distinction that
the English suffix otherwise asks beginners to memorize.

## D006 — Keep C names visible everywhere

**Decision:** CLI/man/HTML always show the conventional C spelling.

**Reason:** Ελληνικά-C should lead learners into the wider C ecosystem rather
than create vocabulary lock-in.

## D007 — Single self-contained project tool per platform

**Decision:** generated docs, headers, catalog and project handoff material are
embedded in the native executable.

**Reason:** a release should remain useful/documented when only the binary is
available, while still using the local compiler for machine-code generation.

## D008 — `INFINITY`/`NAN` catalog ownership stays C17-friendly

**Decision:** even though C23 exposes `INFINITY` and `NAN` through `<float.h>`,
the catalog retains their primary header as `<math.h>` for now.

**Reason:** `translate` infers headers from catalog ownership. `<math.h>` is the
portable source for these macros in C99/C17, while C17 remains the default target.
The `<float.h>` coverage manifest recognizes the C symbols globally and its docs
explain the C23 overlap.

## D009 — Tests track intended behavior, not history for its own sake

**Decision:** when behavior changes intentionally, tests change with it and the
reason is documented.

**Reason:** regression protection should defend current design invariants, not
freeze obsolete behavior forever.


## D010 — Primary and conditional interfaces have separate coverage

**Decision:** A header can have a 100% primary audit while standardized opt-in or implementation-conditional profiles are shown separately.

**Reason:** Folding `__STDC_WANT_IEC_60559_EXT__`, decimal floating-point, Annex K, or implementation-conditional APIs into one denominator makes “100%” ambiguous and can falsely imply availability on every host.

## D011 — Standards-facing manifests are independent of the catalog

**Decision:** Exact manifest lists live independently from `docs/catalog.json`.

**Reason:** If the audit list were generated from the catalog itself, deleting a catalog entry could shrink both numerator and denominator and still report 100%. An independent manifest turns missing vocabulary into a visible regression.

## 2026-08-29 — Prefer header feature macros for facility detection

A compiler-wide `__STDC_VERSION__` can lag the finalized standard value while
individual library headers already advertise finalized C23 interfaces. Examples
that depend on a specific newer header should therefore prefer the corresponding
`__STDC_VERSION_*_H__` macro when available.

## 2026-08-29 — Audit top-level header names separately from structure members

Primary header manifests measure top-level public names (types, functions,
macros/constants). Public members of structures such as `struct lconv` are a
separate completeness dimension and must not be silently mixed into the same
percentage. This keeps denominators explainable and allows dedicated member audits later.


## Compatibility headers get separate historical profiles

A C23 primary audit must describe the C23-facing surface, not the union of every historical spelling. Therefore `<stdalign.h>` legitimately reports 0/0 primary names in C23 while separately auditing its four C11/C17 convenience macros. `<stdbool.h>` similarly separates the remaining deprecated compatibility macro from the removed pre-C23 `bool`/`true`/`false` macro layer.

## Type-generic math reuses the real C macro machinery

We do not duplicate all `<math.h>` aliases under a second Greek spelling for `<tgmath.h>`. A Greek alias such as `ρίζα` expands to `sqrt`; when `<tgmath.h>` is active, normal recursive macro expansion lets the standard type-generic `sqrt` macro select the appropriate precision. Generic-only names such as `dadd` receive dedicated Greek aliases.

## D013 — Historical C knowledge is retained, not deleted

**Decision:** when a C revision deprecates, removes, or supersedes a facility,
Ελληνικά-C keeps the old facility documented with explicit standard/status labels
and migration context.

**Reason:** learners and maintainers encounter decades of real C source. Removing
old material would make the reference less useful and erase the reason modern
constructs exist. Retention does not mean recommendation: unsafe or obsolete APIs
must be clearly marked as such.

## D014 — Standards coverage and host capability are separate truths

**Decision:** `coverage` describes the project/reference against independent
standard-facing manifests. `features` uses real compile probes to describe the
local compiler/header implementation.

**Reason:** compilers and libc implementations adopt standards incrementally.
`__STDC_VERSION__` can lag individual facilities, and a complete documentation
catalog says nothing about whether a particular host has shipped the API yet.

## v0.14 — Freeze Unicode behavior per release

Unicode identifier normalization/linting uses a checked-in generated table rather
than whatever Unicode database happens to exist on the build host. Updating the
table is explicit (`make unicode-tables`) and must be documented/versioned.

## v0.14 — Diagnose NFC; never silently normalize source

Identifiers are compared with NFC-aware logic and non-NFC spellings receive an
explicit suggested form. The linter does not rewrite source automatically. This
keeps source changes reviewable and prevents a diagnostic tool from changing program
text behind the programmer's back.

## v0.14 — Conservative confusables, not a false UTS #39 claim

The first confusable detector covers a targeted set of high-value Greek/Latin/
Cyrillic lookalikes. It is intentionally narrower than full Unicode UTS #39.
Documentation and diagnostics must say so.

## v0.14 — Trust official Ελληνικά-C aliases during script linting

Some project vocabulary intentionally contains internationally established technical
substrings such as `bit` and `float`. Known catalog aliases are therefore exempt
from ELU003/ELU004 mixed-script/confusable warnings. This avoids the project warning
about its own shipped API; it does not freeze terminology permanently.


## v0.15 — Compiler first, Greek explanation second

**Decision:** Ελληνικά-C never substitutes a translated/paraphrased diagnostic for
the host compiler output. The native diagnostic is replayed first; teaching help is
a separate section with a stable ELDxxx ID. Exit status remains native.

**Reason:** learners should learn to recognize real GCC/Clang/MSVC diagnostics while
still receiving Greek conceptual help. Hiding the original message would make the
project a dependency rather than a bridge to conventional C tooling.

## v0.15 — Do not force compiler locale for matching

**Decision:** diagnostic matching is best-effort against known textual patterns and
does not set `LC_ALL=C` or add compiler flags solely to make parsing easier.

**Reason:** changing the native compiler output violates the preservation goal. A
non-English or unknown diagnostic may receive no Greek explanation, but it remains
fully visible and authoritative. Future platform-specific structured mechanisms may
be added only if they preserve that property.

### External docs never override canonical reference
Community/local JSON is a separate rendered layer with provenance. It cannot replace
canonical catalog fields. The update cadence may be faster than binary releases.

### Bilingual CLI aliases normalize to one implementation
English and natural Modern Greek spellings are first-class aliases of the same internal
command/option. Short/compiler flags remain conventional. Typo matching can suggest but
never execute an inferred command.

### Examples are a primary teaching surface
Reference pages should make it easy to manually type, predict, run and modify examples,
not merely display snippets as decoration.

## D015 — One capability model feeds human, JSON and portability views

**Decision:** live host probes are collected once into one internal report. Text output,
machine-readable JSON, cache snapshots and portability guidance are renderings/consumers
of that report.

**Reason:** duplicated probe logic would drift and could make the same Ελληνικά-C binary
claim contradictory host capabilities. A cached report is labeled/used as a snapshot, not
as proof that the current environment is unchanged.

## D016 — Contextual typo suggestions remain suggestions

**Decision:** `ELS001` may compare an undeclared compiler identifier with identifiers in
the current source and with known Ελληνικά-C/C entries, including Unicode-normalized
comparison, but it must never rewrite source or silently select a candidate.

**Reason:** Greek accents and Unicode compiler escaping make contextual suggestions very
useful, but the compiler/source remain authoritative and ambiguity must stay visible.

## v0.18 — Community Git packs fail closed on integrity mismatch

**Decision:** user-controlled local JSON packs remain directly editable, but the Git-distributed
community repository is rendered only when `community-manifest.json` is valid and every
`packs/*.json` file matches the repository `SHA256SUMS` inventory. Missing, mismatched,
invalid, or unlisted files disable the Git/community layer for that docs export.

**Reason:** external docs are intentionally updateable independently from the binary. That
benefit must not silently turn a partial/corrupt checkout into trusted-looking manual content.
Canonical embedded documentation must always remain available even when the external layer fails.

## v0.18 — Integrity and authenticity are separate claims

**Decision:** SHA-256 is used to prove byte-level consistency with the checked-out repository
manifest, not publisher identity. `docs status` may report whether the current Git commit verifies
under the local Git/GPG trust configuration, but Ελληνικά-C does not yet ship a hard-coded
publisher key or claim that an unsigned repository is authentic.

**Reason:** a malicious publisher can change both a pack and its checksum. Hash verification and
publisher authentication solve different problems and the documentation should teach that distinction.

## v0.18 — Native execution evidence is required for platform validation

**Decision:** a target counts as validated only after the exact Ελληνικά-C executable is run on that
OS/architecture and the native validation harness passes. Cross-target compilers, syntax probes, and
successful cross-linking are useful preflight but do not upgrade the target to “validated”.

**Reason:** the project depends on Unicode argv/filesystem behavior, host compiler discovery, C headers,
process spawning, executable output and native SDK/runtime semantics. Those cannot be proven merely from
a foreign host's cross-compiler.

## v0.18 — Exact-binary platform reports stay outside the binary

**Decision:** `PLATFORM-VALIDATION.json` records the executable SHA-256 and is distributed as evidence
alongside a release, not embedded inside the executable it hashes. `PLATFORM-STATUS.md` and the report
schema are embedded.

**Reason:** embedding the exact hash of an executable inside that same executable creates a recursive
identity problem. External evidence can bind unambiguously to the final artifact without that recursion.

## v0.19 — A trusted signer pin must bind the rendered working tree to signed HEAD

**Decision:** users may pin one exact Git signing fingerprint for the configured community
repository. When a pin exists, community packs are rendered only if ordinary SHA-256 integrity
passes, `git status` shows the documentation manifest/checksums/packs exactly match `HEAD`, and
Git reports a good signature whose fingerprint exactly matches the local pin.

**Reason:** verifying only the signature on `HEAD` is insufficient if the working tree was modified
and `SHA256SUMS` was recomputed afterward. The signed commit must cover the exact bytes that are
being rendered. The trusted fingerprint is configured locally, outside the repository.
Local JSON packs require no publisher signature.

## v0.19 — Validation infrastructure is portable; validation claims are still native evidence

**Decision:** the self-contained binary exports a `platform-kit` containing the same native validation
harness and OS launchers used by maintainers. Exporting or cross-running the kit does not validate a
target; only a passing run of the exact binary on that target does.

**Reason:** removing the source-checkout dependency makes Windows/macOS/ARM validation easier to
collect without weakening the evidence standard established in v0.18.

## v0.20 — Editor vocabulary must be generated from the canonical catalog

**Decision:** Vim/Neovim syntax entries are generated from `docs/catalog.json`; maintainers must not
copy Greek aliases into a separate hand-maintained editor list.

**Reason:** a second vocabulary table would inevitably drift from the compiler headers/reference and
could highlight obsolete or missing names. The editor is another view of the same language surface.

## v0.20 — Syntax highlighting expresses semantics, not a project color scheme

**Decision:** Ελληνικά-C defines semantic groups and links them to standard Vim highlight groups.
It does not ship `guifg`, `ctermfg`, `guibg`, or `ctermbg` colors.

**Reason:** users should keep their existing colorscheme and accessibility preferences. The project
should identify “this is a type/function/conditional” rather than deciding what teal/orange means.

## v0.20 — C indentation remains authoritative

**Decision:** `indent/ellinika-c.vim` reuses Vim's standard C indentation rather than implementing a
Greek-specific indentation engine.

**Reason:** Ελληνικά-C deliberately preserves C grammar and punctuation. Different indentation logic
would imply a language divergence that does not exist and would create unnecessary maintenance risk.

## v0.21 — Baseline native validation belongs in the binary

**Decision:** the portable baseline validation matrix is implemented inside Ελληνικά-C itself and
exposed as `platform validate|επικύρωση`.

**Why:** requiring Python on every Windows/macOS/ARM64 validation target creates an avoidable
bootstrap dependency for a project whose central deployment model is one self-contained native
executable. The binary can already hash files, write temporary source, invoke its native compiler,
export embedded resources and spawn child processes, so it can test those responsibilities itself.

**Boundary:** this is not allowed to become a circular self-certification claim. The independent
Python harness remains and checks the built-in report's exact binary hash before running a second
implementation of the smoke matrix. Platform claims still require the exact executable to run on the
real target.

## v0.21 — Missing editors are SKIP, never PASS

**Decision:** `editor test all` reports absent Vim/Neovim executables as `SKIP`. Explicitly asking for
an unavailable editor returns an error.

**Why:** exporting compatible-looking Vimscript is evidence of packaging, not evidence that a specific
Vim/Neovim runtime accepted it. This keeps the same evidence discipline used for OS/architecture
validation.

## v0.21 — Reproducibility claims must name their scope

**Decision:** Ελληνικά-C requires byte-identical repeat builds under the same source/toolchain/host
environment, but does not claim byte identity across unrelated compilers, SDKs or operating systems.

**Why:** deterministic generation and path-independent builds are valuable release properties. GCC,
MSVC and Apple Clang are independent implementations and may legitimately produce different native
objects. The reproducibility report therefore records a scoped statement instead of using the word
“reproducible” without qualification.

## v0.21 — Clean source archives are deterministic products

**Decision:** source ZIP creation is performed by `tools/package.py` with sorted members and normalized
ZIP metadata, while generated build/docs/editor/resource outputs and release-side evidence files are
excluded.

**Why:** a source archive should be reproducible from the versioned source tree and should prove that
`make` reconstructs generated artifacts. Shipping stale generated output weakens that test and makes
archive hashes depend on filesystem timestamps rather than source content.
## v0.22 — Do not reimplement the native compiler option parser

**Decision:** `compile` and `preprocess` consume only explicitly documented Ελληνικά-C-owned long
options. Other arguments are forwarded unchanged and in order to the detected host compiler. `--`
ends Ελληνικά-C interpretation and forwards every later argument verbatim. Conventional short options
such as `-o`, `-I` and `-D` belong to the native compiler, not to an Ελληνικά-C allow-list.

**Reason:** GCC, Clang, MSVC and their linkers evolve independently and expose far more switches than
Ελληνικά-C should duplicate. Rejecting unknown options makes the teaching wrapper less compatible with
real C rather than more. Transparent pass-through preserves access to the actual toolchain while the
wrapper remains responsible only for its Greek vocabulary/header/diagnostic concerns.


## v0.23 — Generated editor coverage must be proven by the editor runtime

**Decision:** a catalog alias is not counted as Vim-highlighted merely because its name appears in
`syntax/ellinika-c.vim`. The regression suite must ask a real Vim syntax engine to classify every
usable alias.

**Why:** v0.23 found 125 long UTF-8 Greek aliases that were correctly generated but silently ignored
by `:syntax keyword` because Vim's documented 80-character limit behaves as an 80-byte practical
boundary in the validated build. Text-generation tests alone gave a false 1,543/1,543 success.

**Implementation rule:** aliases at or below 80 UTF-8 bytes use the faster keyword table; longer
aliases use boundary-safe `:syntax match` expressions. The actual 1,543-alias corpus test protects
this partition as the vocabulary evolves.

## v0.23 — Lifecycle highlighting is informational and standard-selectable

**Decision:** Vim may visually distinguish deprecated/removed Ελληνικά-C vocabulary according to an
editor target edition (`c11`, `c17`, `c23`), but this editor setting never changes compiler options.

**Why:** historical retention is a teaching feature. A learner reading C11 source should not see
`ATOMIC_VAR_INIT` as invalid merely because C23 removed it, while a learner writing C23 should receive
a visible cue. Keeping the editor view separate from compilation preserves the wrapper/compiler
boundary.

## v0.23 — Linux is the primary release platform; extra target evidence is additive

**Decision:** real Windows/macOS/ARM64 native validation remains desirable and must never be faked,
but absence of those runs no longer blocks the Linux-primary v1.0 scope. Future reports remain tied
to exact executable hashes and can promote target-specific confidence when real systems are
available.

**Why:** the project can improve the experience that is directly testable now instead of guessing
about unavailable SDKs/toolchains. Any future target run that exposes a real correctness problem is
still a real bug; only the absence of unrun evidence has moved off the critical path.
