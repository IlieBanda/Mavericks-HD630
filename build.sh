#!/bin/sh
set -eu
cd "$(dirname "$0")"
xcrun clang -target x86_64-apple-macos10.9 -c bridge.S -o bridge.o
xcrun clang -target x86_64-apple-macos10.9 test.c bridge.o -o test-bridge
./test-bridge
