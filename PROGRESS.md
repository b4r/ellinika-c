# Ελληνικά-C documentation and Linux validation

Run `make version` for the current source
version or `ellinika-c --version` for an installed executable. The last
published tag and a working tree can differ. The current manual contains
1,593 entries in each language, 1,543 full Greek names, 1,527 short forms, 258 compatibility aliases and 50 reference-only entries.

| Material | Scope |
|---|---|
| C++ starter guide | 188 mappings with 355 macro spellings, two namespace forms, nine introductory pairs and 31 worked pairs for 110 library names. C++ counts are separate from the C reference. |
| Compiler discovery | `CC` and `CXX` take precedence, followed by GCC One next to the executable and then the system search path. |
| Source translation | Both directions for C and C++. Full and short Greek spellings can also be selected for existing Greek code. The optional full example check generates three new variants per pair. |
| Reference | 844 C declarations or generic and macro synopses, including 68 callable macro entries tracked in addition to the original 776 interfaces |
| Numeric literals | Six helpers with full and short names. The integer helpers work in both languages. C decimal support depends on the compiler. |
| Practice | 1,558 paired reference programs, 31 paired header programs and 16 paired introductory lessons |
| Header guides | 31 localized guides, including 14 guided reading and practice sequences |
| Field audit | Both languages have notes and history for every entry. The callable set also has synopses, applicable parameters, return semantics and explained pairs. |
| Translation parity | Added missing translations for 164 warnings, 267 portability notes and the result of `sizeof`. Tests check matching fields and the corresponding sections in the generated editions. |
| Linux example run | GCC 14.2 ran 1,542 native pairs and 47 pairs with test-only substitutes. The 1,542 additional shorthand runs bring the total to 4,720 compilations and 4,708 exact output checks. Six environment-dependent header programs compare paired output. |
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
