#!/bin/sh
# Offline only. S = Sierra 16G29 Extensions, W = a new output directory.
set -eu
S=$1
W=$2
mkdir "$W"
here=$(dirname "$0")
for n in IOAcceleratorFamily2 AppleIntelKBLGraphics; do
 python3 "$here/../../accel_locks.py" "$S/$n.kext/Contents/MacOS/$n" "$W/$n"
done
H=$(xcrun --show-sdk-path)/System/Library/Frameworks/Kernel.framework/Headers
xcrun clang -I"$H" -DKERNEL -DKERNEL_PRIVATE=0 -arch x86_64 -mmacosx-version-min=10.9 -O2 -mkernel -fno-stack-protector -nostdlib -Wl,-kext -Wl,-undefined,dynamic_lookup "$here/Compat.c" -o "$W/Compat"
python3 "$here/pack.py" "$W" "$S"
