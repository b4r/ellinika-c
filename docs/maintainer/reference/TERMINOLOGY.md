# Ελληνικά-C — Terminology notes

This file records vocabulary rationale so future changes are deliberate rather
than rediscovering old discussions.

| C | Ελληνικά-C | Rationale |
|---|---|---|
| `if` | `αν` | Natural Modern Greek conditional. |
| `else` | `αλλιώς` | Natural alternative branch. |
| `while` | `όσο` | Reads as “for as long as the condition holds.” |
| `switch` | `επίλεξε` | Describes the selection operation rather than transliterating switch. |
| `return` | `επέστρεψε` | Verb states what the function does with the value. |
| `typedef` | `ορισμός_τύπου` | Explicitly communicates defining a type name. |
| `malloc` | `δέσμευσε` | Memory is reserved/allocated; paired with `αποδέσμευσε`. |
| `free` | `αποδέσμευσε` | Deliberate inverse of `δέσμευσε`. |
| `NULL` / `nullptr` concept | `ουδέν` | Conveys absence; documentation must still explain exact null-pointer rules. |
| `self`-like conceptual wording | `εαυτός` | Used only in teaching contexts where it clarifies ownership/object relation; C itself has no `self`. |
| `sqrtf` | `ρίζα_απλής_ακρίβειας` | Makes the `float` precision distinction explicit. |
| `sqrtl` | `ρίζα_εκτεταμένης_ακρίβειας` | Makes the `long double` precision distinction explicit. |
| `FLT_TRUE_MIN` | `ελάχιστο_θετικό_μη_μηδενικό_απλής_ακρίβειας` | Avoids the misleading literal phrase “true minimum”; states what the macro actually denotes. |
| `FLT_DECIMAL_DIG` | `ψηφία_δεκαδικής_επανάκτησης_απλής_ακρίβειας` | Emphasizes round-trip recovery/serialization rather than generic “precision.” |

## Review rules

- Prefer established Greek mathematical/computing terminology.
- Prefer an operation-describing verb for functions that perform actions.
- Preserve distinctions between type, value, address, pointer and dereference.
- Do not make two distinct C concepts sound identical merely for brevity.
- Long but explanatory names are acceptable in teaching-oriented APIs when the
  C suffix/abbreviation encodes important semantics.


## v0.10 numerical terminology

| C | Ελληνικά-C | Rationale |
|---|---|---|
| `log1p` | `λογάριθμος_ένα_συν` | Reads the established operation as log(1+x). |
| `logp1` | `λογάριθμος_συν_ένα` | Keeps C23's distinct spelling visible while documentation explains the mathematical equivalence/relationship. |
| `sinpi` family | names ending in `_ημιστροφών` | Makes explicit that the argument is scaled by π rather than ordinary radians. |
| `roundeven` | `στρογγύλεψε_δεσμό_στο_άρτιο` | States the tie-to-even rule rather than translating “even” without context. |
| mixed-precision `fadd`/`daddl` families | explicit source/result precision in the Greek name | The unusual C abbreviation encodes a real type conversion/result distinction; verbosity teaches it. |
| `totalorder` | `ολική_διάταξη` | Uses the established mathematical notion of a total ordering, important for NaNs/signed zero under IEC 60559. |

## v0.12 systems terminology

| C | Ελληνικά-C | Rationale |
|---|---|---|
| `__STDC_ENDIAN_LITTLE__` | `λιγότερο_σημαντικό_μπάιτ_πρώτα` | Describes least-significant-byte-first ordering rather than merely transliterating “little endian”. |
| `__STDC_ENDIAN_BIG__` | `περισσότερο_σημαντικό_μπάιτ_πρώτα` | Describes most-significant-byte-first ordering. |
| `atomic_is_lock_free` | `είναι_ατομικό_χωρίς_κλείδωμα` | Makes the queried property explicit. |
| `memory_order_relaxed` | `σειρά_χαλαρή` | Compact name, but documentation explicitly warns that relaxed atomicity is not general synchronization. |
| `ckd_add` | `ελεγχόμενη_πρόσθεση` | The important teaching point is that overflow is reported by the operation. |
| `stdc_count_ones` | `πλήθος_μονάδων_μπιτ` | States the operation (population count) without relying on English jargon. |


## v0.12 operator/compatibility vocabulary

The C95 `<iso646.h>` words are treated as historical spellings of operators, not as a second conceptual vocabulary. Ελληνικά-C therefore uses useful Greek forms such as `κατά_μπιτ_και`, `κατά_μπιτ_ή`, `κατά_μπιτ_αποκλειστικό_ή`, `συμπλήρωμα_μπιτ`, and `όχι_ίσο`, while recording `bitand`, `bitor`, `xor`, `compl`, and `not_eq` as C aliases.

For `<tgmath.h>`, generic-only narrowing names use explicit result precision, e.g. `γενική_πρόσθεση_σε_διπλή` → `dadd`, because the otherwise cryptic leading `d` encodes a real result-type property.

## Historical terminology labels

