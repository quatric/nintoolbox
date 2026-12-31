
#####################################################################
##                    _______ _______ _______                      ##
##                   |  ___  |____   |  ___  |                     ##
##                   | |   |_|    / /| |   |_|                     ##
##                   | |_____    / / | |_____                      ##
##                   |_____  |  / /  |_____  |                     ##
##                    _    | | / /    _    | |                     ##
##                   | |___| |/ /____| |___| |                     ##
##                   |_______|_______|_______|                     ##
##                                                                 ##
##                       Wiimms SZS Tools                          ##
##                     https://szs.wiimm.de/                       ##
##                                                                 ##
#####################################################################
##                                                                 ##
##   This file is part of the SZS project.                         ##
##   Visit https://szs.wiimm.de/ for project details and sources.  ##
##                                                                 ##
##   Copyright (c) 2011-2024 by Dirk Clemens <wiimm@wiimm.de>      ##
##                                                                 ##
#####################################################################

#----------------------------------------------------------------
# make manual: http://www.gnu.org/software/make/manual/make.html
#----------------------------------------------------------------

#-------------------------------------------------------------------------------
# global settings

MYMAKE			:= $(lastword $(MAKEFILE_LIST))
.DEFAULT_GOAL		:= default_rule

SHELL			= /usr/bin/env bash

AUTHOR			= quatric
TOOLSET_SHORT		= SZS
TOOLSET_LONG		= Wiimms SZS Toolset

WSZST_SHORT		= wszst
WSZST_LONG		= Wiimms SZS Tool
WBMGT_SHORT		= wbmgt
WBMGT_LONG		= Wiimms BMG Tool
WCTCT_SHORT		= wctct
WCTCT_LONG		= Wiimms CT-CODE Tool
WIMGT_SHORT		= wimgt
WIMGT_LONG		= Wiimms Image Tool
WKCLT_SHORT		= wkclt
WKCLT_LONG		= Wiimms KCL Tool
WKMPT_SHORT		= wkmpt
WKMPT_LONG		= Wiimms KMP Tool
WLECT_SHORT		= wlect
WLECT_LONG		= Wiimms LE-CODE Tool
WMDLT_SHORT		= wmdlt
WMDLT_LONG		= Wiimms MDL Tool
WPATT_SHORT		= wpatt
WPATT_LONG		= Wiimms PAT Tool
WSTRT_SHORT		= wstrt
WSTRT_LONG		= Wiimms StaticR Tool

VERSION_NUM		= 3.00
BETA_VERSION		= 0
			# 0:off  -1:"beta"  >0:"beta#"

URI_HOME		= https://szs.wiimm.de/
URI_DOWNLOAD		= https://szs.wiimm.de/download
URI_FILE		= https://szs.wiimm.de/file
URI_SOURCE		= https://download.wiimm.de/source/wiimms-szs-tools/

ifeq ($(BETA_VERSION),0)
  URI_REPOS		= http://opensvn.wiimm.de/wii/trunk/wiimms-szs-tools/
  URI_VIEWVC		= https://szs.wiimm.de/r/viewvc
else
  URI_REPOS		= http://opensvn.wiimm.de/wii/branches/public/wiimms-szs-tools/
  URI_VIEWVC		= https://szs.wiimm.de/r/viewvc-beta
endif

URI_DOWNLOAD_I386	= $(URI_DOWNLOAD)/$(DISTRIB_I386)
URI_DOWNLOAD_X86_64	= $(URI_DOWNLOAD)/$(DISTRIB_X86_64)
URI_DOWNLOAD_MAC	= $(URI_DOWNLOAD)/$(DISTRIB_MAC)
URI_DOWNLOAD_CYGWIN32	= $(URI_DOWNLOAD)/$(DISTRIB_CYGWIN32)
URI_DOWNLOAD_CYGWIN64	= $(URI_DOWNLOAD)/$(DISTRIB_CYGWIN64)

DOWNLOAD_DIR		= /n/www/szs.wiimm.de/download
EXPORT_DIR		= /cygdrive/n/wit/wiimms-szs-tools/bin

