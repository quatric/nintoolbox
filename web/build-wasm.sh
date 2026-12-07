#!/usr/bin/env bash
# Builds the web version (nintoolbox.quatricsoftware.com) into web/dist:
# nintoolbox's own tools and the companion tools it passes work through to,
# all compiled to WebAssembly with Emscripten, plus the static site.
#
#   web/build-wasm.sh            everything
#   web/build-wasm.sh site       just re-copy the site files
#   ONLY="ndstool hactool" web/build-wasm.sh   just those companion tools
#
# A tool that fails to build is left out (with a warning), like the native
# release bundles do; the page then says it isn't available.
set -uo pipefail
cd "$(dirname "$0")"
WEB=$PWD
ROOT=$(cd .. && pwd)
BUILD=$WEB/build
DIST=$WEB/dist
SRC=$BUILD/src
export TMPDIR=$BUILD/tmp
mkdir -p "$BUILD/bin" "$DIST" "$SRC" "$TMPDIR"
# "ar" for makefiles that hardcode it (Project_CTR); drops GNU ar's "cr -o" -o
printf '#!/bin/bash\na=(); for x; do [ "$x" = -o ] || a+=("$x"); done; exec emar "${a[@]}"\n' > "$BUILD/bin/ar" && printf '#!/bin/sh\nexec emranlib "$@"\n' > "$BUILD/bin/ranlib"
chmod +x "$BUILD/bin/ar" "$BUILD/bin/ranlib"
JOBS=$(getconf _NPROCESSORS_ONLN 2>/dev/null || sysctl -n hw.ncpu)

# Every tool is a module factory named createNintoolbox, run by site/runner.js.
COMMON="-sMODULARIZE -sEXPORT_NAME=createNintoolbox -sEXIT_RUNTIME=1 -sALLOW_MEMORY_GROWTH=1 \
 -sMAXIMUM_MEMORY=4GB -sSTACK_SIZE=8MB -sENVIRONMENT=worker -sFORCE_FILESYSTEM=1 \
 -sEXPORTED_RUNTIME_METHODS=FS,ENV,WORKERFS -lworkerfs.js -sINITIAL_MEMORY=64MB"
# Tools that pass work on to other tools block in a pthread while it runs.
SPAWNING="$COMMON -pthread -sPROXY_TO_PTHREAD -sPTHREAD_POOL_SIZE=2 --js-library=$WEB/wasm/spawn.js"
# Leaf tools (never start another program) run single-threaded.
LEAF="$COMMON"

warn() { echo "::warning::$*" >&2; echo "WARNING: $*" >&2; }
want() { [ -z "${ONLY:-}" ] || [[ " $ONLY " == *" $1 "* ]]; }
clone() { # clone <url> <dir> [branch]
  [ -d "$2/.git" ] || git clone --depth 1 ${3:+-b "$3"} "$1" "$2" >/dev/null 2>&1
}
# install <name> <emscripten js> [wasm]: copy into dist as <name>.js/.wasm.
# The glue must load its pthread workers from its own URL, not runner.js's.
install_tool() {
  local name=$1 js=$2 wasm=${3:-${2%.js}.wasm}
  [ -f "$js" ] && [ -f "$wasm" ] || { warn "$name: build output missing"; return 1; }
  sed 's/_scriptName=self.location.href/_scriptName=Module["mainScriptUrlOrBlob"]||self.location.href/' "$js" > "$DIST/$name.js"
  cp "$wasm" "$DIST/$name.wasm"
  echo "built $name ($(du -h "$DIST/$name.wasm" | cut -f1))"
}

