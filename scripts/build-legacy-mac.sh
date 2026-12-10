#!/bin/sh
# Builds the nintoolbox command-line tools (wszst and the rest) for old Macs: PowerPC, Mac OS X 10.3 and later
# (G3 and up; Intel Macs with Rosetta run them on 10.4-10.6). The regular macOS build needs 14.0.
#
# It runs in the powerpc-apple-darwin8 cross toolchain
#   ghcr.io/variantxyz/gcc-powerpc-apple-darwin8:build-gcc-14.2-MacOSXSDK10.4u
# (GCC 14 for PowerPC, cctools' ld64, the 10.4u SDK) with make, curl, xz, bash, git and zip added:
#   scripts/build-legacy-mac.sh        the tools into project/bin
# Built without Sentry, ctrtool and vgmtrans (the Makefile skips those in a cross build). The C++ runtime is
# linked statically, and the result is checked to use only what Mac OS X 10.3.9 has.
set -e
cd "$(dirname "$0")/.."
TOP=$PWD
B=$TOP/build/legacy
JOBS=$(getconf _NPROCESSORS_ONLN 2>/dev/null || echo 4)
T=powerpc-apple-darwin8
SDKS=${LEGACY_SDKS:-$B/sdk}
SDK=$SDKS/MacOSX10.4u.sdk
SDK103=$SDKS/MacOSX10.3.9.sdk
mkdir -p "$B" "$SDKS"

# ---- SDKs: the image's 10.4u SDK to build with, and the 10.3.9 SDK to check the result against ----
if [ ! -d "$SDK" ]; then cp -a /usr/local/MacOSX10.4u.sdk "$SDK"; fi
if [ ! -d "$SDK103" ]; then
  curl -fsSL https://github.com/phracker/MacOSX-SDKs/releases/download/11.3/MacOSX10.3.9.sdk.tar.xz | tar -C "$SDKS" -xJ
fi

# the 10.4u assert.h predates C11's static_assert
mkdir -p "$B/ccinc"
printf '%s\n' '#include_next <assert.h>' '#if !defined(static_assert) && !defined(__cplusplus)' \
  '#define static_assert _Static_assert' '#endif' > "$B/ccinc/assert.h"

# what 10.3 lacks for GCC 14's PowerPC code (see the file)
$T-gcc -isysroot "$SDK" -mmacosx-version-min=10.3 -O2 -c scripts/legacy-ppc-runtime.c -o "$B/ppc-runtime.o"
$T-gcc -isysroot "$SDK" -mmacosx-version-min=10.3 -O2 -c scripts/legacy-mac-compat.c -o "$B/mac-compat.o"

# The Makefile finds its compilers as $(PRE)gcc, $(PRE)g++, $(PRE)strip: give it a directory of wrappers that
# carry the SDK and the minimum version.
WR=$B/wrap
rm -rf "$WR"; mkdir -p "$WR"
FLAGS="-isysroot $SDK -mmacosx-version-min=10.3 -I$B/ccinc -DLEGACY_MAC=1 -include $TOP/scripts/legacy-mac-compat.h"
# crt1.o calls the unwinder's start-up registration directly, and PowerPC calls reach +/-16 MB. That function sits in
# __text_startup, after all of __text, so __text has to stay under 16 MB: compile for size and strip what is unused.
EH=$($T-gcc -print-file-name=libgcc_eh.a)
# Mac OS X 10.3 has libncurses.5.dylib, not the 10.4 SDK's libncurses.5.4: link against the 10.3.9 one
NC=$B/nc103
rm -rf "$NC"; mkdir -p "$NC"
ln -s "$SDK103/usr/lib/libncurses.5.dylib" "$NC/libncurses.dylib"
for p in gcc g++; do
  cat > "$WR/$p" <<EOT
#!/bin/sh
for a in "\$@"; do case \$a in -c) exec $T-$p $FLAGS "\$@" -Os -fno-unroll-loops ;; -E|-S) exec $T-$p $FLAGS "\$@" ;; esac; done
exec $T-$p $FLAGS -L$NC $EH "\$@" -Wl,-dead_strip
EOT
done
for p in strip ar ranlib nm; do
  printf '#!/bin/sh\nexec %s-%s "$@"\n' $T $p > "$WR/$p"
