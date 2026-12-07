#!/bin/sh
# cc.sh <source>: compile one QuickBMS source file (run from its src/) to
# ../obj for web/build-wasm.sh. QCFLAGS holds the flags its Makefile uses.
# QuickBMS is older C/C++ than today's compilers accept by default, hence
# C++14 (it uses auto_ptr) and the errors turned back into warnings.
here=$(cd "$(dirname "$0")" && pwd)
src=$1
o=../obj/$(echo "$src" | tr / _).o
x="-I$here -w -Wno-error=implicit-function-declaration -Wno-implicit-function-declaration -Wno-incompatible-function-pointer-types -Wno-incompatible-pointer-types -Wno-int-conversion"
case "$1" in *TurboRLE*) x="$x -D__ARM_ARCH_7A__";; esac # its portable (packed struct) branch
case "$1" in
  *.c) set -- emcc -c "$1" ;;
  *) set -- em++ -std=gnu++14 -Wno-register -c "$1" ;;
esac
"$@" $QCFLAGS $x -o "$o" 2> "$o.err" || { echo "FAIL $src: $(grep -m1 error: "$o.err")"; exit 1; }
