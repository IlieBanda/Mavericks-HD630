#!/bin/sh
set -eu
cd "$(dirname "$0")"
out=$1
mkdir "$out"
for name in launch verify; do
    d="$out/HD630-$name.app/Contents"
    mkdir -p "$d/MacOS"
    xcrun clang -target x86_64-apple-macos10.9 -Wno-deprecated-declarations "$name.m" -framework Cocoa -framework OpenGL -o "$d/MacOS/$name"
    cat >"$d/Info.plist" <<PLIST
<plist version="1.0"><dict>
<key>CFBundleExecutable</key><string>$name</string>
<key>CFBundleIdentifier</key><string>local.hd630.$name</string>
<key>CFBundleName</key><string>HD630-$name</string>
<key>CFBundlePackageType</key><string>APPL</string>
<key>CFBundleVersion</key><string>1</string>
</dict></plist>
PLIST
    plutil -lint "$d/Info.plist"
done