#------------------------------------------------------------------------------
# nintoolbox's own tools (project/, make SYSTEM=wasm)
SZS_TOOLS="wszst wimgt wmdlt wbmgt wbrsar wbrstm wseqt wlayt wkclt wkmpt wctct wstrt wpatt wlect wbmsx wrbnk wbfsar wwc24crypt"
build_szs() {
  local B=$BUILD/szs
  mkdir -p "$B"
  rsync -a --delete --exclude='*.o' --exclude='*.d' --exclude='bin/' --exclude='.git' \
    --exclude='third_party/sentry-native' --exclude='third_party/vgmtrans' --exclude='third_party/ctrtool' \
    --exclude='Makefile.setup' --exclude='/w*' "$ROOT/project/" "$B/" --filter='P *.o' --filter='P *.d' --filter='P Makefile.setup'
  cat > "$B/Makefile.setup" <<EOF
SYSTEM := wasm
SYSTEM2 := wasm
SYSTEM_LINUX := 0
REVISION := $(git -C "$ROOT" rev-list --count HEAD 2>/dev/null || echo 0)
REVISION_NUM := \$(REVISION)
REVISION_NEXT := \$(REVISION)
BINTIME := $(date +%s)
DATE := $(date +%F)
TIME := $(date +%T)
YEAR := $(date +%Y)
GCC_VERSION := clang
FORCE_M32 := 0
HAVE_MD5 := 0
HAVE_SHA := 0
STATIC := 0
DEFINES1 := -DDEBUG_ASSERT=1
LIBPNG := -sUSE_LIBPNG=1 -sUSE_ZLIB=1
HAVE_PCRE := 0
HAVE_INSTBIN := 0
HAVE_WORK := 0
HAVE_WORK_SRC := 0
HAVE_XSRC := 0
EOF
  (cd "$B" && make -k -j"$JOBS" SYSTEM=wasm NO_SENTRY=1 CC=emcc CXX=em++ STRIP=true \
     WASM_LDFLAGS="$SPAWNING" $SZS_TOOLS > make.log 2>&1) || warn "some nintoolbox tools failed (see $B/make.log)"
  for t in $SZS_TOOLS; do install_tool "$t" "$B/$t" "$B/$t.wasm"; done
}

#------------------------------------------------------------------------------
# companion tools

build_wit() { # quatric/wiimms-iso-tools-plus: wit, wwt, wdf
  local S=$SRC/wit P Z=$SRC/zstd
  clone https://github.com/quatric/wiimms-iso-tools-plus.git "$S" || { warn "wit: clone failed"; return 1; }
  P=$S/iso-tools/project
  # zstd (for WIA/RVZ), which Emscripten has no port of
  if [ ! -f "$Z/lib/libzstd.a" ]; then
    mkdir -p "$Z" && curl -fsSL https://github.com/facebook/zstd/releases/download/v1.5.6/zstd-1.5.6.tar.gz \
      | tar xz -C "$Z" --strip-components=1 \
      && make -C "$Z/lib" -j"$JOBS" CC=emcc AR=emar libzstd.a CFLAGS="-O2" ZSTD_NO_ASM=1 > "$Z/make.log" 2>&1 \
      || { warn "wit: zstd build failed"; return 1; }
  fi
  cat > "$P/Makefile.setup" <<EOF2
SYSTEM := wasm
SYSTEM2 := wasm
SYSTEM_LINUX := 0
REVISION := 0
REVISION_NUM := 0
REVISION_NEXT := 0
BINTIME := $(date +%s)
DATE := $(date +%F)
TIME := $(date +%T)
GCC_VERSION := clang
FORCE_M32 := 0
HAVE_FUSE := 0
HAVE_ZLIB := 1
HAVE_ZSTD := 1
HAVE_MD5 := 0
HAVE_SHA := 0
STATIC := 0
DEFINES1 :=
HAVE_INSTBIN := 0
EOF2
  # rijndael.c's static encrypt() clashes with unistd.h's under _GNU_SOURCE
  perl -pi -e 's/\bencrypt\b/wit_rijndael_encrypt/g' "$P/src/libwbfs/rijndael.c"
  # wit passes Switch/3DS/... work on to hactool, ctrtool and co. like wszst does
  (cd "$P" && find . -name '*.o' -delete && make -k -j"$JOBS" CC=emcc STRIP=true \
     XFLAGS="-D_GNU_SOURCE -pthread -sUSE_ZLIB=1 -I$Z/lib -Wno-int-conversion -Wno-gnu-variable-sized-type-not-at-end -include $WEB/wasm/wit-compat.h -include $ROOT/project/src/wasm-spawn.h" \
     LDFLAGS="$SPAWNING -sUSE_ZLIB=1" LIBS="-L$Z/lib -lzstd -lm" wit wwt wdf > make.log 2>&1) || warn "wit: build failed"
  for t in wit wwt wdf; do install_tool "$t" "$P/$t" "$P/$t.wasm"; done
}

