# Reference sources and documentation policy

Ελληνικά-C documentation is original. It does not copy article prose, examples, or page text from cppreference or the PHP manual.

## Structural/reference sources

### cppreference — C

Used to audit current language/library surface and as inspiration for information architecture:

- C reference: https://en.cppreference.com/w/c
- C language: https://en.cppreference.com/w/c/language
- C keywords: https://en.cppreference.com/w/c/keyword
- C standard-library headers: https://en.cppreference.com/w/c/header

Useful patterns borrowed at a high level include language-vs-library separation, standard-version markers, header organization, per-symbol reference pages, and strong cross-linking.

### PHP manual

Used as UX inspiration for readable function documentation:

- PHP manual: https://www.php.net/manual/en/
- Function arguments: https://www.php.net/manual/en/functions.arguments.php
- Representative function page (`strlen`): https://www.php.net/manual/en/function.strlen.php

The useful pattern is the human reading order: description/signature, parameters, return values, examples, notes/warnings, and related material.

## Normative authority

For normative language-lawyer questions, consult the applicable ISO/IEC 9899 C standard and the documentation for the target compiler/libc implementation. Ελληνικά-C aims to teach, translate terminology, cross-reference, and improve discoverability; it is not a replacement for the normative specification.

## Copyright/content policy

- Ελληνικά-C prose is written specifically for this project.
- Ελληνικά-C examples are original.
- External sites may inform factual auditing and documentation organization, but their prose/examples are not copied into the generated manual.

## v0.7 audit notes

Primary header manifests and C23 additions were checked against the current cppreference C header pages. v0.7 adds exact primary manifests for `<stdint.h>`, `<inttypes.h>`, `<time.h>`, `<uchar.h>`, `<wctype.h>`, and `<wchar.h>` in addition to the earlier `<ctype.h>`, `<string.h>`, `<stdio.h>`, and `<stdlib.h>` audits. `<math.h>` continues to expand but is not yet declared complete. Individual behavior prose in Ελληνικά-C remains original; cppreference is used for symbol inventory, standards/version metadata, and semantic cross-checking. PHP manual page structure remains the UX model for description/signature/parameters/return/examples/notes/see-also ordering.

## v0.8/v0.9 numerical audit notes

The numerical work cross-checks the current C23-oriented cppreference header
pages and the public WG14 C23 draft material where useful. In particular,
`<float.h>` C23 defines `__STDC_VERSION_FLOAT_H__` as `202311L`; the primary
characteristic/special-value inventory includes rounding/evaluation macros,
float/double/long-double precision/range families, true minima, infinity/NaN and
C23 signaling-NaN names.

The cppreference `<float.h>` page itself labels some IEC extension material as
incomplete. Ελληνικά-C therefore treats conditional IEC extension families as a
separate future audit rather than using them to inflate or invalidate the
primary 46-name manifest.


## v0.10 math audit notes

The v0.10 exact numerical manifests were cross-checked against the public WG14 C23 draft N3220, especially Annex B's library summaries for `<float.h>`, `<fenv.h>`, `<limits.h>`, `<stddef.h>` and `<math.h>`. The primary `<math.h>` manifest tracks the non-decimal C23 synopsis separately from interfaces that require `__STDC_WANT_IEC_60559_EXT__`; decimal floating-point remains a separate future conditional profile.

The standard draft is used for factual symbol inventory and semantics cross-checking. Ελληνικά-C does not reproduce its prose.

## v0.12 foundational/concurrency/C23-bit audit notes

The v0.12 inventories were cross-checked against the current C23-oriented
cppreference pages for `<locale.h>`, `<signal.h>`, `<setjmp.h>`, `<stdarg.h>`,
`<stdatomic.h>`, `<threads.h>`, `<stdbit.h>` and `<stdckdint.h>`, plus the C23
standard-header feature-macro table and public WG14 draft material where a
cppreference synopsis is marked incomplete. `inttypes.h` was corrected for C23
binary format macros and `complex.h` for its C23 header-version macro. External
sources inform symbol inventory/version metadata only; Ελληνικά-C prose and examples remain original.


## v0.12 compatibility/tgmath audit notes

The v0.12 manifests were cross-checked against current cppreference C header pages and the C23-oriented `<tgmath.h>` synopsis. Important distinctions recorded in the project:

- `<stdbool.h>`: `bool`, `true`, `false` macros are removed in C23; `__bool_true_false_are_defined` remains deprecated.
- `<stdalign.h>`: C11 convenience macros are removed in C23 because `alignas`/`alignof` are keywords.
- `<stdnoreturn.h>` and `_Noreturn` are deprecated in C23.
- `<iso646.h>` continues to document 11 alternative operator macro spellings.
- `<tgmath.h>` C23 primary synopsis includes 102 named macros/version symbol plus conditional complex and decimal-floating profiles.

Reference starting points: cppreference C header pages and WG14 public draft/working material. Prose in Ελληνικά-C remains original.

## v0.13 historical-reference notes

Historical timeline/version facts were cross-checked against the current
cppreference **History of C** page and public WG14/C23 material. Important retained
facts include C89/C90 standardization, the C95 wide-character/`iso646.h` amendment,
C11 atomics/thread memory-model additions, C17's defect-report-focused revision,
and C23's publication as ISO/IEC 9899:2024 with `__STDC_VERSION__ = 202311L`.

