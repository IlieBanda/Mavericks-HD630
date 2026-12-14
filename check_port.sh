#!/bin/sh
set -eu
# Inputs are extracted Mavericks BaseSystemBinaries and Sierra Essentials.
cd "$(dirname "$0")"
M=$1
S=$2
f="$S/System/Library/Extensions/AppleIntelKBLGraphicsFramebuffer.kext/Contents/MacOS/AppleIntelKBLGraphicsFramebuffer"
tmp=$(mktemp -d)
trap 'rm "$tmp"/slots "$tmp"/before "$tmp"/after "$tmp"/fb; rmdir "$tmp"' EXIT
python3 vtables.py "$M" "$S" > "$tmp/slots"
awk -F '\t' 'NR>1 && $2 {n++; if($2!=$3){print $1,$2,$3; diff++}} END {exit !(n==350 && diff==3)}' "$tmp/slots"
python3 profile_marker.py "$f" "$tmp/fb"
otool -rv "$f" | tail -n +2 > "$tmp/before"
otool -rv "$tmp/fb" | tail -n +2 > "$tmp/after"
cmp "$tmp/before" "$tmp/after"
nm -m "$tmp/fb" | grep '(__DATA,__bss) external ___llvm_profile_runtime$'
echo "PASS: relocation targets preserved"
