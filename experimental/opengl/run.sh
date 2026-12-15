#!/bin/sh
(
cd "$(dirname "$0")" || exit 1
case "${1:-suite}" in
    display) ./display || exit $? ;;
    window|suite|index) ;;
    *) echo "usage: sh run.sh [display|window|suite|index]" >&2; exit 64 ;;
esac
export GLLLVM_NO_JIT=1
export DYLD_FRAMEWORK_PATH=$PWD
export DYLD_LIBRARY_PATH=$PWD/full:$PWD/engine:$PWD/image:$PWD/helpers:$PWD/native/AppleIntelKBLGraphicsGLDriver.bundle/Contents/MacOS:$PWD
export DYLD_FORCE_FLAT_NAMESPACE=1
export DYLD_INSERT_LIBRARIES=$PWD/lock.dylib:$PWD/engine/GLEngine
case "${1:-suite}" in
    display) exec ./display ;;
    window) exec ./window ;;
    index)
        result=0
        for layout in 0 1 2 3; do
            ./index "$layout" || result=$?
        done
        exit "$result" ;;
esac
./allgpu
first=$?
./fbo || exit $?
./triangle || exit $?
exit "$first"
)
