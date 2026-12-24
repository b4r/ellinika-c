# Ελληνικά-C documentation and Linux validation

Run `make version` for the current source
version or `ellinika-c --version` for an installed executable. The last
published tag and a working tree can differ. The current manual contains
1,604 entries in each language, 1,554 full Greek names, 1,538 short forms, 258 compatibility aliases and 50 reference-only entries.

| Material | Scope |
|---|---|
| C++ reference | 1,966 mappings with 3,911 macro spellings, two namespace forms, nine introductory pairs and 1,044 worked pairs for 94 language names and 1,872 library names. C++ counts are separate from the C reference. |
| C++ header and member guides | 107 header exercises, 201 optional methods with 48 worked example pairs. 102 headers contribute named aliases. Five macro guides use conventional spellings. |
| C++ coverage limits | The header list and keyword inventory use N4950 tables 5, 6, 24 and 25. The 80 usable keywords have mappings. The reserved word register is documented. Header presence does not measure overload coverage. |
| C++ name checks | The 61 inventories check 1,694 header and name combinations. These include 250 names in `<cmath>` and 231 in `<type_traits>`. The counts exclude overloads and macros. The manual connects 471 C entries to their C++ counterparts in each language. |
| C++ analysis | `explain`, `lint` and `portability` work without a compiler. The C++ mode check covers known names and reports `host_probed: false`. |
| C++ host support | `features --std c++17`, `c++20` and `c++23` check the selected C++ driver. At C++23 the catalog covers 107 headers. |
| Compiler discovery | `CC` and `CXX` take precedence, followed by GCC One next to the executable and then the system search path. |
| Source translation | Both directions for C and C++. Full and short Greek spellings can also be selected for existing Greek code. The optional full example check generates three new variants per pair. |
| Reference | 855 C declarations or generic and macro synopses, including 68 callable macro entries tracked in addition to the 787 named functions |
| Numeric literals | Six helpers with full and short names. The integer helpers work in both languages. C decimal support depends on the compiler. |
| Practice | 1,619 paired reference programs, 31 paired header programs and 16 paired introductory lessons |
| Header guides | 31 localized guides, each with a guided reading and practice sequence |
| Field audit | Both languages have notes and history for every entry. The callable set also has synopses, applicable parameters, return semantics and explained pairs. |
| Translation parity | Added missing translations for 164 warnings, 267 portability notes and the result of `sizeof`. Tests check matching fields and the corresponding sections in the generated editions. |
| Linux example run | GCC 14.2 ran 1,592 native pairs, 11 Annex K fallback pairs and 47 pairs with test-only substitutes. The 1,553 additional shorthand runs and 4,950 translation runs bring the total to 9,803 compilations. Six environment-dependent header programs compare paired output. |
| C11 Annex K | 11 optional functions from string.h have host checks and guarded examples. Their unavailable branch is reported separately. |
| Pending native verification | 19 other C23 interfaces, 16 decimal floating-point macros and 12 draft C2y rotations require additional compiler or library support. |

All 106 cataloged types and structure tags and all 52 keyword entries include paired examples. Every short spelling has an expandable example in both editions. The optional imaginary example runs its unsupported branch on GCC.

Family members share technical guidance and edition history where their rules coincide.
A field audit cannot certify all translations, special values, preconditions or edition
claims. Look for an output condition on examples awaiting a supporting implementation.
The validation bundle identifies the tested binary and enumerates unavailable checks.
The signing fixture requires working GnuPG agent sockets. Clang, interactive browsers
and editor runtime coverage still need independent verification for this revision.


The full and abbreviated names map to the same entry in headers, CLI lookup,
translation, standard profiles, editor dictionaries, HTML and man pages. Search
normalizes case and accents. Source spelling stays exact. The new manual separates
names from descriptions and identifies shorter forms with an explicit label.
