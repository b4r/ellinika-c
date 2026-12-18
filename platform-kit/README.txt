Ελληνικά-C — native platform validation kit

Purpose
-------
Use this kit on the REAL operating system/architecture being validated. A cross
compiler, target triple, container, or syntax-only probe is useful preflight but
is not native validation.

What to copy
------------
1. The exact Ελληνικά-C executable you want to validate.
2. This platform-kit directory (optional convenience launchers).
3. A native C compiler/toolchain appropriate for that machine.

Python is NO LONGER required for the baseline validation run. v0.21 moves the
native smoke matrix into the self-contained executable itself.

Linux / macOS
-------------
  ./run-validation.sh /path/to/ellinika-c

Windows PowerShell
------------------
  .\run-validation.ps1 C:\path\to\ellinika-c.exe

Direct dependency-free invocation
---------------------------------
  ellinika-c platform validate \
      --output PLATFORM-VALIDATION.json \
      --text PLATFORM-VALIDATION.txt

Greek equivalent:
  ellinika-c πλατφόρμα επικύρωση \
      --έξοδος PLATFORM-VALIDATION.json \
      --κείμενο PLATFORM-VALIDATION.txt

Independent maintainer cross-check
----------------------------------
`native-validate.py` remains in the kit as a second implementation of the smoke
matrix. When Python 3 is available it can cross-check the built-in validator:

  python3 native-validate.py /path/to/ellinika-c \
      --output PLATFORM-VALIDATION-PYTHON.json \
      --text PLATFORM-VALIDATION-PYTHON.txt

Evidence rules
--------------
- The report records the SHA-256 of the exact executable that ran.
- PASS is evidence only for that exact binary, host OS/architecture, compiler,
  SDK/libc and environment.
- The built-in validator recursively invokes the exact executable with Greek CLI
  arguments, lint/compile/docs/editor/project commands, then runs the compiled
  smoke program on the native host.
- `editor test all` runs installed Vim/Neovim executables and reports missing
  editors as SKIP rather than pretending they were validated.
- Do not copy a PASS from one platform to another.
- Keep the JSON report with release artifacts; it is intended to be auditable.
- `ellinika-c platform --schema` prints the report schema from the binary.

The kit is exported from the self-contained binary with:
  ellinika-c platform kit ./validation-kit
  ellinika-c πλατφόρμα κιτ ./validation-kit
