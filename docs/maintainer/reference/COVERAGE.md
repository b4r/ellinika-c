# Ελληνικά-C — Coverage model and snapshot

## Meaning of 100%

A `100%` badge means every symbol in an **independent standards-facing manifest**
for that tracked surface has documentation. The catalog does not define its own
expected denominator.

It does **not** mean every compiler/libc implements that standard feature. Use:

```bash
ellinika-c features --std c23
```

for actual host acceptance probes.

## Core snapshot — v0.15.0

- C23 core keywords: 59/59.
- Conditionally-supported keywords: 2/2.
- Preprocessor tokens: 21/21.
- C23 standard headers with explicit primary audit: 31/31.

Notable primary audits include `math.h` 358/358, `inttypes.h` 190/190,
`stdint.h` 123/123, `stdbit.h` 88/88 (+12 draft rotations), `stdatomic.h` 88/88, `tgmath.h`
102/102, `wchar.h` 76/76 and all smaller standard headers.

## Separate profiles

Examples include:

- `<math.h>` IEC-60559 BFP opt-in: 15/15.
- `<inttypes.h>` optional uppercase-binary `PRIB*`: 14/14.
- `<stdbool.h>` legacy C99–C17 bool/true/false macros: 3/3.
- `<stdalign.h>` legacy C11–C17 alignment convenience macros: 4/4.
- `<tgmath.h>` complex generic profile: 5/5.
- `<tgmath.h>` IEC decimal-floating profile: 16/16.

Historical profiles are intentionally retained even when the C23 primary surface
no longer contains those names.

## Future audit dimensions

- public struct members (`lconv`, `tm`, etc.);
- additional decimal/IEC optional profiles;
- richer per-standard migration history where useful.

## Source-quality rule coverage — v0.14

Standards-reference coverage is separate from lint coverage. The Unicode source
linter currently defines nine stable rules: ELU001 invalid UTF-8; ELU002 non-NFC
identifier; ELU003 mixed scripts; ELU004 targeted confusable collision; ELU005 bidi
control; ELU006 invisible/format character; ELU007 unusual Unicode whitespace;
ELU008 NFC identifier collision; ELU009 punctuation resembling C syntax.

The confusable rule is a deliberately conservative Greek-focused subset and must
not be described as complete UTS #39 coverage.


## Compiler teaching-rule coverage — v0.15

The compiler teaching layer currently contains **17 stable ELD rules**. This is not
a percentage of all possible GCC/Clang/MSVC diagnostics and must never be presented
as such. Coverage is scenario-based: each rule documents the textual patterns it
recognizes, and regression tests currently guarantee undeclared-identifier and
format-mismatch behavior plus raw-output preservation. Cross-platform validation
will expand this scenario matrix.

## Standards-evolution audit (late v0.21+)

Edition history is audited independently from the current C23 symbol/header surface:

- C11 major edition changes: **15/15**;
- C17 major edition changes: **0**, with **54/54 incorporated defect reports** documented;
- C23 major edition changes: **54/54**;
- C23 lifecycle cross-check: **8/8 removed** groups and **9/9 deprecated** groups.

Historical facilities do not disappear merely because a newer standard removed them. In particular,
`ATOMIC_VAR_INIT` remains as a separate 1/1 historical `<stdatomic.h>` profile with the lifecycle
C11 available → C17 deprecated → C23 removed. This does not alter the primary C23 `<stdatomic.h>`
88/88 denominator.

## Editor vocabulary coverage (v0.20+)

Vim/Neovim syntax is generated from the aliasable catalog rather than audited by a second
hand-maintained denominator. The generated `editor/vim/manifest.json` records **1,554/1,554
usable aliases** represented in semantic syntax groups. Regression parses the generated
`syntax keyword` tokens and requires exact set equality with `docs/catalog.json`.

This editor count is a synchronization invariant, not an additional ISO C coverage claim.
