# References

The Ελληνικά-C team writes the text and examples in this manual. The sources below help us check C behavior, trace changes between editions and organize the reference pages.

## Standards and drafts

For conformance questions, consult the published edition of ISO/IEC 9899 that applies to your program. For implementation details, check the documentation for your compiler and C library. We use public drafts to cross-check names, declarations and behavior.

- [WG14, the ISO C working group](https://www.open-std.org/jtc1/sc22/wg14/)
- [WG14 N1570 (PDF)](https://www.open-std.org/jtc1/sc22/wg14/www/docs/n1570.pdf) — sections 7.3, 7.17, 7.21, 7.26 and 7.29
- [WG14 N3220 (PDF)](https://www.open-std.org/jtc1/sc22/wg14/www/docs/n3220.pdf) — sections 7.12, 7.24 and 7.29, Annexes F and K, and the library summaries in Annex B

## Manual structure and content

### cppreference

We use cppreference to check the list of symbols, their behavior and the editions in which they appear. Its organization inspired the separate language and library indexes, version labels, header guides and links between individual entries.

- [C reference](https://en.cppreference.com/w/c)
- [Language](https://en.cppreference.com/w/c/language) and [keywords](https://en.cppreference.com/w/c/keyword)
- [Standard library headers](https://en.cppreference.com/w/c/header) and [types](https://en.cppreference.com/w/c/types)

### PHP manual

The [PHP manual](https://www.php.net/manual/en/) inspired the reading order of each function page. The description and declaration come first, followed by parameters, return values, examples, notes, warnings and related entries. We write our own explanations and examples without copying text or code from either site.

- [Function arguments](https://www.php.net/manual/en/functions.arguments.php)
- [The strlen function](https://www.php.net/manual/en/function.strlen.php)
- [Arrays](https://www.php.net/manual/en/language.types.array.php)

## C editions and compatibility

### Historical checks in v0.13

We compared the [history of C](https://en.cppreference.com/w/c/language/history) and the [C23 overview](https://en.cppreference.com/w/c/23) with WG14 materials. Milestones include the C89/C90 standards, the C95 amendment on wide characters and `<iso646.h>`, the C11 memory model for atomics and threads, and the corrections in C17. C23 was published as ISO/IEC 9899:2024 with `__STDC_VERSION__` set to `202311L`.

### Compatibility checks in v0.12 and v0.13

- In C23, [stdbool.h](https://en.cppreference.com/w/c/header/stdbool) drops the macros `bool`, `true` and `false`. The macro `__bool_true_false_are_defined` remains deprecated.
- C23 removes the C11 convenience macros from `<stdalign.h>`. Both `alignas` and `alignof` are keywords.
- C23 deprecates [stdnoreturn.h](https://en.cppreference.com/w/c/header/stdnoreturn) and `_Noreturn`.
- The header `<iso646.h>` still defines 11 macros for alternative operator spellings.
- The v0.12 inventory for `<tgmath.h>` records 102 named macros and the version symbol. It tracks conditional complex and decimal floating-point support separately.

## Library checks by release

### v0.7 — Header inventories

After checking `<ctype.h>`, `<string.h>`, `<stdio.h>` and `<stdlib.h>`, we compared the primary symbols and C23 additions in six more headers with cppreference. These were `<stdint.h>`, `<inttypes.h>`, `<time.h>`, `<uchar.h>`, `<wctype.h>` and `<wchar.h>`. Work on `<math.h>` was still in progress.

### v0.8 and v0.9 — Floating-point values

In C23, `<float.h>` defines `__STDC_VERSION_FLOAT_H__` as `202311L`. We checked rounding and evaluation, precision, ranges, smallest positive values, infinity and NaNs, including signaling NaNs, for `float`, `double` and `long double`.

The cppreference page marked parts of its IEC coverage as incomplete. We kept conditional IEC extensions separate from the 46 primary names.

### v0.10 — Numerical functions

We checked `<float.h>`, `<fenv.h>`, `<limits.h>`, `<stddef.h>` and `<math.h>` against Annex B of N3220. The main `<math.h>` inventory separates non-decimal functions from those requiring `__STDC_WANT_IEC_60559_EXT__`. Decimal floating-point support also has a separate profile.

### v0.12 — Threads, bits and other headers

We compared the C23 header version table, cppreference and WG14 drafts for `<locale.h>`, `<signal.h>`, `<setjmp.h>`, `<stdarg.h>`, `<stdatomic.h>`, `<threads.h>`, `<stdbit.h>` and `<stdckdint.h>`. We corrected the binary format macros in `<inttypes.h>` and the header version macro in `<complex.h>`.

## Standards corrections

### December 17 — Bit operations and string lengths

The bit rotations discussed in WG14 N3367 and [N3593 (PDF)](https://www.open-std.org/jtc1/sc22/WG14/www/docs/n3593.pdf) were adopted for the [C2y draft](https://www.open-std.org/jtc1/sc22/wg14/issues/c2y/log.html). All 12 aliases remain available outside the primary C23 inventory.

The [C23 text, section 7.18](https://cstd.eisie.net/c23) and the [stdbit.h summary](https://en.cppreference.com/c/header/stdbit) underpin the entries for type-specific and type-generic operations. Examples exercise value bits. The manual explains when a bit ceiling of zero indicates that the result cannot be represented.

The alias for [strnlen](https://pubs.opengroup.org/onlinepubs/9799919799/functions/strlen.html) is available as a POSIX extension. ISO C23 does not include it in `<string.h>`. The POSIX [wcsnlen interface and its feature-test requirements](https://man7.org/linux/man-pages/man3/wcsnlen.3.html) differ from the optional `wcsnlen_s` in Annex K.

### Bilingual reference review

C90 already defined `wchar_t` in `<stddef.h>`. The wider library for wide characters came later. We also checked the following entries.

- [Bounded formatting with snprintf in C99](https://en.cppreference.com/c/io/printf)
- [Complex number construction in C11](https://en.cppreference.com/c/numeric/complex/CMPLX)
- [HUGE_VAL and its C99 variants](https://en.cppreference.com/c/numeric/math/HUGE_VAL)

Generic atomic signatures use `A`, `C` and `M` as type placeholders. Macro descriptions show how to call a macro and cannot serve as replacement definitions. Historical notes for a family summarize the catalog profile. They do not certify every clause independently.

## Unicode and compiler messages

### v0.14 — Identifier checks

- [Unicode Standard Annex #31, Unicode Identifiers and Syntax](https://www.unicode.org/reports/tr31/) informs normalization for identifier comparison.
- [Unicode Technical Standard #39, Unicode Security Mechanisms](https://www.unicode.org/reports/tr39/) distinguishes mixed scripts from visually confusable characters.

The v0.14 checker implements full NFC normalization. Its checks for visually similar characters cover a limited set focused on Greek, so full UTS #39 conformance is outside its scope.

### v0.15 — Diagnostics

The ELD rules use short fragments and codes to recognize common GCC, Clang and MSVC messages. The explanations and examples are original. For details on a specific platform, consult the compiler output and documentation.

## Platform checks and reproducibility

Reports of local features and portability come from compiling small tests on the host. The embedded JSON schemas describe the project's report formats. To confirm support for Windows, macOS or ARM, run the exact binary in the target environment. Having a cross-compiler alone cannot verify runtime behavior.

### v0.19 — Signatures and test material

- The local Git installation supplies signature metadata through `%G?`, `%GF`, `%GS` and `%GT`. Git handles OpenPGP and SSH signing.
- The check with `git status --porcelain` detects local changes to community notes, even if someone recalculates their hashes after a signed commit.
- The project embeds its own executable platform tests directly from `platform-kit/`.

### v0.21 — Reproducible builds

The project maintains the built-in validator, independent Python check, editor self-test, reproducibility check and deterministic source packager. Results apply to the source files, toolchain and environment recorded for each test.
