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
 -sEXPORTED_RUNTIME_METHODS=FS,ENV,WORKERFS -lworkerfs.js -sINITIAL_MEMORY=64MB \
 -O2 -sASSERTIONS=0" # unoptimized links keep assertions, which reject runner.js's Module settings
# Tools that pass work on to other tools block in a pthread while it runs.
SPAWNING="$COMMON -pthread -sPROXY_TO_PTHREAD -sPTHREAD_POOL_SIZE=2 --js-library=$WEB/wasm/spawn.js"
# Leaf tools (never start another program) run single-threaded.
LEAF="$COMMON"

warn() { echo "::warning::$*" >&2; echo "WARNING: $*" >&2; }
want() { [ -z "${ONLY:-}" ] || [[ " $ONLY " == *" $1 "* ]]; }
clone() { # clone <url> <dir> [branch]
  [ -d "$2/.git" ] || git clone --depth 1 ${3:+-b "$3"} "$1" "$2" >/dev/null 2>&1
}
no_setup() { printf '#!/bin/sh\n# replaced by build-wasm.sh: Makefile.setup is written for wasm\nexit 0\n' > "$1"; }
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
  # The Makefile runs setup.sh on every make, which would replace this
  # Makefile.setup with the build machine's own (Linux with OpenSSL on CI,
  # macOS with Homebrew locally). This copy of the tree keeps the one above.
  no_setup "$B/setup.sh"
  # The generated UI sources are in git; a fresh checkout gives every file the
  # same time, and make would then rebuild them with gen-ui, built here for
  # wasm and so unable to run. Mark them current.
  find "$B/src/ui" \( -name 'ui-*.[ch]' -o -name ui.def \) -exec touch {} +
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
  no_setup "$P/setup.sh" # as for the nintoolbox tools: keep the wasm Makefile.setup
  find "$P/src/ui" \( -name 'ui-*.[ch]' -o -name ui.def \) -exec touch {} + # and keep its generated UI sources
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
    (cd "$S/$t" && export PATH="$BUILD/bin:$PATH" && make -j"$JOBS" $P CC=emcc CXX="em++ -include cstdlib -fwasm-exceptions" deps > deps.log 2>&1 \
       && make -j"$JOBS" $P CC=emcc CXX="em++ -include cstdlib -fwasm-exceptions" > make.log 2>&1 \
       && make program $P CC=emcc CXX="em++ -include cstdlib -fwasm-exceptions" ARCHFLAGS="$LEAF -fwasm-exceptions" >> make.log 2>&1 \
       && cp "bin/$t" "bin/$t.js") || warn "$t: build failed" # its link ignores LDFLAGS: relink with ARCHFLAGS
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

build_cdecrypt() { # VitaSmith/cdecrypt: decrypts the Wii U NUS content wud2app writes
  local S=$SRC/cdecrypt
  clone https://github.com/VitaSmith/cdecrypt.git "$S" || { warn "cdecrypt: clone failed"; return 1; }
  (cd "$S" && emcc -O2 -D_LARGEFILE64_SOURCE -D_GNU_SOURCE cdecrypt.c aes.c sha1.c util.c $LEAF -o cdecrypt.js > make.log 2>&1) || warn "cdecrypt: build failed"
  install_tool cdecrypt "$S/cdecrypt.js"
}

