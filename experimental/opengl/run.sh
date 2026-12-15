#!/bin/sh
(
cd "$(dirname "$0")" || exit 1
export DYLD_FRAMEWORK_PATH=$PWD
export DYLD_LIBRARY_PATH=$PWD/full:$PWD/engine:$PWD/image:$PWD/helpers:$PWD/native/AppleIntelKBLGraphicsGLDriver.bundle/Contents/MacOS:$PWD
export DYLD_FORCE_FLAT_NAMESPACE=1
export DYLD_INSERT_LIBRARIES=$PWD/lock.dylib:$PWD/engine/GLEngine
./allgpu
first=$?
./fbo || exit $?
./triangle || exit $?
exit "$first"
)