Compatibility-header status was cross-checked against the current C reference for
`<stdbool.h>`, `<stdalign.h>`, `<stdnoreturn.h>` and the C23 obsolete/deprecated
feature list. All Ελληνικά-C historical prose is original.

Reference starting points:

- https://en.cppreference.com/w/c/language/history
- https://en.cppreference.com/w/c/23
- https://en.cppreference.com/w/c/header/stdbool
- https://en.cppreference.com/w/c/header/stdnoreturn
- https://en.cppreference.com/w/c/types
- https://www.open-std.org/jtc1/sc22/wg14/

## Unicode source-lint references — v0.14

- Unicode Standard Annex #31, *Unicode Identifiers and Syntax*: https://www.unicode.org/reports/tr31/
- Unicode Technical Standard #39, *Unicode Security Mechanisms*: https://www.unicode.org/reports/tr39/

UAX #31 informs the use of normalization for identifier comparison. UTS #39 informs
the distinction between mixed scripts and confusable characters. Ελληνικά-C v0.14
implements full NFC normalization but only a conservative Greek-focused confusable
subset; it does not claim full UTS #39 conformance.


## Compiler diagnostics policy — v0.15

The ELD rule prose and examples are original Ελληνικά-C material. Textual match
patterns are short factual fragments/codes used to recognize common GCC/Clang/MSVC
diagnostics; the project does not reproduce compiler manuals or replace the target
compiler documentation. Exact platform behavior remains authoritative in the
compiler's own output and documentation.

- PHP Manual page-structure inspiration: https://www.php.net/manual/en/language.types.array.php

## Runtime capability observations

Host feature/portability output is generated from real local compile probes, not from an
external compatibility database. The embedded JSON Schemas describe Ελληνικά-C's report
format; they are project-authored interface definitions, not standards claims. Real
Windows/macOS/ARM validation must be recorded from those target environments rather than
inferred from cross-target compiler presence.

## v0.19 trust / validation implementation sources

- Git pretty-format signature metadata (`%G?`, `%GF`, `%GS`, `%GT`) is consumed only through the
  local Git installation. Git handles OpenPGP and SSH signing.
- `git status --porcelain` is used as a machine-readable cleanliness check so a signed commit cannot
  authenticate modified/rehashed community documentation bytes.
- The native validation kit is project-owned executable test material and is embedded verbatim from
  `platform-kit/`; it is not external standards documentation.


## v0.21 validation and reproducibility implementation notes

The built-in platform validator, independent Python cross-check, editor runtime self-test,
reproducibility checker and deterministic source-packaging tool are project-authored test/release
infrastructure. They do not introduce new external standards claims. Native platform evidence must
come from executing the exact binary on that platform; reproducibility evidence is reported with its
explicit same-source/toolchain/environment scope.

## December 17 standards corrections

- WG14 N3367 / N3593: bit rotations were adopted for the C2y draft, not C23. The 12 rotation spellings remain available as aliases but are excluded from the C23 primary inventory. See https://www.open-std.org/jtc1/sc22/WG14/www/docs/n3593.pdf and https://www.open-std.org/jtc1/sc22/wg14/issues/c2y/log.html.
- POSIX `strnlen` is not an ISO C23 string.h interface. See https://pubs.opengroup.org/onlinepubs/9799919799/functions/strlen.html and the ISO C string.h synopsis. The alias is retained as a conditional POSIX extension.

The expanded C23 bit reference uses the ISO C23 bit utility synopsis and behavior in section 7.18; the typed and type-generic forms are distinguished. Original examples check value-bit operations; the reference explains the zero sentinel for unrepresentable bit ceilings. Reference: https://cstd.eisie.net/c23 (section 7.18) and https://en.cppreference.com/c/header/stdbit.

## Reference audit for the bilingual manual

The historical profiles distinguish C90 wchar_t in stddef.h from the later
wide-character library, C99 bounded formatting and C11 complex constructors.
The generic atomic signatures use type placeholders A, C and M. Macro synopses
are descriptions of call syntax. They are unsuitable as replacement definitions.

- WG14 N1570, especially clauses 7.3, 7.17, 7.21, 7.26 and 7.29, https://www.open-std.org/jtc1/sc22/wg14/www/docs/n1570.pdf
- WG14 N3220 working draft, especially clauses 7.12, 7.24, 7.29, Annex F and Annex K, https://www.open-std.org/jtc1/sc22/wg14/www/docs/n3220.pdf
- POSIX wcsnlen and its feature-test requirements, https://man7.org/linux/man-pages/man3/wcsnlen.3.html
- C99 snprintf, https://en.cppreference.com/c/io/printf
- C11 complex constructors, https://en.cppreference.com/c/numeric/complex/CMPLX
- HUGE_VAL and C99 variants, https://en.cppreference.com/c/numeric/math/HUGE_VAL

The POSIX wcsnlen interface retained as an extension differs from the optional
Annex K wcsnlen_s. Working drafts support technical cross-checks. The published
edition governs conformance. Family-level historical notes record the catalog
profile and do not claim independent clause-by-clause verification.
