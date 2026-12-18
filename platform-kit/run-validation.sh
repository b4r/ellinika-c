#!/bin/sh
set -eu
BIN=${1:-./ellinika-c}
exec "$BIN" platform validate \
  --output "${ELLINIKA_VALIDATION_JSON:-PLATFORM-VALIDATION.json}" \
  --text "${ELLINIKA_VALIDATION_TEXT:-PLATFORM-VALIDATION.txt}"
