# Ελληνικά-C documentation and Linux validation

The catalog still identifies the compiler as 0.25.0. The current manual contains
1,593 entries in each language, 1,543 original Greek spellings, 854 short spellings and 50 reference-only entries.

| Material | Scope |
|---|---|
| Reference | 844 C declarations or generic and macro synopses, including 68 callable macro entries tracked in addition to the original 776 interfaces |
| Practice | 862 paired reference programs, 31 paired header programs and nine paired introductory lessons |
| Header guides | 31 localized guides, including 14 guided reading and practice sequences |
| Field audit | Both languages have notes and history for every entry. The callable set also has synopses, applicable parameters, return semantics and explained pairs. |
| Translation parity | Added missing translations for 164 warnings, 267 portability notes and the result of `sizeof`. Tests check matching fields and the corresponding sections in the generated editions. |
| Linux example run | GCC 14.2 ran 846 native pairs and 47 pairs with test-only substitutes. The 858 additional shorthand runs bring the total to 2,644 compilations and 2,632 exact output checks. Six environment-dependent header programs compare paired output. |
| Pending native verification | 19 other C23 interfaces, 16 decimal floating-point macros and 12 draft C2y rotations require additional compiler or library support. |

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
