#!/bin/sh
set -eu
# Inputs are the two original files, never edited in place.
gl=$1
mercury=$2
check() {
 test "$(shasum -a 256 "$1" | cut -d' ' -f1)" = "$2" || { echo "Unexpected input: $1" >&2; exit 1; }
}
check "$gl" fba73b1122c5d5513f8363785727f6e93c123fb8b3dbe8965b2140b8eb360acb
check "$mercury" 9798065d9fee210e4b7b796c0ff55c81002a4e8e09230070a1031656b8f53c95
out=$(mktemp -d ./gl-test.XXXXXXXX)
xcrun clang -target x86_64-apple-macos10.9 -dynamiclib "$(dirname "$0")/mercury.c" -Wl,-reexport_library,"$mercury" -install_name @loader_path/HD630Mercury.dylib -compatibility_version 1.0 -current_version 1.0 -o "$out/HD630Mercury.dylib"
lipo "$gl" -thin x86_64 -output "$out/GL-test"
install_name_tool -change /System/Library/PrivateFrameworks/GPUSupport.framework/Versions/A/Libraries/libGPUSupportMercury.dylib @loader_path/HD630Mercury.dylib "$out/GL-test"
otool -L "$out/GL-test" | grep HD630Mercury
otool -l "$out/HD630Mercury.dylib" | grep LC_REEXPORT_DYLIB
nm -gjU "$out/HD630Mercury.dylib" | grep '^_gpusGenerateCrashLog$'
echo "$out"