Historical entries should keep the ordinary C spelling and use status words such
as `legacy`, `deprecated`, `removed`, and the exact standard interval where useful
(e.g. `C99–C17`). Greek explanatory prose may describe the concept, but it must not
rename history so aggressively that a learner cannot recognize the original token
in old source.

Examples:

- `bool` / `true` / `false` in `<stdbool.h>` are described as the historical
  macro layer for C99–C17, even though C23 uses language spellings.
- `alignas` / `alignof` compatibility macros are recorded under C11–C17 history.
- `_Noreturn` / `<stdnoreturn.h>` retain their historical names while the docs
  explain the C23 direction toward `[[noreturn]]`.

## Unicode identifiers and technical substrings

Write new full names and abbreviations in NFC with Greek letters, ASCII
digits and underscores. The documented preprocessor directives also have
a leading `#`. Keep C names, standard symbols and header paths in their
original spelling. Use `μπιτ` for a single binary digit and `μπάιτ` for a byte.
In operator names, `δυφ` abbreviates δυαδικό ψηφίο, `αή` abbreviates
αποκλειστικό Ή, and a final `_α` marks assignment.

The catalog keeps 264 earlier spellings in `legacy_greek`. Of these, 258 are
usable macros and six are reference-only search terms. The linter recognizes
exact registered macros. Unrelated mixed-script identifiers still trigger
ELU003. Use `python3 tests/shorthand.py` after rebuilding to check compatibility.

For programmer-owned identifiers, natural single-script Greek is preferred where it
communicates the concept clearly. NFC is the project's canonical comparison form for
linting, but source is never rewritten automatically.


## Diagnostic terminology (v0.15)

Diagnostic rules use the prefix `ELD` (**Ελληνικά-C Learning Diagnostic**) to keep
them distinct from Unicode lint rules (`ELU`). The Greek explanation intentionally
retains technical C nouns such as pointer, prototype, scope, format string and
undefined behavior where those are established/precise concepts; each rule explains
the concept rather than forcing a decorative one-word translation.

The documentation says **teaching explanation** rather than “translated compiler
error”: the original compiler message remains visible and may contain information
that the generic rule does not capture.

## CLI vocabulary

Examples of first-class command pairs: `compile / μεταγλώττιση`, `lint / έλεγχος`,
`docs / τεκμηρίωση`, `features / δυνατότητες`, `history / ιστορία`, `help / βοήθεια`,
`progress / πρόοδος`. Accent omission can still resolve through normalized matching;
this is usability behavior, not a new Greeklish language syntax.

## Capability and portability vocabulary

- `features` / `δυνατότητες`: observations about the current compiler/header environment.
- `portability` / `φορητότητα`: source guidance comparing known symbols with a selected
  standard and, where available, the live host capability report.
- `ELS001`: source-local/reference “did you mean?” suggestion attached after an undeclared
  identifier diagnostic. It is not an automatic correction.

## Integrity / authenticity in community documentation

For the external documentation system, **ακεραιότητα / integrity** means that the current files
match the repository's recorded SHA-256 inventory. **Αυθεντικότητα / authenticity** is a separate
question: whether a trusted publisher identity produced the repository/commit. Documentation must
not use these as synonyms. `docs verify` primarily checks integrity; `docs status` can separately
report Git commit-signature verification from the local trust configuration.

## Platform “validated”

Use **validated / επικυρωμένη πλατφόρμα** only after build *and execution* of the exact artifact on
the target OS/architecture with the native validation harness. “Cross-target available”, “preflight”,
and “prepared build target” are deliberately weaker labels.

## Community trust labels (v0.19)

- **integrity-only**: the Git-distributed JSON packs match `SHA256SUMS`, but no local publisher signer
  fingerprint is pinned. This establishes consistency, not publisher identity.
- **pinned-signer**: integrity passes, the documentation working tree exactly matches signed `HEAD`,
  and the good Git signature fingerprint exactly matches the local pin.
- **local-user-controlled**: a manually installed/local JSON pack. This layer is directly editable
  and requires no publisher signature.

## CLI/editor terminology

The Ελληνικά-C-owned CLI command `editor` has the Greek alias `επεξεργαστής`. `vim`, `nvim`,
filetype names, Vim highlight-group identifiers and editor commands such as `:setfiletype` remain
their conventional ecosystem spellings. This follows the existing rule that Ελληνικά-C translates
its own conceptual surface but does not gratuitously rename external tool interfaces.


## Validation/editor-test CLI terminology (v0.21)

- `platform validate` / `πλατφόρμα επικύρωση`: execute the exact-binary native validation matrix and
  optionally emit platform evidence. **Επικύρωση** is used here for evidence-backed validation, not
  as a promise of formal ISO certification.
- `editor test` / `επεξεργαστής δοκιμή`: run the exported runtime under an installed editor.
- `PASS`: the named runtime/test actually executed successfully.
- `SKIP`: the executable/environment required for that observation was absent; this is explicitly
  neither PASS nor FAIL.
- `reproducible build`: always accompanied by its scope (same source/toolchain/environment) rather
  than used as an absolute cross-platform claim.
