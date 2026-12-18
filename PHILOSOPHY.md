# Ελληνικά-C — Project philosophy

## Purpose

Ελληνικά-C exists to make **the mental model of real C understandable in Modern
Greek** without creating a separate runtime or misleading pseudo-language. A
learner should be able to begin with Greek terminology, solve real problems, read
old and new C source, and eventually use ordinary international C documentation
without relearning programming.

> **Greek on the surface; genuine ISO C underneath.**

## Principles

1. **Preserve C semantics.** Pointers, object representation, storage duration,
   integer behavior, sequencing, ABI rules, undefined behavior and the standard
   library remain C.
2. **Translate concepts, not spelling.** Prefer semantically useful Modern Greek
   over transliteration or mechanically literal dictionary translation.
3. **Keep conventional names visible.** Every documentation surface should show
   `Greek → C`; Ελληνικά-C is a bridge, not a closed dialect.
4. **Retain historical knowledge.** Removed, obsolete, deprecated and compatibility
   constructs remain documented with the standards in which they existed and the
   reason they changed. Old C source is part of learning C.
5. **Do not confuse history with recommendation.** Keeping `gets`, K&R-style
   declarations, old bool/alignment macros, etc. in the reference does not mean
   new code should use them.
6. **Use symbols where symbols teach.** Operators such as `*`, `&`, `->`, `%` and
   `[]` remain ordinary C.
7. **Be explicit where distinctions matter.** Precision/type suffix families get
   meaningful Greek names rather than obscure transliterations.
8. **Do not fake capabilities.** Syntax that cannot be aliased is documented as
   such. A fully documented C23 API is not assumed to exist on the local libc.
9. **Do not reimplement libc.** Greek standard-library names use the platform's
   real C library.
10. **Separate standards coverage from host support.** Standards-facing manifests
    answer what C defines; `features` compile probes answer what this machine accepts.
11. **Documentation is a product feature.** CLI, man and offline HTML should be
    useful, with PHP-manual-like explanation depth and cppreference-like organization.
12. **Examples are executable documentation.** Examples shown by the project belong
    in regression tests.
13. **One native self-contained tool per platform.** The binary embeds project
    resources; compilation still uses the native compiler available on the host.
14. **Continuity is part of correctness.** Architecture, philosophy, decisions,
    status, roadmap and test history live with the code and inside the release binary.
15. **Tooling order matters.** Host awareness and source correctness come before
    syntax-highlighting polish; Vim/Neovim support should reuse the stable tokenizer/
    vocabulary model rather than inventing a separate grammar too early.

## Change policy

The philosophy may evolve. When intended behavior changes, update implementation,
tests, docs and decisions together. Tests protect intended behavior; they are not
an excuse to preserve an acknowledged design mistake forever.

## Unicode source philosophy (v0.14)

Greek source text is semantic program data, not merely something that looks right
on screen. Visually identical identifiers may have different code-point sequences,
and visually similar Greek/Latin/Cyrillic letters can hide mistakes. Ελληνικά-C
therefore diagnoses source representation problems but **never silently normalizes
or rewrites the programmer's file**.

Normalization follows NFC-oriented identifier guidance and is pinned to a frozen
Unicode release for deterministic builds. Confusable analysis is deliberately
Greek-focused and conservative; the project must not claim complete UTS #39
conformance unless it actually implements that specification.


## Compiler diagnostic philosophy (v0.15)

The host compiler remains the authority for syntax/type diagnostics. Ελληνικά-C
may add teaching context, but it must not paraphrase *instead of* the compiler,
change the compiler exit status, force a diagnostic locale merely to simplify
matching, or imply that a textual pattern matcher is a second semantic analyzer.

Normal `compile` therefore replays the diagnostic bytes it captured from the host
compiler before printing a clearly separate Greek section. `--raw-diagnostics` is
a permanent escape hatch. If no rule matches, nothing is added. Cross-platform
validation should improve rule coverage over time without weakening this invariant.

## Learn by typing

Examples are not decoration. A primary teaching loop is: manually type a small complete
program, predict it, run it, then alter values, names, types or conditions. This reflects
how practical programming intuition is often built.

## Layered documentation and community knowledge

The embedded canonical reference remains authoritative for Ελληνικά-C/C facts. External
community and local JSON notes may add examples, tips and personal explanations without
waiting for a binary/package-manager release. They must retain visible provenance and
may augment, never silently replace, canonical documentation. Users may keep/edit packs
fully offline.

## External teaching content should be fast-moving but visibly less authoritative

The embedded canonical reference and historical standards material are release-versioned and
remain the authoritative baseline. Community/local JSON exists precisely so examples and human
explanations can improve without waiting for a package-manager release. That faster cadence must
not blur provenance: local notes are user-controlled, community notes are external, and neither
may silently replace canonical C facts.

For community Git content, Ελληνικά-C verifies repository consistency before rendering it. It also
teaches the distinction between **integrity** (the bytes match the repository's recorded hashes) and
**authenticity** (a trusted identity actually published those bytes). The project should never call
a checksum a signature or imply a stronger trust guarantee than it has actually verified.

## Platform support is evidence, not aspiration

Build targets and cross-compilers are useful preparation. A platform becomes “validated” only when
the program actually runs there and its native compiler/SDK, Unicode CLI/filesystem behavior, docs
export and compilation bridge have been exercised. Unsupported/untested platforms should remain
explicitly labeled rather than being promoted by optimistic wording.

## Local trust settings for community documentation

A community repository can publish checksums and signatures. Anyone able to replace
the repository could also replace a signing key distributed with it. Ελληνικά-C
stores the trusted signer fingerprint separately in the local configuration.
If a fingerprint is pinned, a mismatch blocks the community pack. Local notes
remain directly editable and do not require a publisher signature.

## Editor tooling should reveal structure without creating a second language

Syntax highlighting is educational: learners should be able to distinguish control flow, types,
functions, constants and operators visually while still seeing ordinary C punctuation and structure.
Editor support therefore follows the same “Greek on the surface; genuine C underneath” rule as the
headers and documentation. It inherits C parsing/indentation where possible and derives Greek tokens
from the canonical catalog. The active Vim or Neovim color scheme supplies the colors.


## Validation should minimize bootstrap dependencies

A self-contained native executable should be able to establish its baseline runtime evidence without
requiring a scripting language that may not exist on a fresh Windows/macOS/ARM machine. Ελληνικά-C
therefore carries its baseline validation matrix inside the binary. Independent external harnesses
remain valuable specifically because they can cross-check the self-test rather than because the
binary is unable to inspect itself.

## Reproducibility must be precise rather than ceremonial

Repeatable generation matters: the same versioned source, compiler/toolchain and environment should
not produce different Ελληνικά-C binaries merely because the checkout directory or ZIP timestamp
changed. Release tests therefore compare independent clean builds and deterministic source archives.
The project does not stretch that statement into an unjustified claim that unrelated compilers or
operating systems must emit byte-identical native code.