build_ndstool() { # devkitPro/ndstool
  local S=$SRC/ndstool
  clone https://github.com/devkitPro/ndstool.git "$S" || { warn "ndstool: clone failed"; return 1; }
  (cd "$S" && { [ -f configure ] || ./autogen.sh; } && emconfigure ./configure CXXFLAGS="-O2 -std=gnu++11" \
     --host=wasm32 > cfg.log 2>&1 && emmake make -j"$JOBS" EXEEXT=.js LDFLAGS="$LEAF" > make.log 2>&1) \
     || warn "ndstool: build failed"
  install_tool ndstool "$S/ndstool.js"
}

build_hactool() { # SciresM/hactool, pplatoon/hacBrewPack (same Makefile style)
  local name=$1 url=$2 out=$3 S=$SRC/$1
  clone "$url" "$S" || { warn "$name: clone failed"; return 1; }
  (cd "$S" && cp -n config.mk.template config.mk 2>/dev/null; make clean >/dev/null 2>&1; make -C mbedtls clean >/dev/null 2>&1
   # hactool's -basefake: "base_file++" on a NULL FILE * just to make it non-NULL
   sed -i.bak 's/->base_file++;/->base_file = (FILE *)1;/' main.c
   make -j"$JOBS" CC=emcc AR=emar CFLAGS="-O2 -std=gnu11 -Wno-error" \
     LDFLAGS="$(sed -n 's/^LDFLAGS *= *//p' config.mk) $LEAF" > make.log 2>&1 \
     && cp "$out" "$out.js") || warn "$name: build failed"
  # make names the program without .js; the glue is that file, the .wasm sits beside it
  install_tool "$name" "$S/$out.js" "$S/$out.wasm"
}

build_wud2app() {
  local S=$SRC/wud2app
  clone https://github.com/PAK-VIN/wud2app-macOS.git "$S" || { warn "wud2app: clone failed"; return 1; }
  (cd "$S" && emcc -O2 -include sys/stat.h main.c wudparts.c rijndael.c sha1.c $LEAF -o wud2app.js > make.log 2>&1) || warn "wud2app: build failed"
  install_tool wud2app "$S/wud2app.js"
}

build_ctr() { # ctrtool (vendored) and makerom (3DSGuy/Project_CTR)
  local S=$SRC/project_ctr
  clone https://github.com/3DSGuy/Project_CTR.git "$S" || { warn "ctrtool/makerom: clone failed"; return 1; }
  for t in ctrtool makerom; do
    local P="PROJECT_PLATFORM=GNU PROJECT_PLATFORM_ARCH=wasm32" # not -arch flags for macOS
    # the deps' makefiles call a bare "ar": make that emar
    (cd "$S/$t" && export PATH="$BUILD/bin:$PATH" && make -j"$JOBS" $P CC=emcc CXX="em++ -include cstdlib" deps > deps.log 2>&1 \
       && make -j"$JOBS" $P CC=emcc CXX="em++ -include cstdlib" LDFLAGS="$LEAF" > make.log 2>&1 \
       && cp "bin/$t" "bin/$t.js") || warn "$t: build failed"
    install_tool "$t" "$S/$t/bin/$t.js" "$S/$t/bin/$t.wasm"
  done
}