# format for logging messages, $1=job, $2=object, $3=more info
LOGFORMAT		:= \33[36;1m*** %7s %-17s %s\33[0m\n
LOGFORMAT_CC		:= \33[33;1m*** %7s %-17s %s\33[0m\n
LOGFORMAT_TOOL		:= \33[35;1m*** %7s %-17s %s\33[0m\n
LOGFORMAT_INST		:= \33[32;1m*** %7s %-17s %s\33[0m\n

#-------------------------------------------------------------------------------
# version+beta settings

ifeq ($(BETA_VERSION),0)
  BETA_SUFFIX	:=
else ifeq ($(BETA_VERSION),-1)
  BETA_SUFFIX	:= .beta
else
  BETA_SUFFIX	:= .beta$(BETA_VERSION)
endif

VERSION		:= $(VERSION_NUM)$(BETA_SUFFIX)
VERSION_INT	:= $(shell sed 's/\.//g; s/[^0-9]/ /g; s/ .*//' <<< "$(VERSION_NUM)" )

DUMMY		:= $(shell PRE=$(PRE) $(SHELL) ./setup.sh $(VERSION) $(VERSION_NUM) $(VERSION_INT) )
include Makefile.setup
#DUMMY		:= $(shell echo "|$(SYSTEM)|$(SYSTEM2)|" >&2)

#------------------------------------------------------------------------------
# include source library definitions

DCLIB_MYSQL := 0
include ./dclib/Makefile.inc

#-------------------------------------------------------------------------------
# compiler settings

PRE		?=
# C++ runtime to link on macOS; the legacy PowerPC build (scripts/build-legacy-mac.sh) links libstdc++ statically
MAC_CXXLIB	?= -lc++
CC		= $(PRE)gcc
CXX		= $(PRE)g++
STRIP		= $(PRE)strip

#-------------------------------------------------------------------------------
# files

DIR_LIST	=

RM_FILES	= *.{a,o,d,tmp,bak,exe} edit-list/*.log
RM_FILES	+= */*.{tmp,bak} */*/*.{tmp,bak} */*/*/*.{tmp,bak}
RM_FILES2	= templates.sed Makefile.setup

MODE_FILE	= ./_mode.flag
MODE		= $(shell test -s $(MODE_FILE) && cat $(MODE_FILE))
RM_FILES	+= $(MODE_FILE)

UI		= ./src/ui

#-------------------------------------------------------------------------------
# base flags

DEFINES1	+= -DLARGE_FILES -D_FILE_OFFSET_BITS=64
DEFINES1	+= -DWSZST			# compile szs tools (switch for shared sources)
DEFINES1	+= -DDEBUG_ASSERT		# enable ASSERTions in release version too
DEFINES1	+= -DEXTENDED_ERRORS=1		# enable extended error messages (function,line,file)
DEFINES1	+= -DUIOPT_INDEX_SIZE=400	# define max number of options (default 0x100)

CFLAGS		+= -Isrc/mxml -Isrc/libyaml -Isrc/midilib -Isrc/libzstd -Isrc/liblz4 -Isrc/clhca -Isrc/speex
CFLAGS		+= -std=gnu99 -D_GNU_SOURCE -fomit-frame-pointer -fno-strict-aliasing -funroll-loops
CFLAGS		+= -Wall -Wno-parentheses -Wno-unused-function
# No tentative-definition commons: Apple clang still emits them, and ld then gives large
# ones 32 KiB alignment ("reducing alignment of section __DATA,__common"). GCC >= 10 already
# defaults to this, so the Linux builds prove there are no duplicate definitions.
CFLAGS		+= -fno-common
CFLAGS		+= -Wno-deprecated-declarations
CFLAGS		+= $(DCLIB_CFLAGS)
CFLAGS		+= -O3 -Isrc -I$(UI) -I.
CFLAGS		+= -Isrc/latte-decaf -Isrc/latte-decaf/decaf -Isrc/latte-decaf/fmt-pinned \
			-Isrc/latte-decaf/gsl -Isrc/latte-decaf/gsl-lite-core \
			-Isrc/latte-decaf/cnl -Isrc/latte-decaf/peglib \
			-Isrc/latte-decaf/assembler/src -Isrc/bcn-decoder -Isrc/bcn-support
CFLAGS		+= -Dgsl_FEATURE_GSL_COMPATIBILITY_MODE=1

DEPFLAGS	+= -MMD

#--- system depedent flags & libs

ifeq ($(SYSTEM),mac)
 # HOMEBREW_PREFIX lets a cross-arch build (see makefiles-local/Makefile.local.mac)
 # pin the search path to a single-arch Homebrew install (e.g. /usr/local under
 # Rosetta for x86_64), instead of searching both /opt/homebrew and /usr/local --
 # which, when both are present, silently prefers whichever comes first even if
 # its dylibs are the wrong slice for the target arch, breaking the link.
 ifeq ($(HOMEBREW_PREFIX),)
  CFLAGS	+= -I/opt/homebrew/include -I/usr/local/include -Wno-typedef-redefinition -Wno-gnu-variable-sized-type-not-at-end
  LDFLAGS	+= -L/opt/homebrew/lib -L/usr/local/lib
 else
  CFLAGS	+= -I$(HOMEBREW_PREFIX)/include -Wno-typedef-redefinition -Wno-gnu-variable-sized-type-not-at-end
  LDFLAGS	+= -L$(HOMEBREW_PREFIX)/lib
 endif
ifeq ($(shell uname -m),arm64)
 # -ld_classic was removed by Apple in Sep 2026 (Xcode 27): the driver
 # now ignores it and the new linker enforces segment alignment, so
 # leaving the dead flag only produces noise. The classic linker is
 # gone; over-aligned commons below had to be fixed instead (see
 # dclib-numeric.c SRT_UsageCount handling).
endif
endif

ifeq ($(SYSTEM_LINUX),1)
 CFLAGS		+= -ffunction-sections -fdata-sections -Wno-gnu-variable-sized-type-not-at-end
 LDFLAGS	+= -Xlinker --gc-sections
 LDFLAGS	+= -static-libgcc -z noexecstack
 #LDFLAGS	+= -Xlinker --print-gc-sections
 LIBS		+= -ltinfo
endif

ifeq ($(SYSTEM),cygwin)
 LDFLAGS	+= -static-libgcc
endif

ifeq ($(SYSTEM),wasm)
 # WebAssembly (Emscripten) build for the web version, see ../web/build-wasm.sh:
 #   make SYSTEM=wasm CC=emcc CXX=em++ STRIP=true WASM_LDFLAGS="..." wszst
 # libpng/zlib come from Emscripten's ports; tool passthroughs are routed to
 # other WebAssembly tools by src/wasm-spawn.h (force-included below).
 CFLAGS		+= -Wno-gnu-variable-sized-type-not-at-end -sUSE_LIBPNG=1 -sUSE_ZLIB=1 -pthread
 # native WebAssembly exceptions (the C++ parts throw) and setjmp/longjmp (wasm-spawn.h)
 CFLAGS		+= -fwasm-exceptions -sSUPPORT_LONGJMP=wasm
 LDFLAGS	+= -fwasm-exceptions -sSUPPORT_LONGJMP=wasm
 CFLAGS		+= -include src/wasm-spawn.h
 LDFLAGS	+= $(WASM_LDFLAGS)
 LIBPNG		:= -sUSE_LIBPNG=1 -sUSE_ZLIB=1
endif

ifeq ($(SYSTEM),mingw64)
 # MINGW_LIBS points at a prefix holding zlib/libpng cross-built for
 # x86_64-w64-mingw32 (mingw-w64 ships neither); see setup.sh's mingw64
 # case. -static-libgcc/-static-libstdc++ keep the .exe from depending on
 # libgcc_s_seh-1.dll / libstdc++-6.dll at runtime.
 # MinGW's default msvcrt printf has no %zu / %lld: use mingw-w64's C99 stdio so the
 # size_t formats used throughout print correctly instead of shifting the arguments.
 CFLAGS	+= -D__USE_MINGW_ANSI_STDIO=1
 ifneq ($(MINGW_LIBS),)
  CFLAGS	+= -I$(MINGW_LIBS)/include
  LDFLAGS	+= -L$(MINGW_LIBS)/lib
 endif
 LDFLAGS	+= -static
endif

ifeq ($(SYSTEM2),cygwin32)
 CFLAGS		+= -Wno-gnu-variable-sized-type-not-at-end
endif

ifeq ($(SYSTEM2),cygwin64)
 CFLAGS		+= -Wno-char-subscripts
endif

ifeq ($(shell expr $(GCC_VERSION) '>=' 7.0 ),1)
ifneq ($(SYSTEM),mac)
  CFLAGS	+= -Wno-format-truncation
endif
endif

ifeq ($(HAVE_SHA),1)
 ifeq ($(SYSTEM_LINUX),1)
  ifneq ($(STATIC),1)
    DEFINES1	+= -DUSE_SHA_LIB
    LIBS	+= -lcrypto
  endif
 else ifeq ($(SYSTEM),cygwin)
    DEFINES1	+= -DUSE_SHA_LIB
    LIBS	+= -lcrypto
 endif
endif

#-------------------------------------------------------------------------------
# Sentry Native SDK integration
# To disable Sentry integration, build with NO_SENTRY=1
ifneq ($(NO_SENTRY),1)
  SENTRY_DIR := third_party/sentry-native
  ifeq ($(wildcard $(SENTRY_DIR)/include/sentry.h),)
    NO_SENTRY := 1
  endif
endif

ifeq ($(NO_SENTRY),1)
  DEFINES1 += -DSENTRY_ENABLED=0
else
  DEFINES1 += -DSENTRY_ENABLED=1
  CFLAGS += -I$(SENTRY_DIR)/include
  # On mac, XFLAGS carries "-target <arch>-apple-macos<ver>" for the
  # cross-arch halves of the universal build (see makefiles-local/Makefile.
  # local.mac). cmake ignores XFLAGS/CC entirely and always configures for
  # the host's native arch, so a single shared build-inproc dir built by
  # whichever arch runs first gets reused, unchanged, by the other arch --
  # producing a libsentry.a with the wrong architecture and a link failure
  # ("found architecture 'arm64', required architecture 'x86_64'"). Key the
  # build dir (and the arch/deployment-target cmake gets told to target) off
  # the arch actually named in XFLAGS so each half gets its own build.
  SENTRY_ARCH := $(shell echo "$(XFLAGS)" | sed -n 's/.*-target \([a-z0-9_]*\)-apple-macos\([0-9.]*\).*/\1/p')
  SENTRY_DEPLOY_TARGET := $(shell echo "$(XFLAGS)" | sed -n 's/.*-target \([a-z0-9_]*\)-apple-macos\([0-9.]*\).*/\2/p')
  ifneq ($(SENTRY_ARCH),)
    SENTRY_BUILD_DIR := build-inproc-$(SENTRY_ARCH)
    SENTRY_CMAKE_ARCH_FLAGS := -DCMAKE_OSX_ARCHITECTURES=$(SENTRY_ARCH) -DCMAKE_OSX_DEPLOYMENT_TARGET=$(SENTRY_DEPLOY_TARGET)
  else
    SENTRY_BUILD_DIR := build-inproc
    SENTRY_CMAKE_ARCH_FLAGS :=
  endif
  SENTRY_LIBDIR := $(SENTRY_DIR)/$(SENTRY_BUILD_DIR)
  ifeq ($(SYSTEM),mac)
    # -lz comes with $(LIBPNG); listing it twice makes ld64 warn on every link.
    SENTRY_LIBS := $(SENTRY_LIBDIR)/libsentry.a -lcurl
  else
    # On Linux, sentry's inproc backend uses a vendored libunwind for stack
    # unwinding (vendor/libunwind, CMake target "unwind"). CMake only links
    # it PRIVATE into the "sentry" target, so its static archive never ends
    # up inside libsentry.a -- link it explicitly or every tool fails with
    # undefined references to _ULx86_64_* at the final link step.
    SENTRY_LIBS := $(SENTRY_LIBDIR)/libsentry.a $(SENTRY_LIBDIR)/vendor/libunwind/libunwind.a -lcurl -lz -lpthread -ldl
  endif
  LIBS += $(SENTRY_LIBS)
  # Crash reports name functions from the symbol table: keep it (the tool rule
  # strips debug info only) and, on Linux, export it for dladdr().
  ifeq ($(SYSTEM),linux)
    XLDFLAGS_SENTRY := -rdynamic
  endif
endif

# tools

MAIN_TOOLS	:= wszst wbmgt wctct wimgt wkclt wkmpt wlect wpatt wstrt
# wbrsar converts BRSAR natively (lib-rsar-conv.c) and delegates BFSAR/BCSAR/SDAT to an external
# vgmtrans CLI binary (magcius/vgmtrans) via --with-vgmtrans/PATH lookup --
# see src/wbrsar.c. No vgmtrans source is vendored or linked in-process.
TEST_TOOLS	:= wtest wlayt wbrsar wwc24crypt wbmsx wseqt wbrstm wrbnk wbfsar
# wmdlt already has TOBJ_wmdlt/TOPT_wmdlt (matching the generic
# $(ALL_TOOLS_X) build rule's expectations) but was never actually listed
# in MAIN_TOOLS/TEST_TOOLS/EXTRA_TOOLS, so `make wmdlt` fell through to
# GNU Make's bare implicit "%: %.c" rule instead -- which only compiles
# wmdlt.c alone, missing every object it actually needs (lib-nsbmd.o,
# lib-std.o, ...), and fails with "symbol(s) not found". Pre-existing gap,
# found while verifying an NSBMD bone-hierarchy fix broke nothing.
EXTRA_TOOLS	:= wmdlt
HELPER_TOOLS	:= gen-ui

WRAPPER_TOOLS	:= $(filter-out wszst, $(MAIN_TOOLS)) wmdlt

ALL_TOOLS	:= $(sort $(MAIN_TOOLS) $(TEST_TOOLS) $(EXTRA_TOOLS))
ALL_TOOLS_X	:= $(ALL_TOOLS)

RM_FILES	+= $(ALL_TOOLS_X) $(HELPER_TOOLS) gen-ui

#-------------------------------------------------------------------------------
# tool dependent options and objects

ifeq ($(STATIC),1)
    OPT_STATIC	:= -static -DDCLIB_STATIC=1
else
    OPT_STATIC	:=
endif

#DUMMY		:= $(shell echo "|$(SYSTEM)|$(SYSTEM2)|$(OPT_STATIC)" >&2)

#---------------

TOPT_wszst	:= $(OPT_STATIC)
TOPT_wbmgt	:= $(OPT_STATIC)
TOPT_wctct	:= $(OPT_STATIC)
TOPT_wimgt	:= $(OPT_STATIC)
TOPT_wkclt	:= $(OPT_STATIC)
TOPT_wkmpt	:= $(OPT_STATIC)
TOPT_wlect	:= $(OPT_STATIC)
TOPT_wmdlt	:= $(OPT_STATIC)
TOPT_wpatt	:= $(OPT_STATIC)
TOPT_wstrt	:= $(OPT_STATIC)

#---------------

WRAPPER_OBJ	= $(patsubst %,wrapper-%.o,$(WRAPPER_TOOLS))

LATTE_CXX_OBJS	= src/latte-decaf/decaf/src/latte_disassembler.o \
			src/latte-decaf/decaf/src/latte_disassembler_alu.o \
			src/latte-decaf/decaf/src/latte_disassembler_export.o \
			src/latte-decaf/decaf/src/latte_disassembler_tex.o \
			src/latte-decaf/decaf/src/latte_disassembler_vtx.o \
			src/latte-decaf/decaf/src/latte_instructions.o \
			src/latte-decaf/latte_bridge.o \
			src/latte-decaf/assembler/src/assembler_alu.o \
			src/latte-decaf/assembler/src/assembler_cf.o \
			src/latte-decaf/assembler/src/assembler_common.o \
			src/latte-decaf/assembler/src/assembler_exp.o \
			src/latte-decaf/assembler/src/assembler_instructions.o \
			src/latte-decaf/assembler/src/assembler_latte.o \
			src/latte-decaf/assembler/src/assembler_parse.o \
			src/latte-decaf/assembler/src/assembler_tex.o
BCN_CXX_OBJS	= src/bcn-decoder/bcn.o src/bcn-decoder/bcn_wrapper.o
XOBJ_IMAGE	= lib-image-core.o lib-image-convert.o lib-image-load.o lib-image-generic.o \
			lib-image-save.o lib-image-png.o lib-image-transform.o lib-image-edit.o \
			lib-image-mediancut.o lib-cmpr.o lib-pica3ds.o lib-gvr.o lib-ctxb.o \
			lib-tpl.o lib-bti.o lib-tex0.o lib-breft.o lib-ajpg.o \
			lib-plt0.o lib-bntx.o lib-dds.o \
		lib-smdh.o \
		lib-gtx.o lib-sharc-edit.o \
		lib-nitro.o \
		lib-retro-txtr.o lib-gxwrap.o lib-dc2.o lib-rhgroove.o lib-gen5text.o lib-gen4text.o lib-zarchive.o \
			$(LATTE_CXX_OBJS) $(BCN_CXX_OBJS) \
			lib-quicklz.o qlz120.o qlz140.o src/ajpg/odh_core.o lib-bflyt.o \
			src/astc/astc_decomp.o src/astc/astc_wrapper.o lib-at7.o lib-ash0.o lib-camelot.o lib-rnc.o \
			lib-lz10.o lib-huff.o lib-nintendo-rl.o lib-blz.o lib-yay0.o lib-lzh8.o lib-ncer.o \
			lib-flim.o lib-nutexb.o lib-astc-file.o lib-ctpk.o lib-t3x.o lib-cmab.o lib-nut.o lib-xtx.o lib-mpt.o
XOBJ_PARSER	= lib-parser.o lib-parser-func.o
XOBJ_OBJECT	= lib-object.o db-object.o db-file.o lib-bmg.o
XOBJ_KCL	= lib-kcl.o lib-kcl-v2.o db-kcl.o
XOBJ_KMP	= lib-kmp.o lib-kmp-text.o lib-kmp-pflags.o lib-kmp-diff.o lib-kmp-draw.o
XOBJ_COMMON	= lib-common.o lib-geohit.o lib-itemslot.o lib-minigame.o lib-objflow.o

XOBJ_LIB	= analyze.o lib-szs-create.o lib-analyze.o lib-xbmg.o lib-msbt.o \
			lib-wc24.o lib-bms.o lib-bch.o lib-aes.o lib-bignum.o lib-rsa.o \
			lib-vc.o lib-sequence.o lib-excite.o lib-glg.o lib-g1m.o lib-hsf.o lib-bnfm.o lib-sfx.o lib-vff.o lib-nintendo-archives.o \
			lib-mdl.o lib-pat.o lib-vis0.o lib-clr.o lib-shp.o lib-scn.o lib-transform.o \
			lib-brres-anim.o lib-chr.o lib-srt.o \
			lib-ctcode.o lib-lex.o lib-lecode.o lib-ledis.o \
			lib-staticr.o db-dol.o db-ctcode.o getopt.o \
			$(XOBJ_KMP) $(XOBJ_COMMON) $(XOBJ_KCL) lib-kcl-image.o lib-rkg.o \
			$(XOBJ_OBJECT) $(XOBJ_PARSER) 		$(XOBJ_IMAGE) lib-model-glb.o lib-mpr-cmdl.o cgltf_impl.o lib-brres-model.o lib-brres-inject.o lib-dtls.o lib-mio.o lib-bglpbd.o lib-smash-arc.o lib-warc.o lib-nccarc.o lib-ndcubepac.o lib-nus3audio.o lib-camtexbank.o lib-pers.o lib-zdat.o lib-one.o lib-g1t.o lib-ptlg.o lib-sir0.o lib-mtxt.o lib-tvol.o lib-romfs.o lib-txtg.o lib-nlgdict.o lib-fedforce.o lib-nlg-lm.o lib-bars.o lib-gfpak.o lib-wta.o lib-pgdat.o lib-vibs.o lib-pkz.o lib-apak.o lib-nxarc.o lib-tmpk.o lib-mkgpdxpac.o lib-gar.o lib-zlarc.o lib-f9res.o lib-stpk.o lib-pvol.o lib-mdr.o lib-ztab.o lib-xtd.o lib-xmd.o lib-pfctex.o lib-xpck.o lib-fsys.o lib-gfa.o lib-pac.o lib-darc.o lib-narc.o lib-nds-arm9.o lib-byml.o lib-sound-archive.o lib-arika.o lib-jarc.o lib-afs.o lib-rtdp.o lib-adx.o lib-thor.o lib-ttarch.o lib-fpk.o lib-casper.o lib-lzo.o lib-gpkg.o lib-gpak.o lib-bns.o lib-rpak.o lib-lspk.o lib-sfzdat.o lib-bg4.o lib-hwl.o lib-cram.o lib-sze.o lib-sa01.o lib-msr.o lib-miirender.o lib-kensaku.o 		   lib-wimg.o lib-cpk.o lib-ipk.o lib-dig.o lib-wadh.o lib-sedb.o lib-catcar.o lib-termpod.o lib-streamentry.o lib-jadebig.o lib-thqpack.o lib-lpak.o lib-abebf.o lib-wiiresarc.o lib-packv2.o lib-arcb.o lib-iga.o lib-mrqz.o lib-fcat.o lib-gxdec.o lib-utk.o lib-ho.o lib-asobo.o lib-bj.o lib-torus.o lib-pub.o lib-rez.o lib-bombshell.o lib-bttrb.o lib-toshi.o lib-clmp.o lib-ctrres.o lib-fbc.o lib-vblank.o lib-fsb.o lib-cspak.o lib-sbt.o lib-gds.o lib-chx.o lib-mapbad.o lib-txd.o lib-ideimg.o lib-collpak.o lib-agr.o lib-bam.o lib-csfnt.o lib-cscsi.o lib-agi.o lib-unityfs.o lib-blpkg.o lib-goliath.o lib-twl.o lib-wsi.o lib-xpk.o lib-fezc.o lib-bcbig.o lib-natbin.o lib-pckg.o lib-nsgh.o lib-cpac.o lib-l5pac.o lib-cingwpf.o lib-jupiterpck.o lib-treasuremrg.o lib-ghosttrick.o lib-atlusndx.o lib-fspack.o lib-artetex.o lib-dbkmap.o lib-rbark.o lib-nibm.o lib-rcf.o lib-rso.o lib-sumostz.o lib-sumowas.o lib-donkeykonga.o lib-avtex.o lib-cs-dct.o lib-dsp.o lib-dspadpcm.o lib-dc2.o lib-dc2model.o lib-nif.o lib-gripres.o lib-rev.o lib-rainbow.o lib-wmb.o lib-nttmodel.o lib-pvrpod.o \
			lib-arcv.o lib-bigf.o lib-create-extra.o lib-aal.o lib-cod-pak.o lib-mpbin.o lib-vcra.o lib-wtb.o lib-trpak.o lib-zmb.o lib-pk2.o \
			lib-bfttf.o lib-bnvib.o lib-nacp.o lib-pfs0.o \
			lib-sha256.o lib-nro.o lib-nso.o lib-cnmt.o lib-npdm.o lib-xci.o lib-nup.o lib-xbin.o lib-phx.o lib-dahbwu.o

TOBJ_gen-ui	= $(XOBJ_OBJECT)
TOBJ_wszst	= $(XOBJ_LIB) lib-brsar.o lib-brstm.o lib-phive.o lib-tera.o lib-nxfont.o lib-rhgroove.o lib-xlnk.o lib-baev.o lib-bfevfl.o lib-zeldabake.o lib-asb.o lib-hktag.o lib-ainb.o lib-bfsar.o lib-sdat.o lib-rsar-conv.o lib-nwseq.o lib-rbnk.o lib-mp2k.o lib-hsd.o lib-ocn.o lib-halbank.o lib-bcres.o lib-bfres.o lib-bfres-anim.o lib-nsbmd.o lib-nsbanim.o lib-nud.o lib-numsh.o lib-j3d.o lib-hbdf.o lib-mph.o lib-pikmin.o lib-granny.o lib-passthru.o lib-midirender.o $(WRAPPER_OBJ) lzh8_cmp.o lzh8_dec.o lzh8_util.o
TOBJ_wbmgt	= lib-xbmg.o lib-msbt.o $(XOBJ_OBJECT)
TOBJ_wctct	= $(XOBJ_LIB)
TOBJ_wimgt	= lib-aes.o $(XOBJ_IMAGE) lib-excite.o lib-model-glb.o cgltf_impl.o lib-brres-model.o lib-nlg-lm.o lib-fedforce.o $(XOBJ_OBJECT)
TOBJ_wkclt	= lib-transform.o $(XOBJ_KCL) lib-model-glb.o cgltf_impl.o lib-brres-model.o $(XOBJ_PARSER) $(XOBJ_OBJECT)
TOBJ_wkmpt	= lib-aes.o $(XOBJ_KMP) lib-transform.o \
			$(XOBJ_KCL) lib-model-glb.o cgltf_impl.o lib-brres-model.o lib-kcl-image.o \
			$(XOBJ_IMAGE) lib-excite.o lib-nlg-lm.o lib-fedforce.o $(XOBJ_PARSER) $(XOBJ_OBJECT)
TOBJ_wlect	= $(XOBJ_LIB)
TOBJ_wmdlt	= $(XOBJ_LIB) lib-hsd.o lib-bcres.o lib-bfres.o lib-bfres-anim.o lib-nsbmd.o lib-nsbanim.o lib-nud.o lib-numsh.o lib-j3d.o lib-hbdf.o lib-mph.o
TOBJ_wpatt	= lib-pat.o $(XOBJ_PARSER) $(XOBJ_OBJECT)
TOBJ_wstrt	= lib-staticr.o db-dol.o db-ctcode.o $(XOBJ_OBJECT)
TOBJ_wtest	= $(XOBJ_LIB) lib-nsbanim.o
TOBJ_wlayt	= lib-aes.o $(XOBJ_IMAGE) lib-excite.o lib-model-glb.o cgltf_impl.o lib-brres-model.o lib-nlg-lm.o lib-fedforce.o $(XOBJ_OBJECT)
TOBJ_wbrsar	= lib-sequence.o lib-bfsar.o lib-sound-archive.o lib-brsar.o lib-sdat.o lib-rsar-conv.o lib-nwseq.o $(XOBJ_OBJECT)
TOBJ_wwc24crypt	= lib-wc24.o lib-aes.o lib-bignum.o lib-rsa.o $(XOBJ_OBJECT)
TOBJ_wbmsx	= lib-bms.o lib-aes.o $(XOBJ_IMAGE) lib-excite.o lib-model-glb.o cgltf_impl.o lib-brres-model.o lib-nlg-lm.o lib-fedforce.o $(XOBJ_OBJECT)
TOBJ_wseqt	= lib-sequence.o $(XOBJ_OBJECT)
TOBJ_wbrstm	= lib-dspadpcm.o lib-brstm.o lib-passthru.o lib-midirender.o lib-bms.o lib-aes.o $(XOBJ_IMAGE) lib-excite.o lib-model-glb.o cgltf_impl.o lib-brres-model.o lib-nlg-lm.o lib-fedforce.o $(XOBJ_OBJECT)
TOBJ_wrbnk	= lib-rbnk.o $(XOBJ_OBJECT)
TOBJ_wbfsar	= lib-bfsar.o $(XOBJ_OBJECT)

#-------------------------------------------------------------------------------
# sub libs

# libbz2
LIB_BZ2_SRC	= $(shell echo src/libbz2/*.c)
LIB_BZ2_OBJ	= $(patsubst %.c,%.o,$(LIB_BZ2_SRC))

# liblzma
LIB_LZMA_SRC	= $(shell echo src/liblzma/*.c)
LIB_LZMA_OBJ	= $(patsubst %.c,%.o,$(LIB_LZMA_SRC))
LZMA_FLAGS	= -DZ7_ST=1

# libmxml
LIB_MXML_SRC	= $(filter-out src/mxml/testmxml.c src/mxml/mvalidate.c src/mxml/mxmldoc.c, $(wildcard src/mxml/*.c))
LIB_MXML_OBJ	= $(patsubst %.c,%.o,$(LIB_MXML_SRC))
# midilib
LIB_MIDILIB_SRC	= $(wildcard src/midilib/*.c)
LIB_MIDILIB_OBJ	= $(patsubst %.c,%.o,$(LIB_MIDILIB_SRC))

# libyaml
LIB_YAML_SRC	= $(wildcard src/libyaml/*.c)
LIB_YAML_OBJ	= $(patsubst %.c,%.o,$(LIB_YAML_SRC))

# libzstd
LIB_ZSTD_SRC	= $(wildcard src/libzstd/*.c)
LIB_ZSTD_OBJ	= $(patsubst %.c,%.o,$(LIB_ZSTD_SRC))

# liblz4
LIB_LZ4_SRC	= $(wildcard src/liblz4/*.c)
LIB_LZ4_OBJ	= $(patsubst %.c,%.o,$(LIB_LZ4_SRC))

# clhca (CRI HCA audio decoder)
LIB_CLHCA_SRC	= $(wildcard src/clhca/*.c)
LIB_CLHCA_OBJ	= $(patsubst %.c,%.o,$(LIB_CLHCA_SRC))

# libspeex 1.2 (BSD, decoder only; floating point build) for Ogg Speex / Telltale voice data
LIB_SPEEX_SRC	= $(wildcard src/speex/*.c)
LIB_SPEEX_OBJ	= $(patsubst %.c,%.o,$(LIB_SPEEX_SRC))
src/speex/%.o: CFLAGS += -DFLOATING_POINT -DUSE_ALLOCA -DEXPORT= -DOUTSIDE_SPEEX -w

# Non-native BMS COMTYPEs are handled by running a real `quickbms` executable
# (see RunBmsScript / find_quickbms_engine in src/lib-bms.c); nothing to build
# here.

LIB_LIST	+= libbz2 liblzma mxml ajpg libyaml midilib libzstd liblz4 clhca speex
LIB_OBJECTS	+= $(LIB_BZ2_OBJ) $(LIB_LZMA_OBJ) $(LIB_MXML_OBJ) $(LIB_BENZIN_OBJ) $(LIB_YAML_OBJ) $(LIB_MIDILIB_OBJ) $(LIB_ZSTD_OBJ) $(LIB_LZ4_OBJ) $(LIB_CLHCA_OBJ) $(LIB_SPEEX_OBJ)
# benzin: layout (BRLYT/BFLYT/BCLYT + BRLAN/BFLAN/BCLAN) support is native,
# see lib-bflyt.c; no external interpreter needed.
LIB_BENZIN_SRC	=
LIB_BENZIN_OBJ	= $(patsubst %,%.o,$(basename $(LIB_BENZIN_SRC)))

#------------------------------------------------------------------------------
# library object lists

LIB_LIST	+= libbz2 liblzma mxml ajpg libzstd liblz4 clhca speex
LIB_OBJECTS	+= $(LIB_BZ2_OBJ) $(LIB_LZMA_OBJ) $(LIB_MXML_OBJ) $(LIB_BENZIN_OBJ) $(LIB_ZSTD_OBJ) $(LIB_LZ4_OBJ) $(LIB_CLHCA_OBJ) $(LIB_SPEEX_OBJ)
RM_FILES	+= $(foreach l,$(LIB_LIST),src/$(l)/*.{d,o})

#-------------------------------------------------------------------------------
# object files

TOBJ_ALL	= $(sort $(TOBJ_wszst) $(TOBJ_wbmgt) $(TOBJ_wctct) \
			 $(TOBJ_wimgt) $(TOBJ_wkclt) $(TOBJ_wkmpt) \
			 $(TOBJ_wlect) $(TOBJ_wmdlt) $(TOBJ_wpatt) \
			 $(TOBJ_wstrt) $(TOBJ_wtest) $(TOBJ_wlayt) $(TOBJ_wbrsar) \
			 $(TOBJ_wwc24crypt) $(TOBJ_wbmsx) $(TOBJ_wbrstm) $(TOBJ_wrbnk) $(TOBJ_wbfsar) $(TOBJ_szs) )
TOBJ_NO_WRAPPER	= $(filter-out $(WRAPPER_OBJ), $(TOBJ_ALL) )

# objects of tools
MAIN_TOOLS_OBJ	= $(patsubst %,%.o,$(MAIN_TOOLS) $(EXTRA_TOOLS))
OTHER_TOOLS_OBJ	= $(patsubst %,%.o,$(TEST_TOOLS) $(HELPER_TOOLS))

# dclib
DCLIB_DIR	:= ./dclib
DIR_LIST	+= $(DCLIB_DIR)
VPATH		+= $(DCLIB_DIR)
CFLAGS		+= -I$(DCLIB_DIR)

# other objects
# lib-hbdf.o/lib-image-load.o (in every tool) reference these, so link them everywhere
SZS_O		:= $(XOBJ_IMAGE) lib-model-glb.o cgltf_impl.o lib-brres-model.o lib-nsbmd.o lib-nlg-lm.o lib-fedforce.o lib-excite.o lib-gf3ds.o lib-opoona.o lib-opoonamodel.o lib-monster4x4.o lib-magma.o lib-thevoice.o lib-dogisland.o lib-muramasa.o lib-redsteel2.o lib-zackwiki.o lib-teszip.o lib-safecracker.o lib-pak-tate.o lib-pf2-piff.o lib-t3pk.o lib-g3res.o lib-mercurymeltdown.o lib-octomania.o lib-ispyspookymansion.o lib-runefactoryfrontier.o lib-httyd.o lib-bermudatriangle.o lib-aquapanic.o lib-diabolik.o lib-botbbag.o lib-hkx.o lib-t4res.o lib-hdvoice.o lib-ttarch.o lib-fpk.o lib-casper.o lib-mtmob.o lib-bch.o lib-std.o lib-file.o lib-numeric.o lib-nds-banner.o lib-wii-banner.o \
		   lib-szs.o fastyz.o trueyz.o lib-checksum.o lib-nintendo.o lib-nlg-probe.o lib-pfctex.o \
		   lib-bfttf.o lib-bnvib.o lib-nacp.o lib-pfs0.o \
		   lib-romfs.o lib-sha256.o lib-nro.o lib-nso.o lib-cnmt.o lib-npdm.o lib-xci.o lib-nup.o lib-xbin.o lib-phx.o lib-aes.o lib-dahbwu.o \
		   lib-segapvr.o lib-ninja.o lib-babyz.o \
		   lib-dsb.o lib-bnr.o lib-brfnt.o lib-brfna.o lib-bcfnt.o lib-mpr-pak.o \
		   lib-ncgr.o lib-nclr.o lib-sarc.o lib-nw4r.o lib-rst.o lib-thp.o \
		   lib-owned-entries.o lib-mvdk.o lib-vlx.o lib-pucrunch.o lib-lzx.o \
		   lib-zip.o lib-lze.o lib-diff.o lib-lzovl.o lib-alar.o lib-iear.o lib-soma.o lib-cvspr.o lib-cpac.o lib-l5pac.o lib-cingwpf.o lib-jupiterpck.o lib-treasuremrg.o lib-mph.o lib-ghosttrick.o lib-atlusndx.o lib-fspack.o lib-artetex.o lib-luminous-bg.o lib-layton-bg.o lib-pck2.o lib-sadl.o lib-psdk.o lib-sszl.o lib-lzo.o \
		   lib-rflres.o lib-bea.o \
		   lib-atb.o lib-ptd.o lib-lzbin.o lib-xb.o lib-mpmess.o lib-mpboard.o \
		   lib-rarc.o lib-pack.o lib-rkc.o lib-brres.o lib-breff.o \
		   file-type.o db-mkw.o lib-mkw.o lib-dol.o \
		   sha1dgst.o sha1_one.o lib-bzip2.o lib-lzma.o lib-zstd.o lib-lz4.o lib-rvz.o \
		   lib-ue4pak.o lib-prc.o lib-rstb.o lib-aamp.o lib-sharc.o lib-bnsh.o lib-bfsha.o lib-pctl.o lib-effn.o \
		   lib-nushdb.o lib-numatb.o lib-nusktb.o lib-nufxlb.o lib-numdlb.o lib-nuhlpb.o \
		   lib-nulstb.o lib-nurpdb.o lib-nuanmb.o lib-xmb.o lib-adjb.o \
		   lib-cnut.o lib-xmsg.o lib-iqipack.o \
		   lib-nsmbw.o lib-koopatlas.o lib-chans.o szs-sentry.o lib-csb.o \
		   lib-lmmdl.o lib-lmbin.o lib-pik1.o lib-wwrsc.o lib-gf3ds.o lib-mtmob.o lib-bch.o \
		   $(DCLIB_O)

# object groups
UI_OBJECTS	= $(sort $(MAIN_TOOLS_OBJ))
# astc_decomp.o/astc_wrapper.o are C++ (see the dedicated rules below) and
# src/ajpg/odh_core.o has its own recipe; both must stay out of the generic %.o: %.c pattern.
ASTC_CXX_OBJS	= src/astc/astc_decomp.o src/astc/astc_wrapper.o
C_OBJECTS	= $(filter-out $(ASTC_CXX_OBJS) $(LATTE_CXX_OBJS) $(BCN_CXX_OBJS) src/ajpg/odh_core.o, $(sort $(OTHER_TOOLS_OBJ) $(SZS_O) $(TOBJ_NO_WRAPPER)))
ASM_OBJECTS	= ssl-asm.o

# These C++ objects live below src/, so the root-level *.{o,d} clean glob does
# not remove them.  In a universal macOS build that left x86_64 objects in
# place for the arm64 leg; ld then ignored latte_bridge.o and reported its C
# bridge symbols as undefined.  Remove both objects and dependency files so
# each architecture is rebuilt with the active target flags.
NESTED_CXX_OBJS	= $(ASTC_CXX_OBJS) $(LATTE_CXX_OBJS) $(BCN_CXX_OBJS) src/ajpg/odh_core.o
RM_FILES	+= $(NESTED_CXX_OBJS) $(patsubst %.o,%.d,$(NESTED_CXX_OBJS))

# all objects + sources
ALL_OBJECTS	= $(sort $(SZS_O) $(ASM_OBJECTS) $(LIB_OBJECTS))
ALL_SOURCES	= $(patsubst %.o,%.c,$(UI_OBJECTS) $(C_OBJECTS) \
			$(WRAPPER_OBJ) $(ASM_OBJECTS))

#-------------------------------------------------------------------------------
# source files

UI_FILES	= ui.def
UI_FILES	+= $(patsubst %,ui-%.c,$(MAIN_TOOLS) $(EXTRA_TOOLS))
UI_FILES	+= $(patsubst %,ui-%.h,$(MAIN_TOOLS) $(EXTRA_TOOLS))

UI_TABS		= $(patsubst %,tab-%.inc,$(MAIN_TOOLS) $(EXTRA_TOOLS))

SETUP_DIR	=  ./setup
SETUP_INFO	=  INSTALL.txt
SETUP_FILES	=  version.h install.sh cygwin-copy.sh szs.def \
		   $(SETUP_INFO) $(CYGWIN_SCRIPTS)
DIR_LIST	+= $(SETUP_DIR)
RM_FILES2	+= $(SETUP_FILES)

TEXT_DIR	=  ./text-files
TEXT_FILES	= $(shell cd $(TEXT_DIR) && echo *.inc)
DIR_LIST	+= $(TEXT_DIR)
RM_FILES2	+= $(TEXT_FILES)

#-------------------------------------------------------------------------------
# lib export

LIBEXPORT	= ./_lib-export

LIBEX_FILES	=  src/lib-*.[ch]
LIBEX_FILES	+= src/system.h src/types.h src/debug.h

#-------------------------------------------------------------------------------

INSTALL_SCRIPTS	= install.sh
RM_FILES	+= $(INSTALL_SCRIPTS)
TEMPLATES	= ./templates
MODULES		= $(TEMPLATES)/module
GEN_TEMPLATE	= ./gen-template.sh
GEN_TEXT_FILE	= ./gen-text-file.sh
DIR_LIST	+= $(TEMPLATES) $(MODULES)

VPATH		+= src src/crypto $(UI)
DIR_LIST	+= src src/crypto $(UI)


#--- external flags & clean

DEFINES		=  $(strip $(DCLIB_DEFINES) $(DEFINES1) $(MODE) $(XDEF))
CFLAGS		+= $(XFLAGS)
CFLAGS		:= $(strip $(CFLAGS))
LDFLAGS		:= $(strip $(LDFLAGS))
LIBS		+= $(LIBPNG) -lm $(XLIBS)
ifeq ($(filter mingw64 wasm,$(SYSTEM)),)
 # ncurses (terminal size/color queries) has no Windows build here;
 # dclib-color.c already falls back gracefully when TIOCGWINSZ etc. are
 # unavailable (see its __MINGW32__ guards).
 LIBS		+= -lncurses
endif
ifeq ($(SYSTEM),mingw64)
 LIBS		+= -lws2_32 -lbcrypt
endif

# BNTX ASTC decode (src/astc/astc_decomp.cpp) is C++; every tool that links
# XOBJ_IMAGE needs the C++ runtime on the final link line even though the
# rest of the tree is C.
ifeq ($(SYSTEM),mac)
 LIBS		+= $(MAC_CXXLIB)
else ifeq ($(SYSTEM),wasm)
 LIBS		+= -lc++ -lc++abi
else
 LIBS		+= -lstdc++
endif

#-------------------------------------------------------------------------------


DISTRIB_RM	= ./szs-v$(VERSION)-r
DISTRIB_BASE	= szs-v$(VERSION)-r$(REVISION_NEXT)
DISTRIB_PATH	= ./$(DISTRIB_BASE)-$(SYSTEM2)
DISTRIB_I386	= $(DISTRIB_BASE)-i386.tar.gz
DISTRIB_X86_64	= $(DISTRIB_BASE)-x86_64.tar.gz
DISTRIB_MAC	= $(DISTRIB_BASE)-mac.tar.gz
DISTRIB_CYGWIN32 = $(DISTRIB_BASE)-cygwin32.zip
DISTRIB_CYGWIN64 = $(DISTRIB_BASE)-cygwin64.zip
DISTRIB_FILES	= gpl-2.0.txt $(INSTALL_SCRIPTS) $(SETUP_INFO)

DOC_FILES	= doc/*.txt
IGNORE_DOC_FILES= HISTORY-v*.txt

SUPPORT_DIR	=  ./support
SUPPORT_FILES	=  $(SUPPORT_DIR)/*.txt $(SUPPORT_DIR)/*.xml
DIR_LIST	+= $(SUPPORT_DIR)

BIN_FILES	= $(MAIN_TOOLS) $(EXTRA_TOOLS)
SHARE_FILES	=

CYGWIN_DIR	= /usr/bin
CYGWIN_TOOLS	= bash chmod cp env grep mkdir realpath regtool stat tr less
CYGWIN_SCRIPTS	= windows-install.sh windows-uninstall.sh windows-uninstall.bat \
		  sendto-install.sh sendto-uninstall.sh
CYGWIN_INSTALL	= $(SETUP_DIR)/windows-install.exe \
		  $(SETUP_DIR)/sendto-install.bat \
		  $(SETUP_DIR)/sendto-uninstall.bat
CYGWIN_UNINSTALL= $(SETUP_DIR)/windows-uninstall.bat

WIN_INSTALL_PATH= Wiimm/SZS

DIR_LIST_BIN	= $(SCRIPTS) bin
DIR_LIST	+= $(DIR_LIST_BIN)
DIR_LIST	+= share makefiles-local edit-list

#
###############################################################################
# default rule

default_rule: all
	@echo "HINT: try 'make help'"

# include this behind the default rule
-include $(ALL_SOURCES:.c=.d)
-include $(TEXT_FILES:.inc=.inc.d)

#
###############################################################################
# local definitions

-include ./dclib/Makefile.rules
-include makefiles-local/Makefile.local.$(SYSTEM)
-include Makefile.user

ifeq ($(WIIMM).$(NOWIIMM).$(HAVE_WORK),1..1)
    DIR_LIST	+= ./work
endif

ifeq ($(WIIMM).$(NOWIIMM).$(HAVE_WORK_SRC),1..1)
    DEFINES1	+= -DHAVE_WIIMM_EXT=1
    #DEFINES1	+= -DMEMDEBUG=1
    CFLAGS	+= -I./work/src
    VPATH	+= ./work/src
    DIR_LIST	+= ./work/src
    TOBJ_wszst	+= lib-vehicle.o db-vehicle.o wcommand.o
    #LIBS	+= -lncurses
endif

#
###############################################################################
# general rules
# -Xlinker -Map=$@.map 

$(ALL_TOOLS_X): %: %.o $(ALL_OBJECTS) $(TOBJ_ALL) Makefile | $(HELPER_TOOLS) $(UI_OBJECTS)
	@printf "$(LOGFORMAT_TOOL)" tool "$@" "$(MODE) $(TOPT_$@)"
	@$(CC) $(CFLAGS) $(DEFINES) $(LDFLAGS) $@.o \
		$(ALL_OBJECTS) $(filter-out $(ALL_OBJECTS),$(TOBJ_$@)) $(LIBS) $(TOPT_$@) -o $@
	@if test -f $@.exe; then $(STRIP) -S $@.exe; else $(STRIP) -S $@; fi
	@# stripping invalidates the linker-embedded ad-hoc code signature; on
	@# macOS this can be taskgated ("Code Signature Invalid") for a binary
	@# linking certain frameworks unless it is re-signed after stripping.
	@# codesign is a no-op on non-macOS/non-existent here.
	@if command -v codesign >/dev/null 2>&1; then \
		codesign -s - --force $@ 2>/dev/null || true; \
	fi

	@mkdir -p bin/$(SYSTEM2) bin/$(SYSTEM2)/debug
	@src=$@; test -f $@.exe && src=$@.exe; \
	if test -s $(MODE_FILE) && grep -Fq -e -DDEBUG $(MODE_FILE); \
		then cp -p $$src bin/$(SYSTEM2)/debug/; \
		else cp -p $$src bin/; cp -p $$src bin/$(SYSTEM2)/; fi

#--------------------------

$(HELPER_TOOLS): %: %.o $(ALL_OBJECTS) $(TOBJ_NO_WRAPPER) $(UI_TABS) Makefile
	@printf "$(LOGFORMAT_TOOL)" helper "$@ $(TOBJ_$@)" "$(MODE)"
	@$(CC) $(CFLAGS) $(DEFINES) $(LDFLAGS) $@.o \
		$(ALL_OBJECTS) $(filter-out $(ALL_OBJECTS),$(TOBJ_$@)) $(LIBS) -o $@

#--------------------------

# wbrsar has no vgmtrans build dependency of its own: BRSAR/BFSAR/BCSAR
# conversion is always delegated to an external vgmtrans CLI binary at
# runtime (found via --with-vgmtrans=PATH or PATH/argv0-relative lookup --
# see src/wbrsar.c), so there is nothing to compile or link here.

.PHONY: $(SENTRY_LIBDIR)/libsentry.a
$(SENTRY_LIBDIR)/libsentry.a:
	@if [ ! -f $@ ]; then \
		printf "$(LOGFORMAT_TOOL)" build "libsentry.a" "$(MODE)"; \
		mkdir -p $(SENTRY_LIBDIR) && \
		cd $(SENTRY_LIBDIR) && \
		cmake .. -DCMAKE_BUILD_TYPE=Release -DSENTRY_BACKEND=inproc -DSENTRY_BUILD_SHARED_LIBS=OFF -DSENTRY_INTEGRATION_TESTS=OFF -DSENTRY_BUILD_TESTS=OFF -DSENTRY_BUILD_EXAMPLES=OFF $(SENTRY_CMAKE_ARCH_FLAGS) >/dev/null && \
		$(MAKE) sentry; \
	fi

ifneq ($(NO_SENTRY),1)
$(ALL_TOOLS_X) gen-ui: $(SENTRY_LIBDIR)/libsentry.a
endif

#-------------------------------------------------------------------------------
# Bundled ctrtool (3DS CIA/CCI/NCCH tool), vendored from
# https://github.com/OfficialPixelBrush/Project_CTR so lib-passthru.c's 3DS
# extraction path (resolve_bundled_tool()) has something to run without the
# user installing ctrtool separately. It's a standalone companion binary,
# not a linked library: built via its own recursive makefile (deps, then the
# tool itself) and copied to bin/ alongside the rest of ALL_TOOLS.
#
# Not cross-compile aware (its makefile picks CC/CXX from the host, same gap
# sentry-native above has), so skip it under a cross build (PRE set).
# To disable outright, build with NO_CTRTOOL=1.
ifneq ($(NO_CTRTOOL),1)
  CTRTOOL_DIR := third_party/ctrtool
  ifneq ($(PRE),)
    NO_CTRTOOL := 1
  endif
  ifeq ($(wildcard $(CTRTOOL_DIR)/makefile),)
    NO_CTRTOOL := 1
  endif
endif

ifneq ($(NO_CTRTOOL),1)
.PHONY: third_party/ctrtool/bin/ctrtool
third_party/ctrtool/bin/ctrtool:
	@if [ ! -f $@ ]; then \
		printf "$(LOGFORMAT_TOOL)" build "ctrtool" "$(MODE)"; \
		$(MAKE) -C $(CTRTOOL_DIR) deps >/dev/null && \
		$(MAKE) -C $(CTRTOOL_DIR) >/dev/null; \
	fi

bin/ctrtool: third_party/ctrtool/bin/ctrtool
	@mkdir -p bin
	@cp -p $< $@

all: bin/ctrtool
endif

#-------------------------------------------------------------------------------
# Bundled vgmtrans CLI (BRSAR/BFSAR/BCSAR/SDAT soundfont extraction tool),
# vendored from https://github.com/khang06/vgmtrans (siiva branch) with headless CLI.
# Standalone companion binary copied to bin/ alongside ctrtool and ALL_TOOLS.
ifneq ($(NO_VGMTRANS),1)
  VGMTRANS_DIR := third_party/vgmtrans
  ifneq ($(PRE),)
    NO_VGMTRANS := 1
  endif
  ifeq ($(wildcard $(VGMTRANS_DIR)/makefile),)
    NO_VGMTRANS := 1
  endif
endif

ifneq ($(NO_VGMTRANS),1)
.PHONY: third_party/vgmtrans/bin/vgmtrans third_party/vgmtrans/bin/vgmtrans.exe
third_party/vgmtrans/bin/vgmtrans third_party/vgmtrans/bin/vgmtrans.exe:
	@printf "$(LOGFORMAT_TOOL)" build "vgmtrans" "$(MODE)"; \
	$(MAKE) -C $(VGMTRANS_DIR) CC="$(CC)" CXX="$(CXX)" XFLAGS="$(XFLAGS)" >/dev/null

bin/vgmtrans: third_party/vgmtrans/bin/vgmtrans
	@mkdir -p bin
	@cp -p $< $@

bin/vgmtrans.exe: third_party/vgmtrans/bin/vgmtrans.exe
	@mkdir -p bin
	@cp -p $< $@

ifeq ($(SYSTEM),mingw64)
all: bin/vgmtrans.exe
else
all: bin/vgmtrans
endif
endif

#--------------------------

$(UI_OBJECTS): %.o: %.c ui-%.c ui-%.h version.h Makefile
	@printf "$(LOGFORMAT_CC)" +object "$@" "$(MODE)"
	@$(CC) $(CFLAGS) $(DEPFLAGS) $(DEFINES) -c $< -o $@

#--------------------------

src/ajpg/odh_core.o: src/ajpg/odh_core.c src/ajpg/ajpg.h version.h Makefile
	@printf "$(LOGFORMAT_CC)" +object "$@" "$(MODE)"
	@$(CC) $(CFLAGS) $(XFLAGS) -w -c src/ajpg/odh_core.c -o $@

#--------------------------

$(C_OBJECTS): %.o: %.c version.h Makefile | $(TEXT_FILES)
	@printf "$(LOGFORMAT_CC)" object "$@" "$(MODE)"
	@$(CC) $(CFLAGS) $(DEPFLAGS) $(DEFINES) -c $< -o $@

#--------------------------

$(WRAPPER_OBJ): %.o: %.c version.h Makefile | $(TEXT_FILES) gen-ui
	@printf "$(LOGFORMAT_CC)" object "$@" "$(MODE)"
	@$(CC) $(CFLAGS) $(DEPFLAGS) $(DEFINES) -c $< -o $@

#--------------------------

$(ASM_OBJECTS): %.o: %.S Makefile
	@printf "$(LOGFORMAT_CC)" asm "$@" "$(MODE)"
	@$(CC) $(CFLAGS) $(DEPFLAGS) $(DEFINES) -c $< -o $@

#--------------------------

# Vendored ASTC LDR block decoder (see src/astc/LICENSE, Apache-2.0) -- the
# only C++ source in the image-decode path, kept isolated in src/astc/ and
# reached through the plain-C shim astc_wrapper.h/.cpp so lib-bntx.c (C)
# doesn't need a C++ compiler for anything else.
src/astc/astc_decomp.o: src/astc/astc_decomp.cpp src/astc/astc_decomp.h Makefile
	@printf "$(LOGFORMAT_CC)" object "$@" "$(MODE) [astc]"
	@$(CXX) $(filter-out -std=gnu99,$(CFLAGS)) -std=gnu++11 $(DEPFLAGS) $(DEFINES) -c $< -o $@

src/astc/astc_wrapper.o: src/astc/astc_wrapper.cpp src/astc/astc_wrapper.h src/astc/astc_decomp.h Makefile
	@printf "$(LOGFORMAT_CC)" object "$@" "$(MODE) [astc]"
	@$(CXX) $(filter-out -std=gnu99,$(CFLAGS)) -std=gnu++11 $(DEPFLAGS) $(DEFINES) -c $< -o $@

$(BCN_CXX_OBJS): %.o: %.cpp Makefile
	@printf "$(LOGFORMAT_CC)" object "$@" "$(MODE) [bcn]"
	@$(CXX) $(filter-out -std=gnu99,$(CFLAGS)) -std=gnu++11 $(DEPFLAGS) $(DEFINES) -c $< -o $@

# Vendored gba-mus-ripper core (see src/gbamus/, from berg8793's fork of
# Bregalad's GBA SongRipper/SoundFontRipper: (c) 2012-2015 Bregalad,
# (c) 2017-2018 CaptainSwag101).  Linked into wgba (src/wgba.c) as a static
# library of objects -- no cmake, no external glib; the C++ runtime is pulled
# in through TOPT_wgba below.  psg_data.raw / goldensun_synth.raw are runtime
# sample data and are copied to the bin/ directories the same way tools are.
GBAMUS_CXX_OBJS := src/gbamus/gba_mus_ripper.o src/gbamus/song_ripper.o \
	src/gbamus/sound_font_ripper.o src/gbamus/midi.o src/gbamus/sf2.o \
	src/gbamus/gba_instr.o src/gbamus/gba_samples.o

ifeq ($(SYSTEM),mac)
  GBAMUS_LIBS	:= $(MAC_CXXLIB)
else
  GBAMUS_LIBS	:= -lstdc++
endif

TOPT_wgba	:= $(GBAMUS_CXX_OBJS) $(GBAMUS_LIBS)
wgba: $(GBAMUS_CXX_OBJS) Makefile
# wbrsar already has its compile/link recipe from the generic $(ALL_TOOLS_X)
# rule above -- a second recipe here for this same target would make GNU
# Make emit an "overriding commands" warning and silently drop the real
# compile/link step in favor of this one, leaving no wbrsar binary at all.
# Hook the raw-file copy in as an order-only prerequisite instead so both
# run.
wbrsar: | copy-gbamus-raw
.PHONY: copy-gbamus-raw
copy-gbamus-raw:
	@mkdir -p bin bin/$(SYSTEM2)
	@cp -p src/gbamus/psg_data.raw src/gbamus/goldensun_synth.raw bin/ 2>/dev/null || true
	@cp -p src/gbamus/psg_data.raw src/gbamus/goldensun_synth.raw bin/$(SYSTEM2)/ 2>/dev/null || true

latte-grammar.h: src/latte-decaf/assembler/resources/grammar.txt
	@awk 'BEGIN { print "static const char LatteGrammar[] = R\"LATTE(" } \
		{ print } END { print ")LATTE\";" }' $< > $@

src/latte-decaf/assembler/src/assembler_parse.o: latte-grammar.h

$(LATTE_CXX_OBJS): %.o: %.cpp Makefile
	@printf "$(LOGFORMAT_CC)" object "$@" "$(MODE) [latte]"
	@$(CXX) $(filter-out -std=gnu99,$(CFLAGS)) -std=gnu++17 -DFMT_HEADER_ONLY \
		$(DEPFLAGS) $(DEFINES) -c $< -o $@

#--------------------------

$(SETUP_FILES): templates.sed $(SETUP_DIR)/$@
	@printf "$(LOGFORMAT)" create "$@" ""
	@chmod 775 $(GEN_TEMPLATE)
	@$(GEN_TEMPLATE) "$@"

.PHONY : setup-files
setup-files: templates.sed version.h install.sh
	
#--------------------------

$(TEXT_FILES): $(GEN_TEXT_FILE)
	@printf "$(LOGFORMAT)" text "$@" ""
	@chmod 775 $(GEN_TEXT_FILE)
	@$(GEN_TEXT_FILE) $(TEXT_DIR) $@

#--------------------------

$(UI_FILES): gen-ui.c ui.h $(UI_TABS) | gen-ui
	@printf "$(LOGFORMAT)" run gen-ui ""
	@./gen-ui

.PHONY : run-ui
run-ui : gen-ui.c ui.h $(UI_TABS) $(UI_FILES) | gen-ui
#	@printf "$(LOGFORMAT)" run gen-ui
#	@./gen-ui

#
###############################################################################
# lib specific rules

$(LIB_BZ2_OBJ): %.o: %.c Makefile
	@printf "$(LOGFORMAT_CC)" object "$(subst src/libbz2/,,$@)" "$(MODE) [libbz2]"
	@$(CC) $(CFLAGS) $(DEPFLAGS) $(BZIP2_FLAGS) $(DEFINES) -c $< -o $@

$(LIB_LZMA_OBJ): %.o: %.c Makefile
	@printf "$(LOGFORMAT_CC)" object "$(subst src/liblzma/,,$@)" "$(MODE) [lzma]"
	@$(CC) $(CFLAGS) $(DEPFLAGS) $(LZMA_FLAGS) $(DEFINES) -c $< -o $@

$(LIB_ZSTD_OBJ): %.o: %.c Makefile
	@printf "$(LOGFORMAT_CC)" object "$(subst src/libzstd/,,$@)" "$(MODE) [zstd]"
	@$(CC) $(CFLAGS) $(DEPFLAGS) $(DEFINES) -c $< -o $@

$(LIB_LZ4_OBJ): %.o: %.c Makefile
	@printf "$(LOGFORMAT_CC)" object "$(subst src/liblz4/,,$@)" "$(MODE) [lz4]"
	@$(CC) $(CFLAGS) $(DEPFLAGS) $(DEFINES) -c $< -o $@

#
###############################################################################
# specific rules in alphabetic order

.PHONY : all
all: setup-files $(TEXT_FILES) $(HELPER_TOOLS) $(ALL_TOOLS) $(INSTALL_SCRIPTS) $(SETUP_INFO)

# The complete BMS command set lives in the pinned upstream submodule.  It is
# deliberately an explicit target: the upstream project compiles hundreds of
# optional codecs and callers that only use the native formats need not pay
# that build cost.  wbmsx/"wszst BMS" use it automatically once built.
QUICKBMS_DIR	:= third_party/quickbms
.PHONY: quickbms
quickbms:
	$(MAKE) -C $(QUICKBMS_DIR)

.PHONY : all+
all+: clean+ all distrib

#
#--------------------------

.PHONY : ch+
ch+:	chmod chown chgrp

#
#--------------------------

.PHONY : chmod
chmod:
	@printf "$(LOGFORMAT)" chmod 775/664 ""
	@for d in . $(DIR_LIST); do test -d "$$d" && chmod ug+rw "$$d"/*; done || true
	@for d in . $(DIR_LIST); do test -d "$$d" && chmod -f a+x "$$d"/*.sh; done || true
	@find . -type f -name '*.sh' -exec chmod -f a+x {} +
	@for d in $(DIR_LIST); do test -d "$$d" && chmod 775 "$$d"; done || true
	@for t in $(ALL_TOOLS_X); do test -f "$$t" && chmod 775 "$$t"; done || true
	@chmod 664 src/*.[hc] src/*/*.[hc] dclib/*.[hc]

#
#--------------------------

.PHONY : chown
chown:
	@printf "$(LOGFORMAT)" chown "-R $$( stat -c%u . 2>/dev/null || stat -f%u . ) ." ""
	@chown "$$( stat -c%u . 2>/dev/null || stat -f%u . )" *
	@for d in $(DIR_LIST); do test -d "$$d" && \
		chown -R "$$( stat -c%u . 2>/dev/null || stat -f%u . )" "$$d"; done || true

#
#--------------------------

.PHONY : chgrp
chgrp:
	@printf "$(LOGFORMAT)" chgrp "-R $$( stat -c%g . 2>/dev/null || stat -f%g . ) ." ""
	@chgrp "$$( stat -c%u . 2>/dev/null || stat -f%u . )" *
	@for d in $(DIR_LIST); do test -d "$$d" && \
		chgrp -R "$$( stat -c%g . 2>/dev/null || stat -f%g . )" "$$d"; done || true

#
#--------------------------

.PHONY : clean
clean:
	@printf "$(LOGFORMAT)" rm "output files + distrib" ""
	-@rm -fr _start-pos.tmp
	@find . -type d -name test.tmp -exec rm -rf {} +
	@rm -rf pool/tracks.tmp
	@rm -f $(RM_FILES)
	@rm -fr $(DISTRIB_RM)* $(LIBEXPORT)
	@cd dclib && rm -f $(DCLIB_PRIVATE)

.phony : do_clean+
do_clean+: clean
	@printf "$(LOGFORMAT)" rm "test files + template output" ""
	-@rm -f $(RM_FILES2)
	-@rm -fr doc

.PHONY : c+ clean+
c+ clean+: do_clean+

.PHONY : c++ clean++
c++ clean++: do_clean+ st

#
#--------------------------

.PHONY : debug
debug:
	@printf "$(LOGFORMAT)" enable debug "-> define -DDEBUG"
	@rm -f *.o $(ALL_TOOLS_X)
	@echo "-DDEBUG" >>$(MODE_FILE)
	@sort $(MODE_FILE) | uniq > $(MODE_FILE).tmp
# 2 steps to bypass a cygwin mv failure
	@cp $(MODE_FILE).tmp $(MODE_FILE)
	@rm -f $(MODE_FILE).tmp

#
#--------------------------

.PHONY : distrib2
distrib2:
ifeq ($(SYSTEM_LINUX),1)

	@printf "\n---------- DISTRIB LINUX/I386 ----------\n\n"
	@for t in $(ALL_TOOLS_X); do rm -f bin/$$t; done
	@$(MAKE) --no-print-directory clean+
	@M32=1 $(MAKE) --no-print-directory distrib
	@mv "$(DISTRIB_I386)" "save-$(DISTRIB_I386)"

	@printf "\n---------- DISTRIB LINUX/X86_64 ----------\n\n"
	@for t in $(ALL_TOOLS_X); do rm -f bin/$$t; done
	@$(MAKE) --no-print-directory clean+
	@$(MAKE) --no-print-directory distrib
	@mv "save-$(DISTRIB_I386)" "$(DISTRIB_I386)"

else
	@$(MAKE) --no-print-directory clean+ distrib
endif

#-----

.PHONY : distrib
distrib:
ifeq ($(SYSTEM),mac)
	@NOWIIMM=1 $(MAKE) --no-print-directory mac-distrib
else ifeq ($(SYSTEM),cygwin)
	rm -f version.h cygwin-copy.sh templates.sed
	NOWIIMM=1 $(MAKE) --no-print-directory all doc cygwin-copy.sh \
		$(CYGWIN_SCRIPTS) gen-distrib info
else
	NOWIIMM=1 STATIC=1 $(MAKE) --no-print-directory all doc gen-distrib info
endif

#-----

.PHONY : gen-distrib
gen-distrib:
	@printf "$(LOGFORMAT)" create "$(DISTRIB_PATH)" ""

ifeq ($(SYSTEM),cygwin)

	@rm -rf $(DISTRIB_PATH)/* 2>/dev/null || true
	@rm -rf $(DISTRIB_PATH) 2>/dev/null || true
	@mkdir -p $(DISTRIB_PATH)/bin/windows-sendto
	@mkdir -p $(DISTRIB_PATH)/scripts $(DISTRIB_PATH)/tmp
	@mkdir -p $(DISTRIB_PATH)/doc $(DISTRIB_PATH)/support
	@./cygwin-copy.sh
	@printf '@cmd\r\n' >$(DISTRIB_PATH)/bin/szs-console.bat
	@cp -p gpl-2.0.txt $(DISTRIB_PATH)
	@ln -f $(MAIN_TOOLS) $(CYGWIN_SCRIPTS) $(CYGWIN_INSTALL) $(DISTRIB_PATH)/bin
	@ln -f $(SETUP_DIR)/windows-sendto/*.bat $(DISTRIB_PATH)/bin/windows-sendto
	@ln -f $(CYGWIN_INSTALL) $(CYGWIN_UNINSTALL) $(SETUP_INFO) $(DISTRIB_PATH)
	@cp -p $(DOC_FILES) $(DISTRIB_PATH)/doc
	@cp -p $(SUPPORT_FILES) $(DISTRIB_PATH)/support
	@rm -f $(DISTRIB_PATH)/doc/$(IGNORE_DOC_FILES)
	@cp -rp $$( cat ./scripts/distrib.list ) $(DISTRIB_PATH)/scripts/
	@rm -rf $(DISTRIB_PATH)/scripts/*/.svn

	@zip -roq $(DISTRIB_PATH).zip $(DISTRIB_PATH)
	@chmod 664 $(DISTRIB_PATH).zip

else

	@printf "$(LOGFORMAT)" create "$(DISTRIB_PATH)" ""
	@rm -rf $(DISTRIB_PATH)
	@mkdir -p $(DISTRIB_PATH)/bin $(DISTRIB_PATH)/scripts
	@mkdir -p $(DISTRIB_PATH)/doc $(DISTRIB_PATH)/support

	@cp -p $(DISTRIB_FILES) $(DISTRIB_PATH)
	@ln -f $(MAIN_TOOLS) $(DISTRIB_PATH)/bin
	@for t in $(EXTRA_TOOLS); do [[ -f bin/$(SYSTEM)/$$t ]] \
		&& ln -f bin/$(SYSTEM)/$$t $(DISTRIB_PATH)/bin; done || true
	@cp -p $(DOC_FILES) $(DISTRIB_PATH)/doc
	@cp -p $(SUPPORT_FILES) $(DISTRIB_PATH)/support
	@rm -f $(DISTRIB_PATH)/doc/$(IGNORE_DOC_FILES)
	@cp -rp $$( cat ./scripts/distrib.list ) $(DISTRIB_PATH)/scripts/
	@rm -rf $(DISTRIB_PATH)/scripts/*/.svn

	@chmod -R 664 $(DISTRIB_PATH)
	@chmod a+x $(DISTRIB_PATH)/*.sh $(DISTRIB_PATH)/bin*/*
	-@ chmod a+x $(DISTRIB_PATH)/scripts/*.sh 2>/dev/null
	@chmod -R a+X $(DISTRIB_PATH)

	@tar -czf $(DISTRIB_PATH).tar.gz $(DISTRIB_PATH)
	@chmod 664 $(DISTRIB_PATH).tar.gz

endif

#-----

.PHONY : copy-distrib
copy-distrib: distrib2
	@printf "$(LOGFORMAT)" copy "$(DISTRIB_BASE).*" "-> $(DOWNLOAD_DIR)"
	@[[ -s "$(DISTRIB_I386)" ]] \
		&& cp --preserve=time "$(DISTRIB_I386)" "$(DOWNLOAD_DIR)" \
		|| true
	@[[ -s "$(DISTRIB_X86_64)" ]] \
		&& cp --preserve=time "$(DISTRIB_X86_64)" "$(DOWNLOAD_DIR)" \
		|| true
	@[[ -s "$(DISTRIB_CYGWIN32)" ]] \
		&& cp --preserve=time "$(DISTRIB_CYGWIN32)" "$(DOWNLOAD_DIR)" \
		|| true
	@[[ -s "$(DISTRIB_CYGWIN64)" ]] \
		&& cp --preserve=time "$(DISTRIB_CYGWIN64)" "$(DOWNLOAD_DIR)" \
		|| true

#
#--------------------------

.PHONY : doc
doc: $(MAIN_TOOLS) templates.sed gen-doc
	@mkdir -p ./doc

.PHONY : gen-doc
gen-doc:
	@printf "$(LOGFORMAT)" create documentation ""
	@chmod ug+x $(GEN_TEMPLATE)
	@$(GEN_TEMPLATE)

.PHONY : doc+
doc+: doc info

#
#--------------------------

.PHONY : flags
flags:
	@echo ""
	@echo "SYSTEM: |$(SYSTEM)|$(SYSTEM2)|"
	@echo "GCC:    |$(GCC_VERSION)|"
	@echo ""
	@echo "DCLIB_GCC + DCLIB_GCC_VERSION: $(DCLIB_GCC) $(DCLIB_GCC_VERSION)"
	@echo "DCLIB_DEFINES: $(DCLIB_DEFINES)"
	@echo "DCLIB_CFLAGS: $(DCLIB_CFLAGS)"
	@echo ""
	@echo "DEFINES: $(DEFINES)"
	@echo ""
	@echo "CFLAGS:  $(CFLAGS)"
	@echo ""
	@echo "LDFLAGS: $(LDFLAGS)"
	@echo ""
	@echo "OPT_STATIC: $(OPT_STATIC)"
	@echo ""
	@echo "LIBS: $(LIBS)"
	@echo ""
	@echo "C_OBJECTS: $(C_OBJECTS)"
	@echo ""
	@echo "UI_FILES: $(UI_FILES)"
	@echo ""
	@echo "ALL_TOOLS: $(ALL_TOOLS)"
	@echo ""
	@echo "WRAPPER_TOOLS: $(WRAPPER_TOOLS)"
	@echo ""
	@echo "ALL_TOOLS_X: $(ALL_TOOLS_X)"
	@echo ""

#
#--------------------------

.PHONY : info
info: szs.def wszst wkclt wkmpt
	@printf "$(LOGFORMAT)" create info.def ""
	@mkdir -p doc
	@./wszst _export makedoc		>  doc/info.def
	@./wkclt _export makedoc functions	>> doc/info.def
	@./wkmpt _export makedoc functions	>> doc/info.def

#
#--------------------------

.PHONY : install
install: all
ifeq ($(SYSTEM),cygwin)
	@[[ -d $(DISTRIB_PATH)/bin ]] || make distrib
	@chmod a+x "$(DISTRIB_PATH)/windows-install.exe"
	@( cd "$(DISTRIB_PATH)" && ./windows-install.exe )
else
	@chmod a+x install.sh
	@./install.sh --make
endif

.PHONY : install+
install+: clean+ all
	@chmod a+x install.sh
	@./install.sh --make

#--------------------------

.PHONY : install2
install2:
ifeq ($(SYSTEM_LINUX),1)

	@printf "\n---------- INSTALL LINUX/I386 ----------\n\n"
	@for t in $(ALL_TOOLS_X); do rm -f bin/$$t; done
	@$(MAKE) --no-print-directory clean+
	@M32=1 $(MAKE) -j --no-print-directory install

ifeq ($(HAVE_INSTBIN_32),1)
	@printf "$(LOGFORMAT)" copy "$(INSTBIN)/* to $(INSTBIN_32)"
	@for f in $(BIN_FILES); do [[ -f $(INSTBIN)/$$f ]] \
		&& cp -p $(INSTBIN)/$$f $(INSTBIN_32); done; true
endif

	@printf "\n---------- INSTALL LINUX/X86_64 ----------\n\n"
	@for t in $(ALL_TOOLS_X); do rm -f bin/$$t; done
	@$(MAKE) --no-print-directory clean+
	@$(MAKE) -j --no-print-directory install doc info

ifeq ($(HAVE_INSTBIN_64),1)
	@printf "$(LOGFORMAT)" copy "$(INSTBIN)/* to $(INSTBIN_64)"
	@for f in $(BIN_FILES); do [[ -f $(INSTBIN)/$$f ]] \
		&& cp -p $(INSTBIN)/$$f $(INSTBIN_64); done; true
endif

else
	@$(MAKE) --no-print-directory clean+ install
endif

#
#--------------------------

.PHONY : export32
export32:
	@printf "\n---------- BUILDING EXPORT (I386) ----------\n\n"
	$(MAKE) clean+
	@rm -rf ./bin/export-i386
	@mkdir -p ./bin/export-i386
	@M32=1 NOWIIMM=1 STATIC=1 $(MAKE) -j --no-print-directory all
	@for f in $(BIN_FILES); do [[ -f ./$$f ]] \
		&& cp -p ./$$f ./bin/export-i386/; done; true

.PHONY : export64
export64:
	@printf "\n---------- BUILDING EXPORT (X86_64) ----------\n\n"
	$(MAKE) clean+
	@rm -rf ./bin/export-x86_64
	@mkdir -p ./bin/export-x86_64
	@NOWIIMM=1 STATIC=1 $(MAKE) -j --no-print-directory all
	@for f in $(BIN_FILES); do [[ -f ./$$f ]] \
		&& cp -p ./$$f ./bin/export-x86_64/; done; true

.PHONY : export
export:
ifeq ($(SYSTEM_LINUX),1)

	$(MAKE) --no-print-directory export32 export64

else ifeq ($(SYSTEM),cygwin)

	@printf "\n---------- BUILDING EXPORT (CYGWIN) ----------\n\n"
	@rm -rf ./bin/export-cygwin
	@mkdir -p ./bin/export-cygwin
	@NOWIIMM=1 $(MAKE) --no-print-directory clean+ all
	@for f in $(BIN_FILES); do [[ -f ./$$f ]] \
		&& cp -p ./$$f ./bin/export-cygwin/; done; true
	@[[ -d "$(EXPORT_DIR)" ]] && cp -r ./bin/export-cygwin "$(EXPORT_DIR)/"

else ifeq ($(SYSTEM),mac)

	@printf "\n---------- BUILDING EXPORT (MAC) ----------\n\n"
	@rm -rf ./bin/export-mac
	@mkdir -p ./bin/export-mac
	@NOWIIMM=1 $(MAKE) --no-print-directory mac-distrib
	@for f in $(BIN_FILES); do [[ -f ./$$f ]] \
		&& cp -p ./$$f ./bin/export-mac/; done; true
	@[[ -d "$(EXPORT_DIR)" ]] && cp -r ./bin/export-mac "$(EXPORT_DIR)/"

else

	@printf "\n---------- BUILDING EXPORT ----------\n\n"
	@rm -rf ./bin/export
	@mkdir -p ./bin/export
	@NOWIIMM=1 STATIC=1 $(MAKE) --no-print-directory clean+ all
	@for f in $(BIN_FILES); do [[ -f ./$$f ]] \
		&& cp -p ./$$f ./bin/export/; done; true

endif

.PHONY : export+
export+: export
	@printf "\n---------- BUILDING EXPORT ----------\n\n"
	@printf "$(LOGFORMAT)" copy "export-bin to DISTRIB & LESERATTE"
	@cp -p bin/export-x86_64/wszst /n/www/download.wiimm.de/florian/bin/wszst
	@cp -p bin/export-x86_64/wszst /n/mkw-fun/distrib/bin/linux64/
	@cp -p bin/export-i386/wszst /n/mkw-fun/distrib/bin/linux32/
	@cp -p bin/export-cygwin/wszst.exe /n/mkw-fun/distrib/bin/cygwin/ || true

#
#--------------------------

.PHONY : libexport
libexport:
	@printf "$(LOGFORMAT)" export "-> $(LIBEXPORT)"
	@rm -rf $(LIBEXPORT)
	@mkdir -p $(LIBEXPORT)
	@cp -p $(LIBEX_FILES) $(LIBEXPORT)

#
#--------------------------

.PHONY : new
new:
	@printf "$(LOGFORMAT)" enable new "-> define -DNEW_FEATURES"
	@rm -f *.o $(ALL_TOOLS_X)
	@echo "-DNEW_FEATURES" >>$(MODE_FILE)
	@sort $(MODE_FILE) | uniq > $(MODE_FILE).tmp
# 2 steps to bypass a cygwin mv failure
	@cp $(MODE_FILE).tmp $(MODE_FILE)
	@rm -f $(MODE_FILE).tmp

#
#--------------------------

.PHONY : predef
predef:
	@gcc -E -dM none.c | sort

#
#--------------------------

templates.sed: Makefile
	@printf "$(LOGFORMAT)" create templates.sed ""
	@printf '%s\n' \
		'/^~/ d;' \
		's|@.@@@|$(VERSION_NUM)|g;' \
		's|@@@@-@@-@@|$(DATE)|g;' \
		's|@@:@@:@@|$(TIME)|g;' \
		's|@@AUTHOR@@|$(AUTHOR)|g;' \
		's|@@SYSTEM@@|$(SYSTEM)|g;' \
		's|@@SYSTEM2@@|$(SYSTEM2)|g;' \
		's|@@TOOLSET-SHORT@@|$(TOOLSET_SHORT)|g;' \
		's|@@TOOLSET-LONG@@|$(TOOLSET_LONG)|g;' \
		's|@@WSZST-SHORT@@|$(WSZST_SHORT)|g;' \
		's|@@WSZST-LONG@@|$(WSZST_LONG)|g;' \
		's|@@WBMGT-SHORT@@|$(WBMGT_SHORT)|g;' \
		's|@@WBMGT-LONG@@|$(WBMGT_LONG)|g;' \
		's|@@WCTCT-SHORT@@|$(WCTCT_SHORT)|g;' \
		's|@@WCTCT-LONG@@|$(WCTCT_LONG)|g;' \
		's|@@WIMGT-SHORT@@|$(WIMGT_SHORT)|g;' \
		's|@@WIMGT-LONG@@|$(WIMGT_LONG)|g;' \
		's|@@WKCLT-SHORT@@|$(WKCLT_SHORT)|g;' \
		's|@@WKCLT-LONG@@|$(WKCLT_LONG)|g;' \
		's|@@WKMPT-SHORT@@|$(WKMPT_SHORT)|g;' \
		's|@@WKMPT-LONG@@|$(WKMPT_LONG)|g;' \
		's|@@WLECT-SHORT@@|$(WLECT_SHORT)|g;' \
		's|@@WLECT-LONG@@|$(WLECT_LONG)|g;' \
		's|@@WMDLT-SHORT@@|$(WMDLT_SHORT)|g;' \
		's|@@WMDLT-LONG@@|$(WMDLT_LONG)|g;' \
		's|@@WPATT-SHORT@@|$(WPATT_SHORT)|g;' \
		's|@@WPATT-LONG@@|$(WPATT_LONG)|g;' \
		's|@@WSTRT-SHORT@@|$(WSTRT_SHORT)|g;' \
		's|@@WSTRT-LONG@@|$(WSTRT_LONG)|g;' \
		's|@@VERSION@@|$(VERSION)|g;' \
		's|@@VERSION-NUM@@|$(VERSION_NUM)|g;' \
		's|@@VERSION-INT@@|$(VERSION_INT)|g;' \
		's|@@VERSION-CODE@@|$(VERSION_CODE)|g;' \
		's|@@BETA-VERSION@@|$(BETA_VERSION)|g;' \
		's|@@BETA-SUFFIX@@|$(BETA_SUFFIX)|g;' \
		's|@@REV@@|$(REVISION)|g;' \
		's|@@REV-NUM@@|$(REVISION_NUM)|g;' \
		's|@@REV-NEXT@@|$(REVISION_NEXT)|g;' \
		's|@@BINTIME@@|$(BINTIME)|g;' \
		's|@@DATE@@|$(DATE)|g;' \
		's|@@TIME@@|$(TIME)|g;' \
		's|@@YEAR@@|$(YEAR)|g;' \
		's|@@INSTALL-PATH@@|$(INSTALL_PATH)|g;' \
		's|@@BIN-FILES@@|$(BIN_FILES)|g;' \
		's|@@SHARE-FILES@@|$(SHARE_FILES)|g;' \
		's|@@CYGWIN-DIR@@|$(CYGWIN_DIR)|g;' \
		's|@@CYGWIN-TOOLS@@|$(CYGWIN_TOOLS)|g;' \
		's|@@WIN-INSTALL-PATH@@|$(WIN_INSTALL_PATH)|g;' \
		's|@@DISTRIB-PATH@@|$(DISTRIB_PATH)|g;' \
		's|@@DISTRIB-I386@@|$(DISTRIB_I386)|g;' \
		's|@@DISTRIB-X86_64@@|$(DISTRIB_X86_64)|g;' \
		's|@@DISTRIB-MAC@@|$(DISTRIB_MAC)|g;' \
		's|@@DISTRIB-CYGWIN32@@|$(DISTRIB_CYGWIN64)|g;' \
		's|@@DISTRIB-CYGWIN64@@|$(DISTRIB_CYGWIN32)|g;' \
		's|@@URI-REPOS@@|$(URI_REPOS)|g;' \
		's|@@URI-VIEWVC@@|$(URI_VIEWVC)|g;' \
		's|@@URI-HOME@@|$(URI_HOME)|g;' \
		's|@@URI-SOURCE@@|$(URI_SOURCE)|g;' \
		's|@@URI-DOWNLOAD@@|$(URI_DOWNLOAD)|g;' \
		's|@@URI-DOWNLOAD-I386@@|$(URI_DOWNLOAD_I386)|g;' \
		's|@@URI-DOWNLOAD-X86_64@@|$(URI_DOWNLOAD_X86_64)|g;' \
		's|@@URI-DOWNLOAD-MAC@@|$(URI_DOWNLOAD_MAC)|g;' \
		's|@@URI-DOWNLOAD-CYGWIN@@|$(URI_DOWNLOAD_CYGWIN)|g;' \
		's|@@HAVE-XSRC@@|$(HAVE_XSRC)|g;' \
		>templates.sed

#
#--------------------------

.PHONY : st
st:
	@printf "$(LOGFORMAT)" svn status
	@[[ -h xsrc ]] && rm xsrc || true
	@test -d .svn && svn status | sort -k2 || true
	@printf "* N="
	@svn diff | grep ^+ | wc -l

.PHONY : test-compression-bounds
COMPRESSION_TEST_CFLAGS ?= -O2
COMPRESSION_TEST_LDFLAGS = -Wl,--gc-sections
ifeq ($(SYSTEM),mac)
  COMPRESSION_TEST_LDFLAGS = -Wl,-dead_strip
endif
COMPRESSION_TEST_SOURCES = ../tests/test-compression-bounds.c src/lib-nintendo.c \
                          src/lib-diff.c src/lib-vlx.c src/lib-lzovl.c src/lib-sszl.c \
                          src/lib-huff.c src/lib-yay0.c src/lib-lz10.c src/lib-nintendo-rl.c

# Override COMPRESSION_TEST_CFLAGS with -g -O1 -fsanitize=address,undefined
# to check every decoder and the shared allocator with sanitizers.
test-compression-bounds: version.h
	@mkdir -p bin
	$(CC) $(COMPRESSION_TEST_CFLAGS) -ffunction-sections -fdata-sections -I. -Isrc -Idclib $(COMPRESSION_TEST_SOURCES) $(COMPRESSION_TEST_LDFLAGS) -o bin/test-compression-bounds
	@./bin/test-compression-bounds

.PHONY : test-zdat-bounds
ZDAT_TEST_CFLAGS ?= -O2
test-zdat-bounds: version.h
	@mkdir -p bin
	$(CC) $(ZDAT_TEST_CFLAGS) -ffunction-sections -fdata-sections -I. -Isrc -Idclib ../tests/test-zdat-bounds.c src/lib-zdat.c $(COMPRESSION_TEST_LDFLAGS) -o bin/test-zdat-bounds
	@./bin/test-zdat-bounds

.PHONY : test-ztab-bounds
ZTAB_TEST_CFLAGS ?= -O2
test-ztab-bounds: version.h
	@mkdir -p bin
	$(CC) $(ZTAB_TEST_CFLAGS) -ffunction-sections -fdata-sections -I. -Isrc -Idclib ../tests/test-ztab-bounds.c src/lib-ztab.c $(COMPRESSION_TEST_LDFLAGS) -o bin/test-ztab-bounds
	@./bin/test-ztab-bounds

.PHONY : test-pvol-bounds
PVOL_TEST_CFLAGS ?= -O2
test-pvol-bounds: version.h
	@mkdir -p bin
	$(CC) $(PVOL_TEST_CFLAGS) -ffunction-sections -fdata-sections -I. -Isrc -Idclib ../tests/test-pvol-bounds.c src/lib-pvol.c src/lib-owned-entries.c $(COMPRESSION_TEST_LDFLAGS) -o bin/test-pvol-bounds
	@./bin/test-pvol-bounds

.PHONY : test-g1tgz
G1TGZ_TEST_CFLAGS ?= -O2
test-g1tgz: version.h
	@mkdir -p bin
	$(CC) $(G1TGZ_TEST_CFLAGS) -ffunction-sections -fdata-sections -I. -Isrc -Idclib ../tests/test-g1tgz.c src/lib-g1t.c $(COMPRESSION_TEST_LDFLAGS) -lz -o bin/test-g1tgz
	@./bin/test-g1tgz

.PHONY : test-zlib-grow
ZLIB_GROW_TEST_CFLAGS ?= -O2
test-zlib-grow: version.h
	@mkdir -p bin
	$(CC) $(ZLIB_GROW_TEST_CFLAGS) -Dinflate=zlib_test_inflate -ffunction-sections -fdata-sections -I. -Isrc -Idclib ../tests/test-zlib-grow.c src/lib-szs.c $(COMPRESSION_TEST_LDFLAGS) -lz -o bin/test-zlib-grow
	@./bin/test-zlib-grow

.PHONY : test-mdr-bounds
MDR_TEST_CFLAGS ?= -O2
test-mdr-bounds: version.h
	@mkdir -p bin
	$(CC) $(MDR_TEST_CFLAGS) -ffunction-sections -fdata-sections -I. -Isrc -Idclib ../tests/test-mdr-bounds.c src/lib-mdr.c $(COMPRESSION_TEST_LDFLAGS) -lz -o bin/test-mdr-bounds
	@./bin/test-mdr-bounds

.PHONY : test-layton-bg
LAYTON_BG_TEST_CFLAGS ?= -O2
test-layton-bg: version.h
	@mkdir -p bin
	$(CC) $(LAYTON_BG_TEST_CFLAGS) -ffunction-sections -fdata-sections -I. -Isrc -Idclib ../tests/test-layton-bg.c src/lib-layton-bg.c src/lib-nintendo.c src/lib-lz10.c src/lib-huff.c src/lib-nintendo-rl.c $(COMPRESSION_TEST_LDFLAGS) -o bin/test-layton-bg
	@./bin/test-layton-bg

.PHONY : test-sarc-bounds
SARC_TEST_CFLAGS ?= -O2
test-sarc-bounds: version.h
	@mkdir -p bin
	$(CC) $(SARC_TEST_CFLAGS) -ffunction-sections -fdata-sections -I. -Isrc -Idclib ../tests/test-sarc-bounds.c src/lib-sarc.c $(COMPRESSION_TEST_LDFLAGS) -o bin/test-sarc-bounds
	@./bin/test-sarc-bounds

.PHONY : test-darc-bounds
DARC_TEST_CFLAGS ?= -O2
test-darc-bounds: version.h
	@mkdir -p bin
	$(CC) $(DARC_TEST_CFLAGS) -ffunction-sections -fdata-sections -I. -Isrc -Idclib ../tests/test-darc-bounds.c src/lib-darc.c $(COMPRESSION_TEST_LDFLAGS) -o bin/test-darc-bounds
	@./bin/test-darc-bounds

.PHONY : test-narc-bounds
NARC_TEST_CFLAGS ?= -O2
test-narc-bounds: version.h
	@mkdir -p bin
	$(CC) $(NARC_TEST_CFLAGS) -ffunction-sections -fdata-sections -I. -Isrc -Idclib ../tests/test-narc-bounds.c src/lib-narc.c $(COMPRESSION_TEST_LDFLAGS) -o bin/test-narc-bounds
	@./bin/test-narc-bounds

.PHONY : test-zip
ZIP_TEST_CFLAGS ?= -O2
test-zip: version.h
	@mkdir -p bin
	$(CC) $(ZIP_TEST_CFLAGS) -ffunction-sections -fdata-sections -I. -Isrc -Idclib ../tests/test-zip.c src/lib-zip.c $(COMPRESSION_TEST_LDFLAGS) -lz -o bin/test-zip
	@./bin/test-zip

.PHONY : test-luminous-bg
LUMINOUS_BG_TEST_CFLAGS ?= -O2
test-luminous-bg: version.h
	@mkdir -p bin
	$(CC) $(LUMINOUS_BG_TEST_CFLAGS) -ffunction-sections -fdata-sections -I. -Isrc -Idclib ../tests/test-luminous-bg.c src/lib-luminous-bg.c $(COMPRESSION_TEST_LDFLAGS) -o bin/test-luminous-bg
	@./bin/test-luminous-bg

.PHONY : test-lze
LZE_TEST_CFLAGS ?= -O2
test-lze: version.h
	@mkdir -p bin
	$(CC) $(LZE_TEST_CFLAGS) -ffunction-sections -fdata-sections -I. -Isrc -Idclib ../tests/test-lze.c src/lib-lze.c src/lib-nintendo.c $(COMPRESSION_TEST_LDFLAGS) -o bin/test-lze
	@./bin/test-lze

.PHONY : test-iear
IEAR_TEST_CFLAGS ?= -O2
test-iear: version.h
	@mkdir -p bin
	$(CC) $(IEAR_TEST_CFLAGS) -ffunction-sections -fdata-sections -I. -Isrc -Idclib ../tests/test-iear.c src/lib-iear.c $(COMPRESSION_TEST_LDFLAGS) -o bin/test-iear
	@./bin/test-iear

.PHONY : test-soma
SOMA_TEST_CFLAGS ?= -O2
test-soma: version.h
	@mkdir -p bin
	$(CC) $(SOMA_TEST_CFLAGS) -ffunction-sections -fdata-sections -I. -Isrc -Idclib ../tests/test-soma.c src/lib-soma.c src/lib-nintendo.c $(COMPRESSION_TEST_LDFLAGS) -o bin/test-soma
	@./bin/test-soma

.PHONY : test-cvspr
CVSPR_TEST_CFLAGS ?= -O2
test-cvspr: version.h
	@mkdir -p bin
	$(CC) $(CVSPR_TEST_CFLAGS) -ffunction-sections -fdata-sections -I. -Isrc -Idclib ../tests/test-cvspr.c src/lib-cvspr.c $(COMPRESSION_TEST_LDFLAGS) -o bin/test-cvspr
	@./bin/test-cvspr


.PHONY : test-pck2
PCK2_TEST_CFLAGS ?= -O2
test-pck2: version.h
	@mkdir -p bin
	$(CC) $(PCK2_TEST_CFLAGS) -ffunction-sections -fdata-sections -I. -Isrc -Idclib ../tests/test-pck2.c src/lib-pck2.c $(COMPRESSION_TEST_LDFLAGS) -o bin/test-pck2
	@./bin/test-pck2

.PHONY : test-sadl
SADL_TEST_CFLAGS ?= -O2
test-sadl: version.h
	@mkdir -p bin
	$(CC) $(SADL_TEST_CFLAGS) -ffunction-sections -fdata-sections -I. -Isrc -Idclib ../tests/test-sadl.c src/lib-sadl.c $(COMPRESSION_TEST_LDFLAGS) -o bin/test-sadl
	@./bin/test-sadl

.PHONY : test-pikarc
PIKARC_TEST_CFLAGS ?= -O2
test-pikarc: version.h
	@mkdir -p bin
	$(CC) $(PIKARC_TEST_CFLAGS) -ffunction-sections -fdata-sections -I. -Isrc -Idclib ../tests/test-pikarc.c src/lib-pik1.c $(COMPRESSION_TEST_LDFLAGS) -lm -o bin/test-pikarc
	@./bin/test-pikarc

.PHONY : test-alar
ALAR_TEST_CFLAGS ?= -O2
test-alar: version.h
	@mkdir -p bin
	$(CC) $(ALAR_TEST_CFLAGS) -ffunction-sections -fdata-sections -I. -Isrc -Idclib ../tests/test-alar.c src/lib-alar.c $(COMPRESSION_TEST_LDFLAGS) -o bin/test-alar
	@./bin/test-alar

.PHONY : test-xpck-bounds
XPCK_TEST_CFLAGS ?= -O2
test-xpck-bounds: version.h
	@mkdir -p bin
	$(CC) $(XPCK_TEST_CFLAGS) -ffunction-sections -fdata-sections -I. -Isrc -Idclib ../tests/test-xpck-bounds.c src/lib-xpck.c src/lib-owned-entries.c $(COMPRESSION_TEST_LDFLAGS) -lz -o bin/test-xpck-bounds
	@./bin/test-xpck-bounds

.PHONY : test-gpak-bounds
GPAK_TEST_CFLAGS ?= -O2
test-gpak-bounds: version.h
	@mkdir -p bin
	$(CC) $(GPAK_TEST_CFLAGS) -ffunction-sections -fdata-sections -I. -Isrc -Idclib ../tests/test-gpak-bounds.c src/lib-gpak.c $(COMPRESSION_TEST_LDFLAGS) -o bin/test-gpak-bounds
	@./bin/test-gpak-bounds

.PHONY : test-brstm-bounds
BRSTM_TEST_CFLAGS ?= -O2
test-brstm-bounds: version.h
	@mkdir -p bin
	$(CC) $(BRSTM_TEST_CFLAGS) -ffunction-sections -fdata-sections -I. -Isrc -Idclib ../tests/test-brstm-bounds.c src/lib-brstm.c src/lib-dspadpcm.c $(COMPRESSION_TEST_LDFLAGS) -lm -o bin/test-brstm-bounds
	@./bin/test-brstm-bounds

.PHONY : test-mpbin
# Recompile the decoder so this target also supports sanitizer instrumentation.
MPBIN_TEST_CFLAGS ?= -O2
test-mpbin: version.h $(ALL_OBJECTS) $(TOBJ_wtest)
	@mkdir -p bin
	$(CC) $(CFLAGS) $(DEFINES) $(MPBIN_TEST_CFLAGS) $(LDFLAGS) -include ../tests/test-mpbin-alloc.h ../tests/test-mpbin.c src/lib-mpbin.c $(filter-out lib-mpbin.o,$(ALL_OBJECTS)) $(filter-out lib-mpbin.o $(ALL_OBJECTS),$(TOBJ_wtest)) $(LIBS) $(TOPT_wtest) -o bin/test-mpbin
	@./bin/test-mpbin

.PHONY : test-nitro
# Use the same format dependencies and platform libraries as wtest so the
# suite stays linkable when codec implementations move into separate files.
test-nitro: version.h $(ALL_OBJECTS) $(TOBJ_wtest)
	@mkdir -p bin
	$(CC) $(CFLAGS) $(DEFINES) $(LDFLAGS) ../tests/test-nitro.c $(ALL_OBJECTS) $(filter-out $(ALL_OBJECTS),$(TOBJ_wtest)) $(LIBS) $(TOPT_wtest) -o bin/test-nitro
	@./bin/test-nitro

.PHONY : test-afs
test-afs: version.h $(ALL_OBJECTS) $(TOBJ_wtest)
	@mkdir -p bin
	$(CC) $(CFLAGS) $(DEFINES) $(LDFLAGS) ../tests/test-afs.c $(ALL_OBJECTS) $(filter-out $(ALL_OBJECTS),$(TOBJ_wtest)) $(LIBS) $(TOPT_wtest) -o bin/test-afs
	@./bin/test-afs

.PHONY : test-babyz
test-babyz: version.h $(ALL_OBJECTS) $(TOBJ_wtest)
	@mkdir -p bin
	$(CC) $(CFLAGS) $(DEFINES) $(LDFLAGS) ../tests/test-babyz.c $(ALL_OBJECTS) $(filter-out $(ALL_OBJECTS),$(TOBJ_wtest)) $(LIBS) $(TOPT_wtest) -o bin/test-babyz
	@./bin/test-babyz

.PHONY : test-cpac
test-cpac: version.h $(ALL_OBJECTS) $(TOBJ_wtest)
	@mkdir -p bin
	$(CC) $(CFLAGS) $(DEFINES) $(LDFLAGS) ../tests/test-cpac.c $(ALL_OBJECTS) $(filter-out $(ALL_OBJECTS),$(TOBJ_wtest)) $(LIBS) $(TOPT_wtest) -o bin/test-cpac
	@./bin/test-cpac

.PHONY : test-l5pac
test-l5pac: version.h $(ALL_OBJECTS) $(TOBJ_wtest)
	@mkdir -p bin
	$(CC) $(CFLAGS) $(DEFINES) $(LDFLAGS) ../tests/test-l5pac.c $(ALL_OBJECTS) $(filter-out $(ALL_OBJECTS),$(TOBJ_wtest)) $(LIBS) $(TOPT_wtest) -o bin/test-l5pac
	@./bin/test-l5pac

.PHONY : test-filetype-table
test-filetype-table: version.h $(ALL_OBJECTS) $(TOBJ_wtest)
	@mkdir -p bin
	$(CC) $(CFLAGS) $(DEFINES) $(LDFLAGS) ../tests/test-filetype-table.c $(ALL_OBJECTS) $(filter-out $(ALL_OBJECTS),$(TOBJ_wtest)) $(LIBS) $(TOPT_wtest) -o bin/test-filetype-table
	@./bin/test-filetype-table

.PHONY : test
test:
	@printf "$(LOGFORMAT)" enable test "-> define -DTEST"
	@rm -f *.o $(ALL_TOOLS_X)
	@echo "-DTEST" >>$(MODE_FILE)
	@sort $(MODE_FILE) | uniq > $(MODE_FILE).tmp
# 2 steps to bypass a cygwin mv failure
	@cp $(MODE_FILE).tmp $(MODE_FILE)
	@rm -f $(MODE_FILE).tmp

#
#--------------------------

.PHONY : test-trace
test-trace:
	@printf "$(LOGFORMAT)" enable testtrace "-> define -DTESTTRACE"
	@rm -f *.o $(ALL_TOOLS_X)
	@echo "-DTESTTRACE" >>$(MODE_FILE)
	@sort $(MODE_FILE) | uniq > $(MODE_FILE).tmp
# 2 steps to bypass a cygwin mv failure
	@cp $(MODE_FILE).tmp $(MODE_FILE)
	@rm -f $(MODE_FILE).tmp

#
#--------------------------

.PHONY : tools
tools: $(ALL_TOOLS)

#
#--------------------------

.PHONY : wait
wait:
	@printf "$(LOGFORMAT)" enable wait "-> define -DWAIT_ENABLED"
	@rm -f *.o $(ALL_TOOLS_X)
	@echo "-DWAIT_ENABLED" >>$(MODE_FILE)
	@sort $(MODE_FILE) | uniq > $(MODE_FILE).tmp
# 2 steps to bypass a cygwin mv failure
	@cp $(MODE_FILE).tmp $(MODE_FILE)
	@rm -f $(MODE_FILE).tmp

#
#--------------------------

.PHONY : wrapper
wrapper:
	@printf "$(LOGFORMAT)" create "wrapper scripts"
	@mkdir -p ./bin/wrapper
	@for f in $(WRAPPER_TOOLS); do \
		printf '#!/usr/bin/sh\nwszst %s "$$@"\n' "$$f" >./bin/wrapper/$$f; done
	@chmod 775 ./bin/wrapper/*

#
###############################################################################
# help rule

.PHONY : help
help:
	@echo  ""
	@echo  "$(DATE) $(TIME) - $(VERSION) - svn r$(REVISION):$(REVISION_NEXT)"
	@echo  ""
	@echo  " make		:= make all"
	@echo  " make all	make all tools and install scripts"
	@echo  " make all+	:= make clean+ all distrib"
	@echo  " make _tool_	compile only the named '_tool_' (wszst,...)"
	@echo  " make tools	make all tools"
	@echo  " make libexport create directory '$(LIBEXPORT)' with export files."
	@echo  ""
	@echo  " make clean	remove all output files"
	@echo  " make clean+	make clean & rm test_files & rm template_output"
	@echo  ""
	@echo  " make debug	enable '-DDEBUG'"
	@echo  " make test	enable '-DTEST'"
	@echo  " make new	enable '-DNEW_FEATURES'"
	@echo  " make wait	enable '-DWAIT'"
	@echo  " make testtrace	enable '-DTESTTRACE'"
	@echo  " make flags	print DEFINES, CFLAGS and LDFLAGS"
	@echo  ""
	@echo  " make doc	generate doc files from their templates"
	@echo  " make distrib	make all & build $(DISTRIB_PATH)"
	@echo  " make distrib2	make distrib (i386 + X86_64 for linux)"
	@echo  " make install	make all & copy tools to $(INSTALL_PATH)"
	@echo  " make install+	:= make clean+ install"
	@echo  " make install2	make install+ (i386 + X86_64 for linux)"
	@echo  ""
	@echo  " make chmod	change mode 775/644 for known dirs and files"
	@echo  " make chown	change owner of all dirs+files to owner of ."
	@echo  " make chgrp	change group of all dirs+files to group of ."
	@echo  " make ch+	:= make chmod chown chgrp"
	@echo  ""
	@echo  " make help	print this help"
	@echo  ""
	@echo  "-------------------------------------------------------------------------------"
	@awk -F: '/^.PHONY/ { gsub(/[[:blank:]]*/,"",$$2); print $$2}' $(MYMAKE) \
		| sort | pr -5T -w80
	@echo  "-------------------------------------------------------------------------------"

#	@echo "------"
#	@echo $(TOBJ_ALL)
#	@echo "------"
#	@echo $(C_OBJECTS)
#	@echo "------"
#	@echo $(SZS_O)
#	@echo "------"

# Test-only oracles. QuickLZ is native inside wszst (COMPRESS to a .qlz
# destination, DECOMPRESS auto-detects 1.20 vs 1.4.0); these standalone vendor
# programs are NOT part of `all` and are not installed. They exist so the
# native codec can be re-validated against upstream after a vendor re-drop:
#   make wqlz_comp_140 wqlz_decomp_140 wqlz_comp_120 wqlz_decomp_120
# then cross-decode our output with theirs and vice versa.
.PHONY: qlz-oracle
qlz-oracle: wqlz_comp_120 wqlz_decomp_120 wqlz_comp_140 wqlz_decomp_140

wqlz_comp_120: src/wqlz_comp_120.c
	$(CC) $(CFLAGS) $< -o $@

wqlz_decomp_120: src/wqlz_decomp_120.c
	$(CC) $(CFLAGS) $< -o $@

wqlz_comp_140: src/wqlz_comp_140.c
	$(CC) $(CFLAGS) $< -o $@

wqlz_decomp_140: src/wqlz_decomp_140.c
	$(CC) $(CFLAGS) $< -o $@

.PHONY : test-jupiterpck-bounds
test-jupiterpck-bounds: version.h
	@mkdir -p bin
	$(CC) -O2 -I. -Isrc -Idclib ../tests/test-jupiterpck-bounds.c src/lib-jupiterpck.c -o bin/test-jupiterpck-bounds
	@./bin/test-jupiterpck-bounds

.PHONY : test-ue4pak-roundtrip
test-ue4pak-roundtrip: version.h $(ALL_OBJECTS) $(TOBJ_wtest)
	@mkdir -p bin
	$(CC) $(CFLAGS) $(DEFINES) $(LDFLAGS) ../tests/test-ue4pak-roundtrip.c $(ALL_OBJECTS) $(filter-out $(ALL_OBJECTS),$(TOBJ_wtest)) $(LIBS) $(TOPT_wtest) -o bin/test-ue4pak-roundtrip
	@./bin/test-ue4pak-roundtrip

.PHONY : test-aamp-header-bounds
test-aamp-header-bounds: version.h $(ALL_OBJECTS) $(TOBJ_wtest)
	@mkdir -p bin
	$(CC) $(CFLAGS) $(DEFINES) $(LDFLAGS) -g -O1 -fsanitize=address,undefined ../tests/test-aamp-header-bounds.c src/lib-aamp.c $(filter-out lib-aamp.o,$(ALL_OBJECTS)) $(filter-out $(ALL_OBJECTS),$(TOBJ_wtest)) $(LIBS) $(TOPT_wtest) -o bin/test-aamp-header-bounds
	@./bin/test-aamp-header-bounds

.PHONY : test-nurpdb-bounds
test-nurpdb-bounds: version.h $(ALL_OBJECTS) $(TOBJ_wtest)
	@mkdir -p bin
	$(CC) $(CFLAGS) $(DEFINES) $(LDFLAGS) -g -O1 -fsanitize=address,undefined ../tests/test-nurpdb-bounds.c src/lib-nurpdb.c $(filter-out lib-nurpdb.o,$(ALL_OBJECTS)) $(filter-out $(ALL_OBJECTS),$(TOBJ_wtest)) $(LIBS) $(TOPT_wtest) -o bin/test-nurpdb-bounds
	@./bin/test-nurpdb-bounds
