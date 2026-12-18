#!/usr/bin/env bash
set -u
printf 'Ελληνικά-C platform/toolchain preflight\n'
printf 'Generated: %s\n\n' "$(date -u +%Y-%m-%dT%H:%M:%SZ 2>/dev/null || true)"
printf 'Host uname: '; uname -a 2>/dev/null || true
printf '\nNative C compiler:\n'
if command -v cc >/dev/null 2>&1; then cc --version 2>&1 | head -3; else echo '  cc: not found'; fi
printf '\nClang:\n'
if command -v clang >/dev/null 2>&1; then clang --version 2>&1 | head -4; else echo '  clang: not found'; fi
printf '\nWindows-target preflight:\n'
if command -v clang-cl >/dev/null 2>&1; then
  clang-cl --version 2>&1 | head -4
  tmp="$(mktemp -d)"; trap 'rm -rf "$tmp"' EXIT
  printf 'int main(void){return 0;}\n' > "$tmp/plain.c"
  if clang-cl /nologo /std:c17 /Zs "$tmp/plain.c" >/dev/null 2>"$tmp/plain.err"; then
    echo '  syntax-only no-header Windows-target probe: PASS'
  else
    echo '  syntax-only no-header Windows-target probe: FAIL'
    sed 's/^/    /' "$tmp/plain.err" | head -10
  fi
  printf '#include <stdio.h>\nint main(void){return 0;}\n' > "$tmp/stdio.c"
  if clang-cl /nologo /std:c17 /Zs "$tmp/stdio.c" >/dev/null 2>"$tmp/stdio.err"; then
    echo '  Windows SDK/CRT stdio probe: PASS (headers visible)'
  else
    echo '  Windows SDK/CRT stdio probe: NOT AVAILABLE'
    sed 's/^/    /' "$tmp/stdio.err" | head -8
  fi
else
  echo '  clang-cl: not found'
fi
if command -v x86_64-w64-mingw32-gcc >/dev/null 2>&1; then
  echo "  MinGW-w64: $(command -v x86_64-w64-mingw32-gcc)"
else
  echo '  MinGW-w64: not found'
fi
printf '\nLinux ARM64 preflight:\n'
if command -v aarch64-linux-gnu-gcc >/dev/null 2>&1; then echo "  cross compiler: $(command -v aarch64-linux-gnu-gcc)"; else echo '  aarch64-linux-gnu-gcc: not found'; fi
if command -v qemu-aarch64 >/dev/null 2>&1; then echo "  qemu-aarch64: $(command -v qemu-aarch64)"; else echo '  qemu-aarch64: not found'; fi
printf '\nmacOS validation:\n'
if [[ "$(uname -s 2>/dev/null)" == Darwin ]]; then echo '  running on macOS: native validation possible'; else echo '  not running on macOS; Apple SDK validation not possible here'; fi
printf '\nInterpretation:\n'
printf '  Cross-target compiler presence is only preflight. A platform is validated only after\n'
printf '  Ελληνικά-C is built and executed on a real target with its native SDK/runtime.\n'
