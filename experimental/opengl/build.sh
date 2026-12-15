#!/bin/sh
set -eu
[ "$#" = 3 ] || { echo "usage: sh build.sh SIERRA_ROOT NEW_DIRECTORY MERCURY_DYLIB" >&2; exit 1; }
src=$(cd "$(dirname "$0")/../.." && pwd)
lib=$1/System/Library
gl=$lib/Frameworks/OpenGL.framework/Versions/A
d=$2
mkdir "$d"
n=AppleIntelKBLGraphicsGLDriver
b=$n.bundle/Contents
io=IOAccelerator.framework/Versions/A
mkdir -p "$d/native/$b/MacOS" "$d/$io" "$d/full" "$d/image" "$d/helpers" "$d/engine"
cp "$lib/Extensions/$b/Info.plist" "$d/native/$b/"
lipo "$lib/Extensions/$b/MacOS/$n" -thin x86_64 -output "$d/native/$b/MacOS/$n"
lipo "$lib/PrivateFrameworks/$io/IOAccelerator" -thin x86_64 -output "$d/$io/IOAccelerator"
cp "$3" "$d/libGPUSupportMercury.dylib"
cp "$gl/Resources/GLEngine.bundle/GLEngine" "$d/engine/"
cp "$gl/Libraries/libGFXShared.dylib" "$d/full/"
cp "$gl/Libraries/libGLImage.dylib" "$d/image/"
cp "$gl/Libraries/libGLProgrammability.dylib" "$gl/Libraries/libCVMSPluginSupport.dylib" "$d/helpers/"
compile() { xcrun clang -target x86_64-apple-macos10.9 -Wno-deprecated-declarations "$@"; }
compile -dynamiclib "$src/experimental/opengl/lock.c" "$src/accel_user.c" -o "$d/lock.dylib"
compile "$src/all_gpu.c" -framework CoreGraphics -framework OpenGL -o "$d/allgpu"
compile "$src/fbo_probe.c" -framework OpenGL -o "$d/fbo"
compile "$src/triangle.c" -framework OpenGL -o "$d/triangle"
compile "$src/index_probe.c" -framework OpenGL -o "$d/index"
compile "$src/display_probe.c" -framework CoreGraphics -framework OpenGL -o "$d/display"
compile "$src/window_probe.m" -framework Cocoa -framework OpenGL -o "$d/window"
cp "$src/experimental/opengl/run.sh" "$d/"