build_7z() { # ip7z/7zip, the 7zz console build
  local S=$SRC/7zip V=26.03
  if [ ! -d "$S" ]; then
    mkdir -p "$S" && curl -fsSL "https://github.com/ip7z/7zip/archive/refs/tags/$V.tar.gz" | tar xz -C "$S" --strip-components=1 \
      || { warn "7z: download failed"; return 1; }
  fi
  (cd "$S/CPP/7zip/Bundles/Alone2" && mkdir -p _o && make -j"$JOBS" -f ../../cmpl_gcc.mak CC=emcc CXX=em++ \
     LDFLAGS_STATIC_2="$LEAF $WEB/wasm/sysinfo-stub.c" IS_X64= IS_ARM64= USE_ASM= MY_ARCH= CFLAGS_WARN_WALL="-Wall -Wno-error" \
     PROGPATH=_o/7zz.js > make.log 2>&1) || warn "7z: build failed"
  install_tool 7zz "$S/CPP/7zip/Bundles/Alone2/_o/7zz.js" && cp "$DIST/7zz.js" "$DIST/7z.js" && cp "$DIST/7zz.wasm" "$DIST/7z.wasm"
}

build_vgmtrans() { # vendored in project/third_party (wbrsar hands BFSAR/BCSAR/SDAT to it)
  local S=$SRC/vgmtrans
  rsync -a --exclude bin --exclude build "$ROOT/project/third_party/vgmtrans/" "$S/"
  (cd "$S" && make -j"$JOBS" CC=emcc CXX=em++ AR=emar STRIP=true XFLAGS="-O2 -fwasm-exceptions -sUSE_ZLIB=1" \
     LDFLAGS="$LEAF -fwasm-exceptions -sUSE_ZLIB=1" LIBS= > make.log 2>&1 && cp bin/vgmtrans bin/vgmtrans.js) \
     || warn "vgmtrans: build failed"
  install_tool vgmtrans "$S/bin/vgmtrans.js" "$S/bin/vgmtrans.wasm"
}

build_mobipeg() { # mobipeg's own WebAssembly ffmpeg/ffprobe, from its always-current web build
  for t in ffmpeg ffprobe; do
    curl -fsSL -o "$DIST/${t}_g.js" "https://mobipeg.quatricsoftware.com/${t}_g.js" \
      && curl -fsSL -o "$DIST/${t}_g.wasm" "https://mobipeg.quatricsoftware.com/${t}_g.wasm" \
      && echo "fetched mobipeg $t" || warn "mobipeg $t: download failed"
  done
}

#------------------------------------------------------------------------------
build_site() {
  cp -R "$WEB/site/." "$DIST/"
  cp "$ROOT/logo.png" "$DIST/logo.png"
  cp "$ROOT/logo.ico" "$DIST/favicon.ico"
  git -C "$ROOT" rev-parse --short HEAD > "$DIST/version.txt" 2>/dev/null || echo dev > "$DIST/version.txt"
  # tools.json: which tools this build has, and the extra names they answer to
  (cd "$DIST" && python3 - <<'EOF'
import json, os
alias = {"mobipeg": "ffmpeg_g", "ffmpeg": "ffmpeg_g", "ffprobe": "ffprobe_g"}
tools = {}
for f in sorted(os.listdir(".")):
    n, ext = os.path.splitext(f)
    if ext == ".wasm" and os.path.exists(n + ".js"):
        tools[n] = n
for a, t in alias.items():
    if t in tools:
        tools[a] = t
json.dump(tools, open("tools.json", "w"), indent=1, sort_keys=True)
print("tools:", " ".join(sorted(tools)))
EOF
  )
}

if [ "${1:-}" = site ]; then build_site; exit 0; fi
want szs && build_szs
want wit && build_wit
want ndstool && build_ndstool
want hactool && build_hactool hactool https://github.com/SciresM/hactool.git hactool
want hacbrewpack && build_hactool hacbrewpack https://github.com/pplatoon/hacBrewPack.git hacbrewpack
want wud2app && build_wud2app
want ctr && build_ctr
want 7z && build_7z
want vgmtrans && build_vgmtrans
want mobipeg && build_mobipeg
build_site