build_quickbms() { # QuickBMS (aluigi, GitHub mirror): runs .bms scripts for wszst BMS / COMTYPE
  local S=$SRC/quickbms
  clone https://github.com/LittleBigBug/QuickBMS.git "$S" || { warn "quickbms: clone failed"; return 1; }
  mkdir -p "$S/obj"
  # the sources and flags of its one-line Makefile build, minus the Windows-only .lib blobs
  (cd "$S/src" && python3 - > ../sources.txt 2> ../flags.txt <<'EOF'
import glob, shlex, sys
line = next(l for l in open("Makefile") if "libs/zlib/*.c" in l)
srcs, flags = ["quickbms.c"], []
for t in shlex.split(line.replace("\\", "")):
    if t.startswith("-"): flags.append(t)
    elif not t.endswith(".lib"): srcs += sorted(glob.glob(t))
print("\n".join(srcs))
print(" ".join(flags), file=sys.stderr)
EOF
  ) || { warn "quickbms: can't read its Makefile"; return 1; }
  export QCFLAGS="$(cat "$S/flags.txt") -DDISABLE_SSL -DDISABLE_MCRYPT -DDISABLE_TOMCRYPT -DZSTD_DISABLE_ASM -D_7ZIP_ST -DE_INVALIDARG=-1 -Dunix -O2 -fwasm-exceptions -sSUPPORT_LONGJMP=wasm"
  (cd "$S/src" && tr '\n' '\0' < ../sources.txt | xargs -0 -n 1 -P "$JOBS" sh "$WEB/wasm/quickbms/cc.sh") > "$S/make.log" 2>&1 \
    && (cd "$S" && em++ obj/*.o -o quickbms.js ${LEAF/INITIAL_MEMORY=64MB/INITIAL_MEMORY=192MB} -fwasm-exceptions -sSUPPORT_LONGJMP=wasm >> make.log 2>&1) \
    || { warn "quickbms: build failed ($(grep -m1 FAIL "$S/make.log"))"; return 1; }
  install_tool quickbms "$S/quickbms.js"
}

# Python tools run in Pyodide (served from this site: cross-origin isolation
# blocks CDN scripts). dist/py/py.json lists the wheels to load and each
# tool's entry script; runner.js reads it.
PYODIDE_VERSION=0.29.0
build_python() {
  local P=$BUILD/pyodide-$PYODIDE_VERSION D=$DIST/py
  if [ ! -f "$P/pyodide.js" ]; then
    mkdir -p "$P" && curl -fsSL "https://github.com/pyodide/pyodide/releases/download/$PYODIDE_VERSION/pyodide-core-$PYODIDE_VERSION.tar.bz2" \
      | tar -xj -C "$P" --strip-components=1 || { warn "pyodide: download failed"; return 1; }
  fi
  mkdir -p "$D"
  cp "$P"/{pyodide.js,pyodide.asm.js,pyodide.asm.wasm,python_stdlib.zip,pyodide-lock.json} "$D/"
  # Pyodide's own builds of the compiled packages, pure-Python ones from PyPI
  local wheels=()
  for pkg in pycryptodome zstandard cffi pycparser; do
    local f; f=$(python3 -c "import json,sys;print(json.load(open('$P/pyodide-lock.json'))['packages']['$pkg']['file_name'])")
    [ -f "$D/$f" ] || curl -fsSL -o "$D/$f" "https://cdn.jsdelivr.net/pyodide/v$PYODIDE_VERSION/full/$f" || { warn "pyodide $pkg: download failed"; return 1; }
    wheels+=("$f")
  done
  python3 -m pip download -q --no-deps --only-binary=:all: --platform any --python-version 3.13 --implementation py -d "$D" enlighten blessed prefixed jinxed wcwidth || { warn "nsz deps: download failed"; return 1; }
  # nsz (nicoboss/nsz): Switch NSZ/XCZ, the same tool the desktop bundles ship
  clone https://github.com/nicoboss/nsz.git "$SRC/nsz" || { warn "nsz: clone failed"; return 1; }
  rm -f "$D/nsz.zip" && (cd "$SRC/nsz" && zip -qr "$D/nsz.zip" nsz nsz.py -x '*/gui/*' '*/__pycache__/*')
  (cd "$D" && python3 - "${wheels[@]}" <<'EOF'
import glob, json, sys
wheels = sys.argv[1:] + sorted(glob.glob("enlighten-*.whl") + glob.glob("blessed-*.whl") + glob.glob("prefixed-*.whl") + glob.glob("jinxed-*.whl") + glob.glob("wcwidth-*.whl"))
json.dump({"wheels": wheels, "tools": {"nsz": {"zip": "nsz.zip", "script": "nsz.py"}}}, open("py.json", "w"), indent=1)
EOF
  )
  echo "built python tools: nsz"
}

#------------------------------------------------------------------------------
# The model viewer and sequence player: three.js (MIT) and spessasynth
# (Apache-2.0), bundled with esbuild into two files the page loads only when
# one is opened. The synthesizer's AudioWorklet processor ships as it comes.
build_vendor() {
  local N=$BUILD/npm
  mkdir -p "$N"
  echo '{"private":true}' > "$N/package.json"
  (cd "$N" && npm_config_cache="$BUILD/npm-cache" npm install -s --no-audit --no-fund --save-exact three@0.187.0 spessasynth_lib@4.4.12 esbuild@0.25.10) || { warn "vendor: npm install failed"; return 1; }
  for v in 3d audio; do
    cp "$WEB/wasm/vendor-$v.js" "$N/"
    (cd "$N" && ./node_modules/.bin/esbuild "vendor-$v.js" --bundle --format=esm --minify --legal-comments=eof --log-level=warning --outfile="$DIST/vendor-$v.js") || { warn "vendor-$v: bundle failed"; return 1; }
  done
  cp "$N/node_modules/spessasynth_lib/dist/spessasynth_processor.min.js" "$DIST/"
  echo "built viewers: vendor-3d.js vendor-audio.js"
}

build_site() {
  cp -R "$WEB/site/." "$DIST/"
  cp "$ROOT/logo.png" "$DIST/logo.png"
  cp "$ROOT/logo.ico" "$DIST/favicon.ico"
  # a page per format in docs/FORMATS.md, for people searching for one; rewrites sitemap.xml
  python3 "$WEB/formats.py" "$DIST"
  git -C "$ROOT" rev-parse --short HEAD > "$DIST/version.txt" 2>/dev/null || echo dev > "$DIST/version.txt"
  # The CDN keeps scripts for hours: give each build's scripts their own URLs,
  # so a page never mixes one build's scripts (or a tool's glue) with another's.
  local v; v=$(cat "$DIST/version.txt")
  [ "$v" = dev ] || perl -pi -e "s/\?v=dev\b/?v=$v/g" "$DIST"/{index.html,app.js,runner.js,viewers.js}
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
if os.path.exists("py/py.json"):  # Python tools run in Pyodide: "py:<name>"
    for n in json.load(open("py/py.json"))["tools"]:
        tools[n] = "py:" + n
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
want cdecrypt && build_cdecrypt
want quickbms && build_quickbms
want nsz && build_python
want vendor && build_vendor
build_site
