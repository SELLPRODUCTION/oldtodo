#!/usr/bin/env bash
# build.sh — portable entry / портативна точка входу
set -e
cd "$(dirname "$0")/.."
mkdir -p out
for d in $(find src -type d -not -path 'src/tests*'); do mkdir -p "out/obj/$d"; done
if [ "$(uname -s)" = "Linux" ]; then OTHER=windows; else OTHER=linux; fi
SRCS=$(find src -name '*.c' -not -path 'src/tests/*' -not -path "src/platform/drivers/$OTHER/*" | tr '
' ' ')
TESTSRCS=$(find src/tests -name '*.c' | tr '
' ' ')
make -f compile/Makefile lib host test SRC="$SRCS" TESTSRC="$TESTSRCS" "$@"
echo "build ok: out/"