done
chmod +x "$WR"/*

# ---- libpng (static), built against the SDK's zlib ----
P=$B/prefix
if [ ! -f "$P/lib/libpng.a" ]; then
  rm -rf "$B/libpng-src" "$P"; mkdir -p "$B/libpng-src" "$P"
  curl -fsSL https://github.com/pnggroup/libpng/archive/refs/tags/v1.6.58.tar.gz | tar -C "$B/libpng-src" -xz --strip-components=1
  (cd "$B/libpng-src" &&
    CC="$T-gcc -isysroot $SDK -mmacosx-version-min=10.3 -static-libgcc" AR="$WR/ar" RANLIB="$WR/ranlib" ./configure --host=powerpc-apple-darwin8 \
      --disable-shared --enable-static --prefix="$P" > configure.log 2>&1 &&
    make -j"$JOBS" > make.log 2>&1 && make install > install.log 2>&1) ||
    { tail -30 "$B/libpng-src/configure.log" "$B/libpng-src/make.log" 2>/dev/null; exit 1; }
  ln -sf libpng16.a "$P/lib/libpng.a"
fi

# ---- the tools ----
CXXLIB=$($T-g++ -print-file-name=libstdc++.a)
# the unwinder for C++ exceptions (the C++ code is built with them)
CXXLIB="$CXXLIB $($T-gcc -print-file-name=libgcc_eh.a) $($T-gcc -print-libgcc-file-name)"
[ -f "${CXXLIB%% *}" ] || { echo "error: the toolchain has no static libstdc++" >&2; exit 1; }
# gen-ui is run by the build to write the UI sources, so it has to be a binary for this machine: build it in a
# copy of the tree and use that one (HELPER_TOOLS= keeps make from rebuilding it for PowerPC)
H=$B/hostproj
rm -rf "$H"; cp -a project "$H"
(cd "$H" && make clean > /dev/null 2>&1; make -j"$JOBS" NO_SENTRY=1 NO_CTRTOOL=1 NO_VGMTRANS=1 gen-ui)
cd project
make clean > /dev/null 2>&1 || true
cp "$H/gen-ui" gen-ui
make -k -j"$JOBS" HELPER_TOOLS= PRE="$WR/" HOMEBREW_PREFIX="$P" NO_SENTRY=1 NO_CTRTOOL=1 NO_VGMTRANS=1 \
  MAC_CXXLIB="$CXXLIB" XLIBS="$B/ppc-runtime.o $B/mac-compat.o" all
cd "$TOP"

# ---- the binaries must only use what Mac OS X 10.3.9 has ----
have=$B/have-103.txt
if [ ! -f "$have" ]; then
  find "$SDK103/usr/lib" "$SDK103/System/Library/Frameworks" -type f \( -name '*.dylib' -o ! -name '*.*' \) |
    while read -r f; do $T-nm -arch ppc -gU "$f" 2>/dev/null; done | awk 'NF >= 3 {print $NF}' | sort -u > "$have"
fi
fail=0
for f in project/bin/*; do
  [ -x "$f" ] && [ -f "$f" ] || continue
  $T-lipo -info "$f" > /dev/null 2>&1 || continue   # shell scripts and data
  missing=$($T-nm -arch ppc -u "$f" | sed 's/^ *//' | sort -u | comm -23 - "$have" || true)
  for d in $($T-otool -arch ppc -L "$f" | sed -n 's/^[[:space:]]*\(\/[^ ]*\) (.*/\1/p'); do
    [ -e "$SDK103$d" ] || missing="$missing $d"
  done
  if $T-otool -arch ppc -L "$f" | grep -q -E 'libgcc_s|libstdc\+\+|libc\+\+'; then missing="$missing (dynamic C++ runtime)"; fi
  if [ -n "$(echo $missing)" ]; then echo "error: $f uses what Mac OS X 10.3.9 does not have:" $missing >&2; fail=1; fi
done
[ $fail = 0 ] || exit 1
echo "built project/bin"
