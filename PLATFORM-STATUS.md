# Ελληνικά-C — Platform validation status

The workflow in `.github/workflows/build.yml` defines eight builds for six OS and
CPU combinations. Linux has separate glibc and musl builds. The table records earlier platform validation evidence. A CI
artifact alone does not establish a full platform validation pass.

A target is marked **validated** only after an Ελληνικά-C executable is built and
executed on that operating system/architecture with its native SDK/runtime and the
native validation matrix passes. Cross-target compiler presence is only preflight.

| Target | Status | Evidence |
|---|---|---|
| Linux glibc x86-64 | validated | exact release binary + built-in validator + independent Python cross-check |
| Linux glibc ARM64 | not yet validated | native runner/toolchain required |
| Linux musl x86-64 | not yet validated | native CI build and smoke test configured |
| Linux musl ARM64 | not yet validated | native CI build and smoke test configured |
| Windows x86-64 | preflight only | `clang-cl` target exists here, but Windows SDK/CRT headers are absent |
| Windows ARM64 | not yet validated | native runner/SDK required |
| macOS Apple Silicon | not yet validated | Apple SDK/native host required |
| macOS Intel | not yet validated | Apple SDK/native host required |

`PLATFORM-VALIDATION.json` is intentionally a **release-side evidence artifact**, not
embedded into the executable whose hash it records. Embedding an exact hash of the
binary inside that same binary would be recursively self-referential.

The matrix summarizes prior native evidence. For this revision consult the
separate validator reports and their exact executable hash. The current Linux
workspace lacks full Vim and Neovim executables. Earlier runtime results below
are historical.

## v0.21 dependency-free baseline validator

The baseline smoke matrix now lives inside the native executable:

```text
ellinika-c platform validate
ellinika-c platform validate --json
ellinika-c platform validate \
    --output PLATFORM-VALIDATION.json \
    --text PLATFORM-VALIDATION.txt
```

Greek equivalent:

```text
ellinika-c πλατφόρμα επικύρωση \
    --έξοδος PLATFORM-VALIDATION.json \
    --κείμενο PLATFORM-VALIDATION.txt
```

The command resolves and SHA-256-hashes the exact running executable and recursively exercises:

- Greek Unicode command-line arguments;
- `doctor`;
- C23 host-feature JSON;
- Unicode-aware lint on a UTF-8 Greek source file;
- native compilation through Greek command/long-option aliases;
- native execution of the resulting program;
- offline HTML documentation export;
- embedded Vim/Neovim runtime export;
- `editor test all` for editors actually installed on that host;
- project-continuity export.

Missing Vim/Neovim executables are reported as `SKIP` by the editor test rather than being
misrepresented as runtime validation.

## Portable kit

Export from any v0.19+ binary:

```text
ellinika-c platform kit ./validation-kit
# Linux/macOS: ./validation-kit/run-validation.sh /path/to/ellinika-c
# Windows:     .\validation-kit\run-validation.ps1 C:\path\to\ellinika-c.exe
```

As of v0.21 those launchers call the built-in validator directly, so **Python is not required**
for the baseline target run.

`native-validate.py` remains in the kit as an optional independent maintainer cross-check. When
Python 3 is available it runs a second implementation of the matrix and first verifies that the
built-in validator's report refers to the same exact executable hash.

## Editor evidence

The exact target binary must carry the editor package, while runtime execution is a separate
observation. On the earlier Linux x86-64 validation host:

```text
Vim     PASS (9.1)
Neovim  SKIP (not installed)
```

That earlier check covered Vim only. A future target report can run:

```text
ellinika-c editor test all
ellinika-c editor test nvim
```

to capture the target's actual editor-runtime state.

## Interpretation

A PASS applies only to the **exact binary hash + native host + available compiler/SDK/libc +
environment recorded at that time**. It is not transferable to another architecture, compiler,
Windows SDK, macOS release, or executable build.
