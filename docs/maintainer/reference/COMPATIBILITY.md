# Ελληνικά-C — Compatibility matrix

## Tool executable

| Platform | Architecture | Build path | Validation status |
|---|---:|---|---|
| Linux | x86-64 | native GCC/Clang, static link | **tested** |
| Linux | ARM64 | native/cross static build | planned |
| Windows | x86-64 | MinGW-w64 / LLVM-MinGW | implemented, native validation pending |
| Windows | ARM64 | LLVM-MinGW / native toolchain | planned |
| macOS | Apple Silicon | Apple Clang/system SDK | implemented path, validation pending |
| macOS | x86-64 | Apple Clang/system SDK | implemented path, validation pending |

## Generated C programs

Compiler discovery currently supports:

- Linux/macOS: `CC`, `cc`, `gcc`, `clang`
- Windows: `CC`, `cc.exe`, `gcc.exe`, `clang.exe`, `cl.exe`, `clang-cl.exe`

C17 remains the default output mode. C23 is explicit.

## Runtime host feature detection

`ellinika-c features --std c11|c17|c23` compile-probes the actual local toolchain.
The Linux validation reports GCC 14.2/glibc 2.41 and accepts the selected
C23 language/header probes. C11/C17 reports intentionally suppress headers and API probes introduced
after the requested standard (for example `<stdbit.h>` and `<stdckdint.h>` in C11) even though GCC reports draft-era `__STDC_VERSION__ =
202000L`. This is exactly why facility probes are preferred over assuming one
version macro describes the whole implementation.

These results are host-specific and must not be copied into platform-wide claims.
Windows/macOS results remain pending real target validation.

## Static-linking expectations

- Linux release: fully static ELF is the current release invariant.
- Windows release: one native `.exe`; compiler runtime may be statically included
  while OS components remain Windows-provided.
- macOS release: one binary with embedded Ελληνικά-C resources, but Apple system
  dynamic linking is expected; do not claim Linux-style fully static system linkage.

## Unicode lint portability (v0.14)

`ellinika-c lint` is implemented inside the native executable and does not require
ICU, Python, or an external Unicode library at runtime. v0.14 embeds frozen Unicode
15.1.0 normalization/XID tables, so the same release is intended to diagnose the
same source consistently across platforms. Platform validation remains pending on
Windows/macOS/ARM64.


## Compiler diagnostic portability (v0.15)

The diagnostic teaching layer is validated on Linux x86-64 with GCC 14.2 and
Clang 17-style diagnostics. The rule catalog includes common MSVC codes/phrases,
but Windows stream behavior and exact matching remain **implemented but unvalidated**
until a real Windows test is run. Non-English compiler locales are supported as raw
compiler output but may not match a teaching rule. `--raw-diagnostics` is portable
and bypasses augmentation entirely.

## Community documentation packs

Manual/local JSON installation requires no network dependency. `docs update` requires a
normal `git` executable and an explicitly supplied repository URL on first use. The binary
itself still has no HTTP/Git library dependency. Theme selection uses ordinary browser
`localStorage`; the generated site remains usable without JavaScript for canonical prose.

## v0.17 validation note

The Linux x86-64 release is built and executed natively. The current validation container
also contains `clang-cl` targeting `x86_64-pc-windows-msvc`, but a syntax probe including
`<stdio.h>` fails because Windows SDK/CRT headers are not installed. This is useful
cross-target preflight information only; it is **not** Windows validation. macOS and
Linux ARM64 likewise still require real target runners.

## v0.18 platform-evidence policy

A compiler that can *target* another platform does not count as platform validation. The release
status distinguishes preflight from native evidence. The current Linux x86-64 release host can run
the exact executable and native validation harness; Windows/macOS/Linux-ARM64 remain pending until
reports are produced on those real targets.

As of v0.21, baseline native evidence is produced directly by `ellinika-c platform validate`; no
Python interpreter is required on the target merely to run the native smoke matrix. The portable
`tests/native-validate.py` remains as an optional independent maintainer cross-check and emits the
same evidence contract when Python 3 is available.

Community documentation integrity also avoids host-specific checksum programs: the executable has a
small built-in SHA-256 implementation, while optional commit-signature verification delegates to the
local Git/GPG installation and trust configuration.

## Community publisher trust (v0.19)

Community integrity verification itself remains built into Ελληνικά-C. Pinned publisher authenticity
uses the host `git` command and whatever signing backend Git supports/configures (commonly GPG; SSH
signatures are also represented through Git's signature metadata where supported). If Git/signature
verification is unavailable while a signer pin exists, community packs fail closed; canonical and
local documentation continue to work.

The exported `platform-kit` shell/PowerShell launchers call the self-contained binary's built-in
validator. Python 3 is optional: it is needed only when a maintainer also wants to run the independent
`native-validate.py` cross-check.

## Vim / Neovim editor compatibility (v0.20+)

The generated runtime uses ordinary Vimscript syntax intended for both Vim and Neovim. The v0.20+
Linux release line is regression-tested with Vim 9.1. v0.21 additionally provides `editor test`
to run the exported runtime against installed editors on any validation host. The same files can be exported to a Neovim
runtimepath, but native Neovim compatibility is not promoted from “designed/exportable” to
“validated” until the regression runs under an actual Neovim executable.

The plugin does not require a specific colorscheme and does not replace Vim's C indentation.

## Native compiler option compatibility (v0.22)

Ελληνικά-C no longer needs to recognize each host compiler option. `compile` and `preprocess` forward
non-owned arguments unchanged and in order, and `--` forces unconditional forwarding. This is the
preferred compatibility model for GCC/Clang/MSVC-specific flags: Ελληνικά-C should not claim semantic
knowledge of a flag merely to let the native compiler receive it.



## Editor syntax packages

Vim 9.1 has native runtime evidence on the Linux validation host. Kate, VS Code, Sublime Text 4 and
TextMate packages are generated and structurally validated in v0.24; they remain runtime-unvalidated
until exercised in those actual applications. This distinction is intentional.
