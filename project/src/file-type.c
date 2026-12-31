
//
///////////////////////////////////////////////////////////////////////////////
//////   This file is created by a script. Modifications will be lost!   //////
///////////////////////////////////////////////////////////////////////////////

#include "file-type.h"

//
///////////////////////////////////////////////////////////////////////////////
//////////////////////////////   FileTypeTab[]   //////////////////////////////
///////////////////////////////////////////////////////////////////////////////

const char filetype_info_unknown[] = "?";
const char filetype_info_not_supported[] = "not supported";

const file_type_t FileTypeTab[FF_N + 1] = {

	// FF_UNKNOWN = 0
	{ FF_UNKNOWN, 0, 0, "?", ".bin", ".szs", ".bin", FFT_VALID, 0, { 0 }, // no magic
		0, filetype_info_not_supported, filetype_info_not_supported, "Unknown file" },

	// FF_YAZ0 = 1
	{ FF_YAZ0, 0, 0, "YAZ0", ".szs", ".szs", ".szs", FFT_VALID | FFT_COMPRESS | FFT_TRACK, 4,
		{ 0x59, 0x61, 0x7a, 0x30 }, // "Yaz0"
		0, "0", "0,1", "YAZ compression" },

	// FF_YAZ1 = 2
	{ FF_YAZ1, 0, 0, "YAZ1", ".szs", ".szs", ".szs", FFT_VALID | FFT_COMPRESS | FFT_TRACK, 4,
		{ 0x59, 0x61, 0x7a, 0x31 }, // "Yaz1"
		0, "1", "0,1", "YAZ compression" },

	// FF_XYZ = 3
	{ FF_XYZ, 0, 0, "XYZ", ".xyz", ".szs", ".xyz", FFT_VALID | FFT_COMPRESS | FFT_TRACK, 0,
		{ 0 }, // no magic
		0, MinusString, MinusString, "disguise YAZ compression" },

	// FF_BZ = 4
	{ FF_BZ, 0, 0, "BZ", ".bz", ".szs", ".bz", FFT_VALID | FFT_COMPRESS | FFT_TRACK, 4,
		{ 0x57, 0x42, 0x5a, 0x61 }, // "WBZa"
		0, MinusString, MinusString, "YAZ0 like, but with bzip2 compression" },

	// FF_YBZ = 5
	{ FF_YBZ, 0, 0, "YBZ", ".ybz", ".szs", ".ybz", FFT_VALID | FFT_COMPRESS | FFT_TRACK, 4,
		{ 0x59, 0x42, 0x5a, 0x30 }, // "YBZ0"
		0, MinusString, MinusString, "YAZ0 like header, but with bzip2 compression" },

	// FF_BZIP2 = 6
	{ FF_BZIP2, 0, 0, "BZIP2", ".bz2", ".szs", ".bz2", FFT_VALID | FFT_COMPRESS | FFT_TRACK, 0,
		{ 0 }, // no magic
		0, MinusString, MinusString, "bzip2 compressed file" },

	// FF_LZ = 7
	{ FF_LZ, 0, 0, "LZ", ".lz", ".szs", ".lz", FFT_VALID | FFT_COMPRESS | FFT_TRACK, 4,
		{ 0x57, 0x4c, 0x5a, 0x61 }, // "WLZa"
		0, MinusString, MinusString, "YAZ0 like, but with LZMA compression" },

	// FF_YLZ = 8
	{ FF_YLZ, 0, 0, "YLZ", ".ylz", ".szs", ".ylz", FFT_VALID | FFT_COMPRESS | FFT_TRACK, 4,
		{ 0x59, 0x4c, 0x5a, 0x30 }, // "YLZ0"
		0, MinusString, MinusString, "YAZ0 like header, but with LZMA compression" },

	// FF_LZMA = 9
	{ FF_LZMA, 0, 0, "LZMA", ".lzma", ".szs", ".lzma", FFT_VALID | FFT_COMPRESS | FFT_TRACK, 0,
		{ 0 }, // no magic
		0, MinusString, MinusString, "LZMA compressed file" },

	// FF_XZ = 10
	{ FF_XZ, 0, 0, "XZ", ".xz", ".szs", ".xz", FFT_VALID | FFT_COMPRESS, 0, { 0 }, // no magic
		0, MinusString, MinusString, "xz compressed file" },

	// FF_U8 = 11
	{ FF_U8, 0, 0, "U8", ".arc", ".szs", ".arc",
		FFT_VALID | FFT_ARCHIVE | FFT_TRACK | FFT_CREATE | FFT_EXTRACT | FFT_CUT | FFT_LINK, 4,
		{ 0x55, 0xaa, 0x38, 0x2d }, // "Uª8-"
		0, MinusString, MinusString, "Nintendos archive format" },

	// FF_WU8 = 12
	{ FF_WU8, 0, 0, "WU8", ".wu8", ".wu8", ".wu8",
		FFT_VALID | FFT_ARCHIVE | FFT_TRACK | FFT_CREATE | FFT_EXTRACT | FFT_CUT | FFT_LINK, 4,
		{ 0x57, 0x55, 0x38, 0x61 }, // "WU8a"
		0, MinusString, MinusString, "Wiimms differential U8" },

	// FF_RARC = 13
	{ FF_RARC, 0, 0, "RARC", ".rarc", ".arc", ".rarc",
		FFT_VALID | FFT_ARCHIVE | FFT_CREATE | FFT_EXTRACT | FFT_CUT, 4,
		{ 0x52, 0x41, 0x52, 0x43 }, // "RARC"
		0, MinusString, MinusString, "Archive format for objects" },

	// FF_BRRES = 14
	{ FF_BRRES, 0, 0, "BRRES", ".brres", ".szs", ".bres",
		FFT_VALID | FFT_ARCHIVE | FFT_CREATE | FFT_EXTRACT | FFT_CUT, 4,
		{ 0x62, 0x72, 0x65, 0x73 }, // "bres"
		0, MinusString, MinusString, "Archive format for objects" },

	// FF_BREFF = 15
	{ FF_BREFF, 0, 0, "BREFF", ".breff", ".szs", ".reff",
		FFT_VALID | FFT_ARCHIVE | FFT_CREATE | FFT_EXTRACT, 4, { 0x52, 0x45, 0x46, 0x46 }, // "REFF"
		0, "9,11", "9,11", "Main file of an effect pair" },

	// FF_BREFT = 16
	{ FF_BREFT, 0, 0, "BREFT", ".breft", ".szs", ".reft",
		FFT_VALID | FFT_ARCHIVE | FFT_CREATE | FFT_EXTRACT | FFT_CUT, 4,
		{ 0x52, 0x45, 0x46, 0x54 }, // "REFT"
		0, "9,11", "9,11", "Image file of an effect pair" },

	// FF_RKC = 17
	{ FF_RKC, 0, 0, "RKC", ".rkc", ".szs", ".rkc",
		FFT_VALID | FFT_ARCHIVE | FFT_CREATE | FFT_EXTRACT | FFT_CUT, 0, { 0 }, // no magic
		0, filetype_info_unknown, filetype_info_unknown, EmptyString },

	// FF_PACK = 18
	{ FF_PACK, 0, 0, "PACK", ".pack", ".szs", ".pack",
		FFT_VALID | FFT_ARCHIVE | FFT_CREATE | FFT_EXTRACT | FFT_CUT, 4,
		{ 0x50, 0x41, 0x43, 0x4b }, // "PACK"
		0, MinusString, MinusString, "Simple archive format" },

	// FF_USE_LTA = 19
	{ FF_USE_LTA, 0, 0, "USE-LTA", ".szs", ".szs", ".szs", FFT_VALID, 8,
		{ 0x23, 0x55, 0x53, 0x45, 0x2d, 0x4c, 0x54, 0x41 }, // "#USE-LTA"
		0, MinusString, MinusString, "LE-CODE redirect to LTA" },

	// FF_LTA = 20
	{ FF_LTA, 0, 0, "LTA", ".lta", "", ".lta",
		FFT_VALID | FFT_ARCHIVE | FFT_CREATE | FFT_EXTRACT | FFT_CUT, 8,
		{ 0x4c, 0x54, 0x52, 0x2d, 0x41, 0x52, 0x43, 0x48 }, // "LTR-ARCH"
		0, MinusString, MinusString, "LE-CODE Track Archive" },

	// FF_LFL = 21
	{ FF_LFL, 0, 0, "LFL", ".lfl", ".szs", ".lfl",
		FFT_VALID | FFT_ARCHIVE | FFT_CREATE | FFT_EXTRACT | FFT_CUT, 4,
		{ 0x4c, 0x2d, 0x46, 0x4c }, // "L-FL"
		0, MinusString, MinusString, "LE-CODE File List" },

	// FF_CHR = 22
	{ FF_CHR, FF_CHR, FF_CHR_TXT, "CHR", ".chr", ".szs", ".chr0",
		FFT_VALID | FFT_BRSUB | FFT_BRSUB2 | FFT_CUT | FFT_DECODE | FFT_ENCODE, 4,
		{ 0x43, 0x48, 0x52, 0x30 }, // "CHR0"
		"AnmChr(NW4R)", "5,(*)", "4,5", "Model movement animations" },

	// FF_CLR = 23
	{ FF_CLR, FF_CLR, FF_CLR_TXT, "CLR", ".clr", ".szs", ".clr0",
		FFT_VALID | FFT_BRSUB | FFT_BRSUB2 | FFT_CUT | FFT_DECODE | FFT_ENCODE, 4,
		{ 0x43, 0x4c, 0x52, 0x30 }, // "CLR0"
		"AnmClr(NW4R)", "4,(*)", "3,4", "Colour changing animations" },

	// FF_MDL = 24
	{ FF_MDL, FF_MDL, FF_MDL_TXT, "MDL", ".mdl", ".szs", ".mdl0",
		FFT_VALID | FFT_BRSUB | FFT_BRSUB2 | FFT_CUT | FFT_DECODE | FFT_PATCH, 4,
		{ 0x4d, 0x44, 0x4c, 0x30 }, // "MDL0"
		"3DModels(NW4R)", "11,(*)", filetype_info_not_supported, "Model files" },

	// FF_PAT = 25
	{ FF_PAT, FF_PAT, FF_PAT_TXT, "PAT", ".pat", ".szs", ".pat0",
		FFT_VALID | FFT_BRSUB | FFT_CUT | FFT_DECODE | FFT_ENCODE, 4,
		{ 0x50, 0x41, 0x54, 0x30 }, // "PAT0"
		"AnmTexPat(NW4R)", "4,(*)", "4", "Texture swapping animations" },

	// FF_SCN = 26
	{ FF_SCN, FF_SCN, FF_SCN_TXT, "SCN", ".scn", ".szs", ".scn0",
		FFT_VALID | FFT_BRSUB | FFT_BRSUB2 | FFT_CUT | FFT_DECODE | FFT_ENCODE, 4,
		{ 0x53, 0x43, 0x4e, 0x30 }, // "SCN0"
		"AnmScn(NW4R)", "5,(*)", filetype_info_not_supported, "Polygon morphing animations" },

	// FF_SHP = 27
	{ FF_SHP, FF_SHP, FF_SHP_TXT, "SHP", ".shp", ".szs", ".shp0",
		FFT_VALID | FFT_BRSUB | FFT_BRSUB2 | FFT_CUT | FFT_DECODE | FFT_ENCODE, 4,
		{ 0x53, 0x48, 0x50, 0x30 }, // "SHP0"
		"AnmShp(NW4R)", "4,(*)", "3,4", "Vertex morph animations" },

	// FF_SRT = 28
	{ FF_SRT, FF_SRT, FF_SRT_TXT, "SRT", ".srt", ".szs", ".srt0",
		FFT_VALID | FFT_BRSUB | FFT_BRSUB2 | FFT_CUT | FFT_DECODE | FFT_ENCODE, 4,
		{ 0x53, 0x52, 0x54, 0x30 }, // "SRT0"
		"AnmTexSrt(NW4R)", "5,(*)", "4,5", "Texture movement animations" },

	// FF_TEX = 29
	{ FF_TEX, 0, 0, "TEX", ".tex", ".szs", ".tex0",
		FFT_VALID | FFT_GRAPHIC | FFT_BRSUB | FFT_CUT | FFT_DECODE | FFT_ENCODE, 4,
		{ 0x54, 0x45, 0x58, 0x30 }, // "TEX0"
		"Textures(NW4R)", "3,(*)", "3", "Texture file" },

	// FF_TEX_CT = 30
	{ FF_TEX_CT, 0, 0, "TEX+CT", ".tex", ".szs", ".tex0",
		FFT_VALID | FFT_GRAPHIC | FFT_BRSUB | FFT_CUT | FFT_DECODE | FFT_ENCODE | FFT_PATCH, 0,
		{ 0 }, // no magic
		0, "3,(*)", "3", "Texture file with CTGP-CODE" },

	// FF_CTDEF = 31
	{ FF_CTDEF, 0, 0, "CT-DEF", ".txt", ".szs", ".txt",
		FFT_VALID | FFT_TEXT | FFT_DECODE | FFT_ENCODE | FFT_PARSER, 8,
		{ 0x23, 0x43, 0x54, 0x2d, 0x43, 0x4f, 0x44, 0x45 }, // "#CT-CODE"
		0, MinusString, MinusString, "CT-CODE definition file" },

	// FF_CT0_CODE = 32
	{ FF_CT0_CODE, 0, 0, "C0CODE", ".bin", ".szs", ".bin", FFT_VALID, 0, { 0 }, // no magic
		0, MinusString, MinusString, "CT-CODE for main.dol section T2" },

	// FF_CT0_DATA = 33
	{ FF_CT0_DATA, 0, 0, "C0DATA", ".bin", ".szs", ".bin", FFT_VALID, 0, { 0 }, // no magic
		0, MinusString, MinusString, "CT-DATA for main.dol section D8" },

	// FF_CT1_CODE = 34
	{ FF_CT1_CODE, 0, 0, "C1CODE", ".bin", ".szs", ".bin", FFT_VALID, 0, { 0 }, // no magic
		0, MinusString, MinusString, "CT-CODE for strap TEX0 file" },

	// FF_CT1_DATA = 35
	{ FF_CT1_DATA, 0, 0, "C1DATA", ".ctcode", ".szs", ".ctcode",
		FFT_VALID | FFT_CUT | FFT_DECODE | FFT_PATCH, 0, { 0 }, // no magic
		0, MinusString, MinusString, "CT-DATA for strap TEX0 file" },

	// FF_CUP1 = 36
	{ FF_CUP1, 0, 0, "CUP1", ".bin", ".szs", ".bin", FFT_VALID, 0, { 0 }, // no magic
		0, MinusString, MinusString, "CT-DATA section: Cups" },

	// FF_CRS1 = 37
	{ FF_CRS1, 0, 0, "CRS1", ".bin", ".szs", ".bin", FFT_VALID, 0, { 0 }, // no magic
		0, MinusString, MinusString, "CT-DATA section: Tracks" },

	// FF_MOD1 = 38
	{ FF_MOD1, 0, 0, "MOD1", ".bin", ".szs", ".bin", FFT_VALID, 0, { 0 }, // no magic
		0, MinusString, MinusString, "CT-DATA section: main.dol patches" },

	// FF_MOD2 = 39
	{ FF_MOD2, 0, 0, "MOD2", ".bin", ".szs", ".bin", FFT_VALID, 0, { 0 }, // no magic
		0, MinusString, MinusString, "CT-DATA section: StaticR.rel patches" },

	// FF_OVR1 = 40
	{ FF_OVR1, 0, 0, "OVR1", ".bin", ".szs", ".bin", FFT_VALID, 0, { 0 }, // no magic
		0, MinusString, MinusString, "CT-DATA section: Speedometer" },

	// FF_LE_BIN = 41
	{ FF_LE_BIN, 0, 0, "LE-BIN", ".bin", ".szs", ".bin",
		FFT_VALID | FFT_CUT | FFT_DECODE | FFT_PATCH, 0, { 0 }, // no magic
		0, MinusString, MinusString, "LE-CODE binary" },

	// FF_LEX = 42
	{ FF_LEX, FF_LEX, FF_LEX_TXT, "LEX", ".lex", ".szs", ".lex",
		FFT_VALID | FFT_CUT | FFT_DECODE | FFT_ENCODE, 4, { 0x4c, 0x45, 0x2d, 0x58 }, // "LE-X"
		0, MinusString, MinusString, "LECODE extension file" },

	// FF_LEX_TXT = 43
	{ FF_LEX_TXT, FF_LEX, FF_LEX_TXT, "LEX-TXT", ".txt", ".szs", ".txt",
		FFT_VALID | FFT_TEXT | FFT_DECODE | FFT_ENCODE | FFT_PARSER, 4,
		{ 0x23, 0x4c, 0x45, 0x58 }, // "#LEX"
		0, MinusString, MinusString, "Text version of LEX" },

	// FF_LPAR = 44
	{ FF_LPAR, 0, 0, "LPAR", ".txt", ".szs", ".txt",
		FFT_VALID | FFT_TEXT | FFT_DECODE | FFT_ENCODE | FFT_PARSER, 8,
		{ 0x23, 0x4c, 0x45, 0x2d, 0x4c, 0x50, 0x41, 0x52 }, // "#LE-LPAR"
		0, MinusString, MinusString, "Text file with LE-CODE parameters" },

	// FF_LEDEF = 45
	{ FF_LEDEF, 0, 0, "LE-DEF", ".txt", ".szs", ".txt",
		FFT_VALID | FFT_TEXT | FFT_DECODE | FFT_ENCODE | FFT_PARSER, 8,
		{ 0x23, 0x4c, 0x45, 0x2d, 0x44, 0x45, 0x46, 0x31 }, // "#LE-DEF1"
		0, MinusString, MinusString, "LE-CODE definition file" },

	// FF_LEDIS = 46
	{ FF_LEDIS, 0, 0, "LE-DIS", ".txt", ".szs", ".txt",
		FFT_VALID | FFT_TEXT | FFT_DECODE | FFT_ENCODE, 8,
		{ 0x23, 0x4c, 0x45, 0x2d, 0x44, 0x49, 0x53, 0x54 }, // "#LE-DIST"
		0, MinusString, MinusString, "Text file with CT+LE-CODE distribution settings" },

	// FF_LEREF = 47
	{ FF_LEREF, 0, 0, "LE-REF", ".txt", ".szs", ".txt",
		FFT_VALID | FFT_TEXT | FFT_DECODE | FFT_ENCODE, 8,
		{ 0x23, 0x4c, 0x45, 0x2d, 0x52, 0x45, 0x46, 0x31 }, // "#LE-REF1"
		0, MinusString, MinusString, "Text file as track reference" },

	// FF_LESTR = 48
	{ FF_LESTR, 0, 0, "LE-STR", ".txt", ".szs", ".txt",
		FFT_VALID | FFT_TEXT | FFT_DECODE | FFT_ENCODE, 8,
		{ 0x23, 0x4c, 0x45, 0x2d, 0x53, 0x54, 0x52, 0x31 }, // "#LE-STR1"
		0, MinusString, MinusString, "Text file strings for tracks" },

	// FF_SHA1REF = 49
	{ FF_SHA1REF, 0, 0, "SHA1REF", ".txt", ".szs", ".txt", FFT_VALID | FFT_TEXT | FFT_ENCODE, 8,
		{ 0x23, 0x53, 0x48, 0x41, 0x31, 0x52, 0x45, 0x46 }, // "#SHA1REF"
		0, MinusString, MinusString, "Text file with SHA1 of tracks" },

	// FF_SHA1ID = 50
	{ FF_SHA1ID, 0, 0, "SHA1ID", ".txt", ".szs", ".txt", FFT_VALID | FFT_TEXT | FFT_ENCODE, 8,
		{ 0x23, 0x53, 0x48, 0x41, 0x31, 0x49, 0x44, 0x31 }, // "#SHA1ID1"
		0, MinusString, MinusString, "Text file with SHA1 and file_id of tracks" },

	// FF_PREFIX = 51
	{ FF_PREFIX, 0, 0, "PREFIX", ".txt", ".szs", ".txt",
		FFT_VALID | FFT_TEXT | FFT_DECODE | FFT_ENCODE, 8,
		{ 0x23, 0x50, 0x52, 0x45, 0x46, 0x49, 0x58, 0x31 }, // "#PREFIX1"
		0, MinusString, MinusString, "Text file with console/game prefixes and info" },

	// FF_MTCAT = 52
	{ FF_MTCAT, 0, 0, "MTCAT", ".txt", ".szs", ".txt",
		FFT_VALID | FFT_TEXT | FFT_DECODE | FFT_ENCODE, 8,
		{ 0x23, 0x4d, 0x54, 0x43, 0x41, 0x54, 0x30, 0x33 }, // "#MTCAT03"
		0, MinusString, MinusString, "Text file with MKW Track Categories" },

	// FF_CT_SHA1 = 53
	{ FF_CT_SHA1, 0, 0, "CT-SHA1", ".txt", ".szs", ".txt", FFT_VALID | FFT_TEXT, 0,
		{ 0 }, // no magic
		0, filetype_info_unknown, filetype_info_unknown, EmptyString },

	// FF_MDL_TXT = 54
	{ FF_MDL_TXT, FF_MDL, FF_MDL_TXT, "MDLTXT", ".txt", ".szs", ".txt", FFT_VALID | FFT_TEXT, 4,
		{ 0x23, 0x4d, 0x44, 0x4c }, // "#MDL"
		0, filetype_info_not_supported, MinusString, "Text version of MDL" },

	// FF_PAT_TXT = 55
	{ FF_PAT_TXT, FF_PAT, FF_PAT_TXT, "PATTXT", ".txt", ".szs", ".txt",
		FFT_VALID | FFT_TEXT | FFT_DECODE | FFT_ENCODE | FFT_PARSER, 4,
		{ 0x23, 0x50, 0x41, 0x54 }, // "#PAT"
		0, MinusString, MinusString, "Text version of PAT" },

	// FF_TPL = 56
	{ FF_TPL, 0, 0, "TPL", ".tpl", ".szs", ".tpl",
		FFT_VALID | FFT_GRAPHIC | FFT_CUT | FFT_DECODE | FFT_ENCODE, 4,
		{ 0x00, 0x20, 0xaf, 0x30 }, // "\000 ¯0"
		0, MinusString, MinusString, "Image container" },

	// FF_TPLX = 57
	{ FF_TPLX, 0, 0, "TPLx", ".tpl", ".szs", ".tpl",
		FFT_VALID | FFT_GRAPHIC | FFT_CUT | FFT_DECODE | FFT_ENCODE, 4,
		{ 0x00, 0x20, 0xaf, 0x30 }, // "\000 ¯0"
		0, MinusString, MinusString, "Image container with extended file header" },

	// FF_CUPICON = 58
	{ FF_CUPICON, 0, 0, "TPLx", ".tpl", ".szs", ".tpl", FFT_VALID | FFT_GRAPHIC | FFT_ENCODE, 0,
		{ 0 }, // no magic
		0, MinusString, MinusString, "Alias for TPLx.CMPR" },

	// FF_BTI = 59
	{ FF_BTI, 0, 0, "BTI", ".bti", ".szs", ".bti",
		FFT_VALID | FFT_GRAPHIC | FFT_CUT | FFT_DECODE | FFT_ENCODE, 0, { 0 }, // no magic
		0, MinusString, MinusString, "Image container" },

	// FF_BREFT_IMG = 60
	{ FF_BREFT_IMG, 0, 0, "BT-IMG", ".bt-img", ".szs", ".bt-img",
		FFT_VALID | FFT_GRAPHIC | FFT_CUT | FFT_DECODE | FFT_ENCODE, 0, { 0 }, // no magic
		0, MinusString, MinusString, "Raw image of BREFT file" },

	// FF_BMG = 61
	{ FF_BMG, FF_BMG, FF_BMG_TXT, "BMG", ".bmg", ".szs", ".bmg",
		FFT_VALID | FFT_CUT | FFT_DECODE | FFT_ENCODE, 0, { 0 }, // no magic
		0, MinusString, MinusString, "Message file" },

	// FF_BMG_TXT = 62
	{ FF_BMG_TXT, FF_BMG, FF_BMG_TXT, "BMGTXT", ".txt", ".szs", ".txt",
		FFT_VALID | FFT_TEXT | FFT_DECODE | FFT_ENCODE, 0, { 0 }, // no magic
		0, MinusString, MinusString, "Text version of BMG" },

	// FF_KCL = 63
	{ FF_KCL, FF_KCL, FF_KCL_TXT, "KCL", ".kcl", ".szs", ".kcl",
		FFT_VALID | FFT_CUT | FFT_DECODE | FFT_ENCODE | FFT_PATCH, 0, { 0 }, // no magic
		0, MinusString, MinusString, "Collision file" },

	// FF_KCL_TXT = 64
	{ FF_KCL_TXT, FF_KCL, FF_KCL_TXT, "KCLTXT", ".obj", ".szs", ".obj",
		FFT_VALID | FFT_TEXT | FFT_DECODE | FFT_ENCODE | FFT_PARSER, 4,
		{ 0x23, 0x4b, 0x43, 0x4c }, // "#KCL"
		0, MinusString, MinusString, "Wavefront OBJ by WSZST" },

	// FF_WAV_OBJ = 65
	{ FF_WAV_OBJ, FF_KCL, FF_WAV_OBJ, "WAVOBJ", ".obj", ".szs", ".obj",
		FFT_VALID | FFT_TEXT | FFT_DECODE | FFT_ENCODE | FFT_PARSER, 0, { 0 }, // no magic
		0, MinusString, MinusString, "Wavefront OBJ" },

	// FF_SKP_OBJ = 66
	{ FF_SKP_OBJ, FF_KCL, FF_SKP_OBJ, "SKPOBJ", ".obj", ".szs", ".obj",
		FFT_VALID | FFT_TEXT | FFT_DECODE | FFT_ENCODE | FFT_PARSER, 0, { 0 }, // no magic
		0, MinusString, MinusString, "Wavefront OBJ by Sketchup" },

	// FF_KMP = 67
	{ FF_KMP, FF_KMP, FF_KMP_TXT, "KMP", ".kmp", ".szs", ".kmp",
		FFT_VALID | FFT_CUT | FFT_DECODE | FFT_ENCODE, 4, { 0x52, 0x4b, 0x4d, 0x44 }, // "RKMD"
		0, MinusString, MinusString, "Track information file" },

	// FF_KMP_TXT = 68
	{ FF_KMP_TXT, FF_KMP, FF_KMP_TXT, "KMPTXT", ".txt", ".szs", ".txt",
		FFT_VALID | FFT_TEXT | FFT_DECODE | FFT_ENCODE | FFT_PARSER, 4,
		{ 0x23, 0x4b, 0x4d, 0x50 }, // "#KMP"
		0, MinusString, MinusString, "Text version of KMP" },

	// FF_ITEMSLT = 69
	{ FF_ITEMSLT, FF_ITEMSLT, FF_ITEMSLT_TXT, "ITEMSLT", ".bin", ".szs", ".slt", FFT_VALID, 0,
		{ 0 }, // no magic
		0, filetype_info_unknown, filetype_info_unknown, EmptyString },

	// FF_ITEMSLT_TXT = 70
	{ FF_ITEMSLT_TXT, FF_ITEMSLT, FF_ITEMSLT_TXT, "ITEMSLTTXT", ".txt", ".szs", ".txt",
		FFT_VALID | FFT_TEXT, 0, { 0 }, // no magic
		0, filetype_info_unknown, filetype_info_unknown, EmptyString },

	// FF_KMG = 71
	{ FF_KMG, FF_KMG, FF_KMG_TXT, "KMG", ".kmg", ".szs", ".kmg",
		FFT_VALID | FFT_DECODE | FFT_ENCODE, 4, { 0x52, 0x4b, 0x4d, 0x47 }, // "RKMG"
		0, filetype_info_unknown, filetype_info_unknown, EmptyString },

	// FF_KMG_TXT = 72
	{ FF_KMG_TXT, FF_KMG, FF_KMG_TXT, "KMGTXT", ".txt", ".szs", ".txt",
		FFT_VALID | FFT_TEXT | FFT_DECODE | FFT_ENCODE | FFT_PARSER, 4,
		{ 0x23, 0x4b, 0x4d, 0x47 }, // "#KMG"
		0, filetype_info_unknown, filetype_info_unknown, EmptyString },

	// FF_KRM = 73
	{ FF_KRM, FF_KRM, FF_KRM_TXT, "KRM", ".krm", ".szs", ".krm", FFT_VALID, 4,
		{ 0x52, 0x4b, 0x52, 0x4d }, // "RKRM"
		0, filetype_info_unknown, filetype_info_unknown, EmptyString },

	// FF_KRM_TXT = 74
	{ FF_KRM_TXT, FF_KRM, FF_KRM_TXT, "KRMTXT", ".txt", ".szs", ".txt", FFT_VALID | FFT_TEXT, 4,
		{ 0x23, 0x4b, 0x52, 0x4d }, // "#KRM"
		0, filetype_info_unknown, filetype_info_unknown, EmptyString },

	// FF_KRT = 75
	{ FF_KRT, FF_KRT, FF_KRT_TXT, "KRT", ".krt", ".szs", ".krt", FFT_VALID, 4,
		{ 0x52, 0x4b, 0x47, 0x54 }, // "RKGT"
		0, filetype_info_unknown, filetype_info_unknown, EmptyString },

	// FF_KRT_TXT = 76
	{ FF_KRT_TXT, FF_KRT, FF_KRT_TXT, "KRTTXT", ".txt", ".szs", ".txt", FFT_VALID | FFT_TEXT, 4,
		{ 0x23, 0x4b, 0x52, 0x54 }, // "#KRT"
		0, filetype_info_unknown, filetype_info_unknown, EmptyString },

	// FF_OBJFLOW = 77
	{ FF_OBJFLOW, FF_OBJFLOW, FF_OBJFLOW_TXT, "OBFLOW", ".bin", ".szs", ".bin",
		FFT_VALID | FFT_DECODE | FFT_ENCODE, 0, { 0 }, // no magic
		0, filetype_info_unknown, filetype_info_unknown, EmptyString },

	// FF_OBJFLOW_TXT = 78
	{ FF_OBJFLOW_TXT, FF_OBJFLOW, FF_OBJFLOW_TXT, "OF-TXT", ".txt", ".szs", ".txt",
		FFT_VALID | FFT_TEXT | FFT_DECODE | FFT_ENCODE | FFT_PARSER, 8,
		{ 0x23, 0x4f, 0x42, 0x4a, 0x46, 0x4c, 0x4f, 0x57 }, // "#OBJFLOW"
		0, filetype_info_unknown, filetype_info_unknown, EmptyString },

	// FF_GH_ITEM = 79
	{ FF_GH_ITEM, FF_GH_ITEM, FF_GH_ITEM_TXT, "GHITEM", ".bin", ".szs", ".bin",
		FFT_VALID | FFT_DECODE | FFT_ENCODE, 0, { 0 }, // no magic
		0, filetype_info_unknown, filetype_info_unknown, EmptyString },

	// FF_GH_ITEM_TXT = 80
	{ FF_GH_ITEM_TXT, FF_GH_ITEM, FF_GH_ITEM_TXT, "GI-TXT", ".txt", ".szs", ".txt",
		FFT_VALID | FFT_TEXT | FFT_DECODE | FFT_ENCODE | FFT_PARSER, 8,
		{ 0x23, 0x47, 0x48, 0x2d, 0x49, 0x54, 0x45, 0x4d }, // "#GH-ITEM"
		0, filetype_info_unknown, filetype_info_unknown, EmptyString },

	// FF_GH_IOBJ = 81
	{ FF_GH_IOBJ, FF_GH_IOBJ, FF_GH_IOBJ_TXT, "GHIOBJ", ".bin", ".szs", ".bin",
		FFT_VALID | FFT_DECODE | FFT_ENCODE, 0, { 0 }, // no magic
		0, filetype_info_unknown, filetype_info_unknown, EmptyString },

	// FF_GH_IOBJ_TXT = 82
	{ FF_GH_IOBJ_TXT, FF_GH_IOBJ, FF_GH_IOBJ_TXT, "GIOTXT", ".txt", ".szs", ".txt",
		FFT_VALID | FFT_TEXT | FFT_DECODE | FFT_ENCODE | FFT_PARSER, 8,
		{ 0x23, 0x47, 0x48, 0x2d, 0x49, 0x4f, 0x42, 0x4a }, // "#GH-IOBJ"
		0, filetype_info_unknown, filetype_info_unknown, EmptyString },

	// FF_GH_KART = 83
	{ FF_GH_KART, FF_GH_KART, FF_GH_KART_TXT, "GHKART", ".bin", ".szs", ".bin",
		FFT_VALID | FFT_DECODE | FFT_ENCODE, 0, { 0 }, // no magic
		0, filetype_info_unknown, filetype_info_unknown, EmptyString },

	// FF_GH_KART_TXT = 84
	{ FF_GH_KART_TXT, FF_GH_KART, FF_GH_KART_TXT, "GK-TXT", ".txt", ".szs", ".txt",
		FFT_VALID | FFT_TEXT | FFT_DECODE | FFT_ENCODE | FFT_PARSER, 8,
		{ 0x23, 0x47, 0x48, 0x2d, 0x4b, 0x41, 0x52, 0x54 }, // "#GH-KART"
		0, filetype_info_unknown, filetype_info_unknown, EmptyString },

	// FF_GH_KOBJ = 85
	{ FF_GH_KOBJ, FF_GH_KOBJ, FF_GH_KOBJ_TXT, "GHKOBJ", ".bin", ".szs", ".bin",
		FFT_VALID | FFT_DECODE | FFT_ENCODE, 0, { 0 }, // no magic
		0, filetype_info_unknown, filetype_info_unknown, EmptyString },

	// FF_GH_KOBJ_TXT = 86
	{ FF_GH_KOBJ_TXT, FF_GH_KOBJ, FF_GH_KOBJ_TXT, "GKOTXT", ".txt", ".szs", ".txt",
		FFT_VALID | FFT_TEXT | FFT_DECODE | FFT_ENCODE | FFT_PARSER, 8,
		{ 0x23, 0x47, 0x48, 0x2d, 0x4b, 0x4f, 0x42, 0x4a }, // "#GH-KOBJ"
		0, filetype_info_unknown, filetype_info_unknown, EmptyString },

	// FF_DRIVER = 87
	{ FF_DRIVER, 0, 0, "DRV", ".bin", ".szs", ".bin", FFT_VALID, 0, { 0 }, // no magic
		0, filetype_info_unknown, filetype_info_unknown, EmptyString },

	// FF_VEHICLE = 88
	{ FF_VEHICLE, 0, 0, "VEH", ".bin", ".szs", ".bin", FFT_VALID, 0, { 0 }, // no magic
		0, filetype_info_unknown, filetype_info_unknown, EmptyString },

	// FF_BRASD = 89
	{ FF_BRASD, 0, 0, "BRASD", ".brasd", ".szs", ".brasd", FFT_VALID, 4,
		{ 0x52, 0x41, 0x53, 0x44 }, // "RASD"
		0, MinusString, MinusString, filetype_info_unknown },

	// FF_RKG = 90
	{ FF_RKG, 0, 0, "RKG", ".rkg", ".szs", ".rkg", FFT_VALID, 4,
		{ 0x52, 0x4b, 0x47, 0x44 }, // "RKGD"
		0, filetype_info_unknown, filetype_info_unknown, EmptyString },

	// FF_RKCO = 91
	{ FF_RKCO, 0, 0, "RKCO", ".rkco", ".szs", ".rkco", FFT_VALID, 4,
		{ 0x52, 0x4b, 0x43, 0x4f }, // "RKCO"
		0, filetype_info_unknown, filetype_info_unknown, EmptyString },

	// FF_STATICR = 92
	{ FF_STATICR, 0, 0, "STATICR", ".rel", ".szs", ".rel", FFT_VALID | FFT_PATCH, 0,
		{ 0 }, // no magic
		0, MinusString, MinusString, "A 'StaticR.rel' file" },

	// FF_DOL = 93
	{ FF_DOL, 0, 0, "DOL", ".dol", ".szs", ".dol", FFT_VALID | FFT_EXTRACT | FFT_PATCH, 0,
		{ 0 }, // no magic
		0, MinusString, MinusString, "An executable DOL file" },

	// FF_GCT = 94
	{ FF_GCT, 0, 0, "GCT", ".gct", ".szs", ".gct", FFT_VALID, 4,
		{ 0x00, 0xd0, 0xc0, 0xde }, // "\000ÐÀÞ"
		0, MinusString, MinusString, "Gecko Cheat Code, binary" },

	// FF_GCT_TXT = 95
	{ FF_GCT_TXT, 0, 0, "GCT-TXT", ".gct", ".szs", ".gct", FFT_VALID, 4,
		{ 0x23, 0x47, 0x43, 0x54 }, // "#GCT"
		0, MinusString, MinusString, "Gecko Cheat Code, text" },

	// FF_GCH = 96
	{ FF_GCH, 0, 0, "GCH", ".gch", ".szs", ".gch", FFT_VALID, 0, { 0 }, // no magic
		0, MinusString, MinusString, "Gecko Cheat Handler + coded" },

	// FF_WCH = 97
	{ FF_WCH, 0, 0, "WCH", ".wch", ".szs", ".wch", FFT_VALID, 0, { 0 }, // no magic
		0, MinusString, MinusString, "Wiimms Cheat Handler + codes" },

	// FF_WPF = 98
	{ FF_WPF, 0, 0, "WPF", ".wpf", ".szs", ".wpf", FFT_VALID, 4,
		{ 0x57, 0x50, 0x46, 0x01 }, // "WPF\001"
		0, MinusString, MinusString, "Wiimms Patch File" },

	// FF_XPF = 99
	{ FF_XPF, 0, 0, "XPF", ".xpf", ".szs", ".xpf", FFT_VALID, 4,
		{ 0x58, 0x50, 0x46, 0x01 }, // "XPF\001"
		0, MinusString, MinusString, "Extended Patch File" },

	// FF_DISTRIB = 100
	{ FF_DISTRIB, 0, 0, "DISTRIB", ".txt", ".szs", ".txt", FFT_VALID | FFT_TEXT, 8,
		{ 0x23, 0x44, 0x49, 0x53, 0x54, 0x52, 0x49, 0x42 }, // "#DISTRIB"
		0, filetype_info_unknown, filetype_info_unknown, EmptyString },

	// FF_PNG = 101
	{ FF_PNG, 0, 0, "PNG", ".png", ".png", ".png",
		FFT_VALID | FFT_GRAPHIC | FFT_EXTERNAL | FFT_DECODE | FFT_ENCODE, 8,
		{ 0x89, 0x50, 0x4e, 0x47, 0x0d, 0x0a, 0x1a, 0x0a }, // "PNG\r\n\032\n"
		0, MinusString, MinusString, "A public image format" },

	// FF_PORTDB = 102
	{ FF_PORTDB, 0, 0, "PORTDB", ".bin", ".szs", ".bin", FFT_VALID | FFT_EXTERNAL, 0,
		{ 0 }, // no magic
		0, filetype_info_unknown, filetype_info_unknown, EmptyString },

	// FF_TXT = 103
	{ FF_TXT, 0, 0, "TXT", ".txt", ".szs", ".txt", FFT_VALID | FFT_TEXT | FFT_EXTERNAL, 0,
		{ 0 }, // no magic
		0, filetype_info_unknown, filetype_info_unknown, EmptyString },

	// FF_SCRIPT = 104
	{ FF_SCRIPT, 0, 0, "SCRIPT", ".script", ".szs", ".script", FFT_VALID | FFT_TEXT | FFT_EXTERNAL,
		0, { 0 }, // no magic
		0, filetype_info_unknown, filetype_info_unknown, EmptyString },

	// FF_JSON = 105
	{ FF_JSON, 0, 0, "JSON", ".json", ".szs", ".json", FFT_VALID | FFT_TEXT | FFT_EXTERNAL, 0,
		{ 0 }, // no magic
		0, filetype_info_unknown, filetype_info_unknown, EmptyString },

	// FF_SH = 106
	{ FF_SH, 0, 0, "SH", ".sh", ".szs", ".sh", FFT_VALID | FFT_TEXT | FFT_EXTERNAL, 0,
		{ 0 }, // no magic
		0, filetype_info_unknown, filetype_info_unknown, EmptyString },

	// FF_BASH = 107
	{ FF_BASH, 0, 0, "BASH", ".sh", ".szs", ".sh", FFT_VALID | FFT_TEXT | FFT_EXTERNAL, 0,
		{ 0 }, // no magic
		0, filetype_info_unknown, filetype_info_unknown, EmptyString },

	// FF_PHP = 108
	{ FF_PHP, 0, 0, "PHP", ".php", ".szs", ".php", FFT_VALID | FFT_TEXT | FFT_EXTERNAL, 0,
		{ 0 }, // no magic
		0, filetype_info_unknown, filetype_info_unknown, EmptyString },

	// FF_MAKEDOC = 109
	{ FF_MAKEDOC, 0, 0, "MAKEDOC", ".md", ".szs", ".md", FFT_VALID | FFT_TEXT | FFT_EXTERNAL, 0,
		{ 0 }, // no magic
		0, filetype_info_unknown, filetype_info_unknown, EmptyString },

	// FF_DIRECTORY = 110
	{ FF_DIRECTORY, 0, 0, "DIR", ".d", ".d", ".d", FFT_EXTERNAL, 0, { 0 }, // no magic
		0, "transparent", "transparent", "Directory of filesystem" },

	// FF_PLT0 = 111 (NDS/Wii palette file)
	{ FF_PLT0, 0, 0, "PLT0", ".plt0", ".szs", ".plt0", FFT_VALID | FFT_GRAPHIC, 4,
		{ 0x50, 0x4c, 0x54, 0x30 }, // "PLT0"
		0, MinusString, MinusString, "NDS/Wii palette file" },

	// FF_BRLYT = 112 (Wii layout binary)
	{ FF_BRLYT, 0, 0, "BRLYT", ".brlyt", ".szs", ".brlyt", FFT_VALID | FFT_DECODE, 4,
		{ 0x52, 0x4c, 0x59, 0x54 }, // "RLYT"
		0, MinusString, MinusString, "Wii layout binary (BRLYT)" },

	// FF_BRLAN = 113 (Wii layout animation)
	{ FF_BRLAN, 0, 0, "BRLAN", ".brlan", ".szs", ".brlan", FFT_VALID | FFT_DECODE, 4,
		{ 0x52, 0x4c, 0x41, 0x4e }, // "RLAN"
		0, MinusString, MinusString, "Wii layout animation (BRLAN)" },

	// FF_BFLYT = 114 (Wii U/Switch layout binary)
	{ FF_BFLYT, 0, FF_BFLYT_TXT, "BFLYT", ".bflyt", ".szs", ".bflyt", FFT_VALID | FFT_DECODE, 4,
		{ 0x46, 0x4c, 0x59, 0x54 }, // "FLYT"
		0, MinusString, MinusString, "Wii U/Switch layout binary (BFLYT)" },

	// FF_BCLYT = 115 (3DS layout binary)
	{ FF_BCLYT, 0, FF_BCLYT_TXT, "BCLYT", ".bclyt", ".szs", ".bclyt", FFT_VALID | FFT_DECODE, 4,
		{ 0x43, 0x4c, 0x59, 0x54 }, // "CLYT"
		0, MinusString, MinusString, "3DS layout binary (BCLYT)" },

	// FF_BFLYT_TXT = 116 (Wii U/Switch layout text)
	{ FF_BFLYT_TXT, FF_BFLYT, FF_BFLYT_TXT, "BFLYTTXT", ".tflyt", ".tflyt", ".tflyt",
		FFT_VALID | FFT_TEXT | FFT_DECODE | FFT_ENCODE | FFT_PARSER, 4,
		{ 0x23, 0x46, 0x4c, 0x59 }, // "#FLY"
		0, MinusString, MinusString, "Text version of BFLYT" },

	// FF_BCLYT_TXT = 117 (3DS layout text)
	{ FF_BCLYT_TXT, FF_BCLYT, FF_BCLYT_TXT, "BCLYTTXT", ".ctlyt", ".ctlyt", ".ctlyt",
		FFT_VALID | FFT_TEXT | FFT_DECODE | FFT_ENCODE | FFT_PARSER, 4,
		{ 0x23, 0x43, 0x4c, 0x59 }, // "#CLY"
		0, MinusString, MinusString, "Text version of BCLYT" },

	// FF_BNTX = 118 (Switch texture container -- detection only, not decoded)
	{ FF_BNTX, 0, 0, "BNTX", ".bntx", ".szs", ".bntx", FFT_VALID, 4,
		{ 0x42, 0x4e, 0x54, 0x58 }, // "BNTX"
		0, MinusString, MinusString, "Switch texture container (detected, not decoded)" },

	// FF_GFA = 119 (Good-Feel archive)
	{ FF_GFA, 0, 0, "GFA", ".gfa", ".gfa", ".gfa", FFT_VALID | FFT_ARCHIVE | FFT_EXTRACT, 4,
		{ 0x47, 0x46, 0x41, 0x43 }, // "GFAC"
		0, MinusString, MinusString, "Good-Feel archive (GFAC)" },

	// FF_BCH = 120 (3DS CTR H3D container)
	{ FF_BCH, 0, 0, "BCH", ".bch", ".bch", ".bch", FFT_VALID, 4,
		{ 0x42, 0x43, 0x48, 0x00 }, // "BCH\0"
		0, MinusString, MinusString, "3DS CTR H3D container (BCH)" },

	// FF_BCRES = 121 (3DS CGFX/BCRES container)
	{ FF_BCRES, 0, 0, "BCRES", ".bcres", ".bcres", ".bcres", FFT_VALID, 4,
		{ 0x43, 0x47, 0x46, 0x58 }, // "CGFX"
		0, MinusString, MinusString, "3DS CGFX/BCRES container" },

	// FF_AJPG = 122 (Nintendo AJPG/ODH image)
	{ FF_AJPG, 0, 0, "AJPG", ".ajpg", ".ajpg", ".ajpg",
		FFT_VALID | FFT_GRAPHIC | FFT_DECODE | FFT_ENCODE, 4, { 0x41, 0x4A, 0x50, 0x47 }, // "AJPG"
		0, MinusString, MinusString, "Nintendo AJPG/ODH image" },

	// FF_RST = 123 (Monster Games archive 0TSR)
	{ FF_RST, 0, 0, "RST", ".car", ".car", ".car",
		FFT_VALID | FFT_ARCHIVE | FFT_CREATE | FFT_EXTRACT, 4, { 0x30, 0x54, 0x53, 0x52 }, // "0TSR"
		0, MinusString, MinusString, "Monster Games archive (0TSR)" },

	// FF_RST_TOC = 124 (Monster Games TOC)
	{ FF_RST_TOC, 0, 0, "RST-TOC", ".toc", ".toc", ".toc", FFT_VALID | FFT_ARCHIVE, 8,
		{ 0x30, 0x53, 0x45, 0x52, 0x43, 0x4f, 0x54, 0x45 }, // "0SERCOTE"
		0, MinusString, MinusString, "Monster Games TOC (0SERCOTE)" },

	// FF_THP = 125 (Nintendo GameCube/Wii THP video)
	{ FF_THP, 0, 0, "THP", ".thp", ".thp", ".thp",
		FFT_VALID | FFT_GRAPHIC | FFT_DECODE | FFT_EXTRACT, 4,
		{ 0x54, 0x48, 0x50, 0x00 }, // "THP\0"
		0, MinusString, MinusString, "Nintendo GameCube/Wii THP video" },

	// FF_MSBT = 126 (Message Studio Binary Text)
	{ FF_MSBT, 0, FF_MSBT_TXT, "MSBT", ".msbt", ".msbt", ".msbt",
		FFT_VALID | FFT_DECODE | FFT_ENCODE, 8,
		{ 0x4d, 0x73, 0x67, 0x53, 0x74, 0x64, 0x42, 0x6e }, // "MsgStdBn"
		0, MinusString, MinusString, "Nintendo Message Studio Binary Text (MSBT)" },

	// FF_MSBP = 127 (Message Studio Binary Project)
	{ FF_MSBP, 0, FF_MSBP_TXT, "MSBP", ".msbp", ".msbp", ".msbp",
		FFT_VALID | FFT_DECODE | FFT_ENCODE, 8,
		{ 0x4d, 0x73, 0x67, 0x50, 0x72, 0x6a, 0x42, 0x6e }, // "MsgPrjBn"
		0, MinusString, MinusString, "Nintendo Message Studio Binary Project (MSBP)" },

	// FF_MSBF = 128 (Message Studio Binary Flow)
	{ FF_MSBF, 0, FF_MSBF_TXT, "MSBF", ".msbf", ".msbf", ".msbf",
		FFT_VALID | FFT_DECODE | FFT_ENCODE, 8,
		{ 0x4d, 0x73, 0x67, 0x46, 0x6c, 0x77, 0x42, 0x6e }, // "MsgFlwBn"
		0, MinusString, MinusString, "Nintendo Message Studio Binary Flowchart (MSBF)" },

	// FF_MSBT_TXT = 129 (MSBT text representation)
	{ FF_MSBT_TXT, FF_MSBT, FF_MSBT_TXT, "MSBTTXT", ".tmsbt", ".tmsbt", ".tmsbt",
		FFT_VALID | FFT_TEXT | FFT_DECODE | FFT_ENCODE | FFT_PARSER, 8,
		{ 0x23, 0x20, 0x4d, 0x53, 0x42, 0x54, 0x3a, 0x20 }, // "# MSBT: "
		0, MinusString, MinusString, "MSBT text representation" },

	// FF_MSBP_TXT = 130 (MSBP text representation)
	{ FF_MSBP_TXT, FF_MSBP, FF_MSBP_TXT, "MSBPTXT", ".tmsbp", ".tmsbp", ".tmsbp",
		FFT_VALID | FFT_TEXT | FFT_DECODE | FFT_ENCODE | FFT_PARSER, 8,
		{ 0x23, 0x20, 0x4d, 0x53, 0x42, 0x50, 0x3a, 0x20 }, // "# MSBP: "
		0, MinusString, MinusString, "MSBP text representation" },

	// FF_MSBF_TXT = 131 (MSBF text representation)
	{ FF_MSBF_TXT, FF_MSBF, FF_MSBF_TXT, "MSBFTXT", ".tmsbf", ".tmsbf", ".tmsbf",
		FFT_VALID | FFT_TEXT | FFT_DECODE | FFT_ENCODE | FFT_PARSER, 8,
		{ 0x23, 0x20, 0x4d, 0x53, 0x42, 0x46, 0x3a, 0x20 }, // "# MSBF: "
		0, MinusString, MinusString, "MSBF text representation" },

	// FF_SDAT = 132 (Nintendo DS Sound Archive)
	{ FF_SDAT, 0, 0, "SDAT", ".sdat", ".sdat", ".sdat",
		FFT_VALID | FFT_ARCHIVE | FFT_EXTRACT | FFT_CREATE, 4, { 0x53, 0x44, 0x41, 0x54 }, // "SDAT"
		0, MinusString, MinusString, "Nintendo DS Sound Archive (SDAT)" },

	// FF_BCSAR = 133 (Nintendo 3DS Sound Archive)
	{ FF_BCSAR, 0, 0, "BCSAR", ".bcsar", ".bcsar", ".bcsar",
		FFT_VALID | FFT_ARCHIVE | FFT_EXTRACT | FFT_CREATE, 4, { 0x43, 0x53, 0x41, 0x52 }, // "CSAR"
		0, MinusString, MinusString, "Nintendo 3DS Sound Archive (BCSAR)" },

	// FF_BFSAR = 134 (Nintendo Wii U / Switch Sound Archive)
	{ FF_BFSAR, 0, 0, "BFSAR", ".bfsar", ".bfsar", ".bfsar",
		FFT_VALID | FFT_ARCHIVE | FFT_EXTRACT | FFT_CREATE, 4, { 0x46, 0x53, 0x41, 0x52 }, // "FSAR"
		0, MinusString, MinusString, "Nintendo Wii U / Switch Sound Archive (BFSAR)" },

	// FF_BCWAR = 135 (Nintendo 3DS Sound Wave Archive)
	{ FF_BCWAR, 0, 0, "BCWAR", ".bcwar", ".bcwar", ".bcwar",
		FFT_VALID | FFT_ARCHIVE | FFT_EXTRACT | FFT_CREATE, 4, { 0x43, 0x57, 0x41, 0x52 }, // "CWAR"
		0, MinusString, MinusString, "Nintendo 3DS Sound Wave Archive (BCWAR)" },

	// FF_BFWAR = 136 (Nintendo Wii U / Switch Sound Wave Archive)
	{ FF_BFWAR, 0, 0, "BFWAR", ".bfwar", ".bfwar", ".bfwar",
		FFT_VALID | FFT_ARCHIVE | FFT_EXTRACT | FFT_CREATE, 4, { 0x46, 0x57, 0x41, 0x52 }, // "FWAR"
		0, MinusString, MinusString, "Nintendo Wii U / Switch Sound Wave Archive (BFWAR)" },

	// FF_BCGRP = 137 (Nintendo 3DS Sound Group)
	{ FF_BCGRP, 0, 0, "BCGRP", ".bcgrp", ".bcgrp", ".bcgrp",
		FFT_VALID | FFT_ARCHIVE | FFT_EXTRACT | FFT_CREATE, 4, { 0x43, 0x47, 0x52, 0x50 }, // "CGRP"
		0, MinusString, MinusString, "Nintendo 3DS Sound Group (BCGRP)" },

	// FF_BFGRP = 138 (Nintendo Wii U / Switch Sound Group)
	{ FF_BFGRP, 0, 0, "BFGRP", ".bfgrp", ".bfgrp", ".bfgrp",
		FFT_VALID | FFT_ARCHIVE | FFT_EXTRACT | FFT_CREATE, 4, { 0x46, 0x47, 0x52, 0x50 }, // "FGRP"
		0, MinusString, MinusString, "Nintendo Wii U / Switch Sound Group (BFGRP)" },

	// FF_GTX = 139 (Wii U GX2 texture/shader container -- detection + decode)
	{ FF_GTX, 0, 0, "GTX", ".gtx", ".gtx", ".gtx", FFT_VALID, 4,
		{ 0x47, 0x66, 0x78, 0x32 }, // "Gfx2"
		0, MinusString, MinusString, "Wii U GX2 texture/shader container (Gfx2/GTX/GSH)" },

	// FF_RSEQ = 140 (Nintendo Wii Revolution Sequence)
	{ FF_RSEQ, FF_RSEQ, FF_SEQ_TXT, "RSEQ", ".rseq", ".rseq", ".rseq",
		FFT_VALID | FFT_DECODE | FFT_ENCODE, 4, { 0x52, 0x53, 0x45, 0x51 }, // "RSEQ"
		0, MinusString, MinusString, "Nintendo Wii Revolution Sequence (.rseq / .brseq)" },

	// FF_CSEQ = 141 (Nintendo 3DS CTR Sequence)
	{ FF_CSEQ, FF_CSEQ, FF_SEQ_TXT, "CSEQ", ".cseq", ".cseq", ".cseq",
		FFT_VALID | FFT_DECODE | FFT_ENCODE, 4, { 0x43, 0x53, 0x45, 0x51 }, // "CSEQ"
		0, MinusString, MinusString, "Nintendo 3DS CTR Sequence (.cseq / .bcseq)" },

	// FF_FSEQ = 142 (Nintendo Wii U / Switch Format Sequence)
	{ FF_FSEQ, FF_FSEQ, FF_SEQ_TXT, "FSEQ", ".fseq", ".fseq", ".fseq",
		FFT_VALID | FFT_DECODE | FFT_ENCODE, 4, { 0x46, 0x53, 0x45, 0x51 }, // "FSEQ"
		0, MinusString, MinusString, "Nintendo Wii U / Switch Format Sequence (.fseq / .bfseq)" },

	// FF_SSEQ = 143 (Nintendo DS Nitro Sequence)
	{ FF_SSEQ, FF_SSEQ, FF_SEQ_TXT, "SSEQ", ".sseq", ".sseq", ".sseq",
		FFT_VALID | FFT_DECODE | FFT_ENCODE, 4, { 0x53, 0x53, 0x45, 0x51 }, // "SSEQ"
		0, MinusString, MinusString, "Nintendo DS Nitro Sequence (.sseq)" },

	// FF_SEQ_TXT = 144 (Nintendo Sequence MML text representation)
	{ FF_SEQ_TXT, FF_RSEQ, FF_SEQ_TXT, "MML", ".txt", ".txt", ".txt", FFT_VALID | FFT_ENCODE, 0,
		{ 0 }, 0, MinusString, MinusString, "Nintendo Sequence MML text representation" },

	// FF_MIDI = 145 (Standard MIDI File)
	{ FF_MIDI, FF_MIDI, FF_SEQ_TXT, "MIDI", ".mid", ".mid", ".mid",
		FFT_VALID | FFT_DECODE | FFT_ENCODE, 4, { 0x4D, 0x54, 0x68, 0x64 }, // "MThd"
		0, MinusString, MinusString, "Standard MIDI File (.mid)" },

	// FF_FZIP = 146 (Game & Wario FZIP compression)
	{ FF_FZIP, 0, 0, "FZIP", ".fzip", ".fzip", ".fzip", FFT_VALID | FFT_COMPRESS | FFT_TRACK, 4,
		{ 0x46, 0x5a, 0x49, 0x50 }, // "FZIP"
		0, MinusString, MinusString, "Game & Wario FZIP compression" },

	// FF_GVR = 147 (Sega GameCube/Wii texture)
	{ FF_GVR, 0, 0, "GVR", ".gvr", ".gvr", ".gvr", FFT_VALID | FFT_GRAPHIC | FFT_DECODE, 4,
		{ 0x47, 0x43, 0x49, 0x58 }, // "GCIX"
		0, MinusString, MinusString, "Sega GameCube/Wii texture (GCIX/GVRT)" },

	// FF_SMDH = 148 (3DS icon/title metadata)
	{ FF_SMDH, 0, 0, "SMDH", ".smdh", ".smdh", ".smdh",
		FFT_VALID | FFT_GRAPHIC | FFT_DECODE | FFT_ENCODE, 4, { 0x53, 0x4d, 0x44, 0x48 }, // "SMDH"
		0, MinusString, MinusString, "3DS application icon/title metadata (SMDH)" },

	// FF_SARC = 149 (Nintendo SARC archive)
	{ FF_SARC, 0, 0, "SARC", ".sarc", ".szs", ".sarc",
		FFT_VALID | FFT_ARCHIVE | FFT_EXTRACT | FFT_CREATE, 4, { 0x53, 0x41, 0x52, 0x43 }, // "SARC"
		0, MinusString, MinusString, "Nintendo SARC archive (.sarc)" },

	// FF_BFMA = 150 (Nintendo Wii U manual archive)
	{ FF_BFMA, 0, 0, "BFMA", ".bfma", ".bfma", ".bfma",
		FFT_VALID | FFT_ARCHIVE | FFT_EXTRACT | FFT_CREATE, 4, { 0x53, 0x41, 0x52, 0x43 }, // "SARC"
		0, MinusString, MinusString, "Nintendo Wii U manual archive (.bfma)" },

	// FF_ZLIB = 151 (Zlib deflate compression)
	{ FF_ZLIB, 0, 0, "ZLIB", ".zlib", ".zlib", ".zlib", FFT_VALID | FFT_COMPRESS | FFT_TRACK, 0,
		{ 0 }, 0, MinusString, MinusString, "Zlib deflate compression (.zlib)" },

	// FF_CHR_TXT = 152 (text version of CHR)
	{ FF_CHR_TXT, FF_CHR, FF_CHR_TXT, "CHRTXT", ".txt", ".szs", ".txt",
		FFT_VALID | FFT_TEXT | FFT_DECODE | FFT_ENCODE | FFT_PARSER, 4,
		{ 0x23, 0x43, 0x48, 0x52 }, // "#CHR"
		0, MinusString, MinusString, "Text version of CHR" },

	// FF_SRT_TXT = 153 (text version of SRT)
	{ FF_SRT_TXT, FF_SRT, FF_SRT_TXT, "SRTTXT", ".txt", ".szs", ".txt",
		FFT_VALID | FFT_TEXT | FFT_DECODE | FFT_ENCODE | FFT_PARSER, 4,
		{ 0x23, 0x53, 0x52, 0x54 }, // "#SRT"
		0, MinusString, MinusString, "Text version of SRT" },

	// FF_VIS = 154 (NW4R node visibility animation)
	{ FF_VIS, FF_VIS, FF_VIS_TXT, "VIS", ".vis", ".szs", ".vis0",
		FFT_VALID | FFT_BRSUB | FFT_BRSUB2 | FFT_CUT | FFT_DECODE | FFT_ENCODE, 4,
		{ 0x56, 0x49, 0x53, 0x30 }, // "VIS0"
		"AnmVis(NW4R)", "4,(*)", "3,4", "Node visibility animations" },

	// FF_VIS_TXT = 155 (text version of VIS)
	{ FF_VIS_TXT, FF_VIS, FF_VIS_TXT, "VISTXT", ".txt", ".szs", ".txt",
		FFT_VALID | FFT_TEXT | FFT_DECODE | FFT_ENCODE | FFT_PARSER, 4,
		{ 0x23, 0x56, 0x49, 0x53 }, // "#VIS"
		0, MinusString, MinusString, "Text version of VIS" },

	// FF_CLR_TXT = 156 (text version of CLR)
	{ FF_CLR_TXT, FF_CLR, FF_CLR_TXT, "CLRTXT", ".txt", ".szs", ".txt",
		FFT_VALID | FFT_TEXT | FFT_DECODE | FFT_ENCODE | FFT_PARSER, 4,
		{ 0x23, 0x43, 0x4c, 0x52 }, // "#CLR"
		0, MinusString, MinusString, "Text version of CLR" },

	// FF_SHP_TXT = 157 (text version of SHP)
	{ FF_SHP_TXT, FF_SHP, FF_SHP_TXT, "SHPTXT", ".txt", ".szs", ".txt",
		FFT_VALID | FFT_TEXT | FFT_DECODE | FFT_ENCODE | FFT_PARSER, 4,
		{ 0x23, 0x53, 0x48, 0x50 }, // "#SHP"
		0, MinusString, MinusString, "Text version of SHP" },

	// FF_ZSTD = 158 (Zstandard compression)
	{ FF_ZSTD, 0, 0, "ZSTD", ".zs", ".zs", ".zst", FFT_VALID | FFT_COMPRESS | FFT_TRACK, 4,
		{ 0x28, 0xb5, 0x2f, 0xfd }, // Zstandard magic 0xFD2FB528
		0, MinusString, MinusString, "Zstandard compression (.zs / .zst / .zstd)" },

	// FF_NSBTX = 159 (Nitro 3D texture archive)
	{ FF_NSBTX, FF_NSBTX, 0, "NSBTX", ".nsbtx", ".szs", ".btx0",
		FFT_VALID | FFT_ARCHIVE | FFT_CUT | FFT_DECODE | FFT_ENCODE, 4,
		{ 0x42, 0x54, 0x58, 0x30 }, // "BTX0"
		"NitroTexArc", "4,(*)", "1", "Nintendo DS 3D texture archive" },

	// FF_NFTR = 160 (Nitro font resource)
	{ FF_NFTR, FF_NFTR, 0, "NFTR", ".nftr", ".szs", ".fntr",
		FFT_VALID | FFT_CUT | FFT_DECODE | FFT_ENCODE, 4, { 0x52, 0x54, 0x4e, 0x46 }, // "RTNF"
		"NitroFont", "4,(*)", "1", "Nintendo DS font resource" },

	// FF_BNFR = 161 (Binary Nitro font resource)
	{ FF_BNFR, FF_BNFR, 0, "BNFR", ".bnfr", ".szs", ".rnfb",
		FFT_VALID | FFT_CUT | FFT_DECODE | FFT_ENCODE, 4, { 0x52, 0x4e, 0x46, 0x42 }, // "RNFB"
		"BinaryNitroFont", "4,(*)", "1", "Binary Nitro font resource" },

	// FF_BNLL = 162 (Nitro binary layout)
	{ FF_BNLL, FF_BNLL, 0, "BNLL", ".bnll", ".szs", ".llnb",
		FFT_VALID | FFT_CUT | FFT_DECODE | FFT_ENCODE, 4, { 0x4c, 0x4c, 0x4e, 0x42 }, // "LLNB"
		"NitroLayout", "4,(*)", "1", "Nintendo DS binary layout" },

	// FF_BNCL = 163 (Nitro binary cell layout)
	{ FF_BNCL, FF_BNCL, 0, "BNCL", ".bncl", ".szs", ".lcnb",
		FFT_VALID | FFT_CUT | FFT_DECODE | FFT_ENCODE, 4, { 0x4c, 0x43, 0x4e, 0x42 }, // "LCNB"
		"NitroCellLayout", "4,(*)", "1", "Nintendo DS binary cell layout" },

	// FF_BNBL = 164 (Nitro binary block layout)
	{ FF_BNBL, FF_BNBL, 0, "BNBL", ".bnbl", ".szs", ".lbnb",
		FFT_VALID | FFT_CUT | FFT_DECODE | FFT_ENCODE, 4, { 0x4c, 0x42, 0x4e, 0x42 }, // "LBNB"
		"NitroBlockLayout", "4,(*)", "1", "Nintendo DS binary block layout" },

	// FF_VLX = 165 (Pac-Man World DS compression)
	{ FF_VLX, 0, 0, "VLX", ".vlx", ".szs", ".vlx", FFT_VALID | FFT_COMPRESS | FFT_TRACK, 0, { 0 },
		0, MinusString, MinusString, "Namco VLX compression" },

	// FF_PUCRUNCH = 166 (Griptonite Games PuCrunch compression)
	{ FF_PUCRUNCH, 0, 0, "PUCRUNCH", ".pc", ".szs", ".pc", FFT_VALID | FFT_COMPRESS | FFT_TRACK, 1,
		{ 0x60 }, 0, MinusString, MinusString, "Griptonite PuCrunch compression" },

	// FF_LZX = 167 (Nintendo DS extended LZ11)
	{ FF_LZX, 0, 0, "LZX", ".lzx", ".szs", ".lzx", FFT_VALID | FFT_COMPRESS | FFT_TRACK, 1,
		{ 0x19 }, 0, MinusString, MinusString, "Nintendo DS extended LZ11 (0x19)" },

	// FF_DIFF = 168 (Nintendo differential filter)
	{ FF_DIFF, 0, 0, "DIFF", ".diff", ".szs", ".diff", FFT_VALID | FFT_COMPRESS | FFT_TRACK, 1,
		{ 0x80 }, 0, MinusString, MinusString, "Nintendo differential filter (0x80/0x81)" },

	// FF_SCN_TXT = 169 (text version of SCN)
	{ FF_SCN_TXT, FF_SCN, FF_SCN_TXT, "SCNTXT", ".txt", ".szs", ".txt",
		FFT_VALID | FFT_TEXT | FFT_DECODE | FFT_ENCODE | FFT_PARSER, 4,
		{ 0x23, 0x53, 0x43, 0x4e }, // "#SCN"
		0, MinusString, MinusString, "Text version of SCN" },

	// FF_LZOVL = 170 (Nintendo DS Overlay LZSS compression)
	{ FF_LZOVL, 0, 0, "LZOVL", ".ovl", ".szs", ".ovl", FFT_VALID | FFT_COMPRESS | FFT_TRACK, 0,
		{ 0 }, 0, MinusString, MinusString, "Nintendo DS Overlay LZSS compression" },

	// FF_ALAR = 171 (Jump Ultimate Stars archive)
	{ FF_ALAR, FF_ALAR, 0, "ALAR", ".alar", ".szs", ".alar",
		FFT_VALID | FFT_ARCHIVE | FFT_CUT | FFT_DECODE, 4, { 0x41, 0x4c, 0x41, 0x52 }, // "ALAR"
		0, "4,(*)", "1", "Jump Ultimate Stars archive" },

	// FF_DARC = 172 (Nintendo 3DS / Level-5 archive)
	{ FF_DARC, FF_DARC, 0, "DARC", ".darc", ".szs", ".darc",
		FFT_VALID | FFT_ARCHIVE | FFT_CUT | FFT_DECODE, 4, { 0x64, 0x61, 0x72, 0x63 }, // "darc"
		0, "4,(*)", "1", "Nintendo 3DS / Level-5 archive (DARC)" },

	// FF_SADL = 173 (Level-5 / Layton SADL sound archive)
	{ FF_SADL, FF_SADL, 0, "SADL", ".sad", ".szs", ".sadl", FFT_VALID | FFT_CUT | FFT_DECODE, 4,
		{ 0x53, 0x41, 0x44, 0x4c }, // "SADL"
		0, MinusString, MinusString, "Level-5 / Layton SADL sound archive" },

	// FF_NCER = 174 (Nitro cell resource)
	{ FF_NCER, FF_NCER, 0, "NCER", ".ncer", ".szs", ".recn",
		FFT_VALID | FFT_CUT | FFT_DECODE | FFT_ENCODE, 4, { 0x52, 0x45, 0x43, 0x4e }, // "RECN"
		0, MinusString, MinusString, "Nintendo DS Cell resource" },

	// FF_NANR = 175 (Nitro animation resource)
	{ FF_NANR, FF_NANR, 0, "NANR", ".nanr", ".szs", ".rnan",
		FFT_VALID | FFT_CUT | FFT_DECODE | FFT_ENCODE, 4, { 0x52, 0x4e, 0x41, 0x4e }, // "RNAN"
		0, MinusString, MinusString, "Nintendo DS Animation resource" },

	// FF_NUT = 176 (Namco Universal Texture)
	{ FF_NUT, FF_NUT, 0, "NUT", ".nut", ".szs", ".nut",
		FFT_VALID | FFT_ARCHIVE | FFT_CUT | FFT_DECODE, 4, { 0x4e, 0x54, 0x50, 0x33 }, // "NTP3"
		0, MinusString, MinusString, "Namco Universal Texture (NTP3/NTWU)" },

	// FF_NUD = 177 (Namco Universal Data model)
	{ FF_NUD, FF_NUD, 0, "NUD", ".nud", ".szs", ".nud", FFT_VALID | FFT_CUT | FFT_DECODE, 4,
		{ 0x4e, 0x44, 0x50, 0x33 }, // "NDP3"
		0, MinusString, MinusString, "Namco Universal Data 3D model (NDP3/NDWU)" },

	// FF_DTLS = 178 (Smash 4 data/lookup archive)
	{ FF_DTLS, FF_DTLS, 0, "DTLS", ".ls", ".szs", ".ls",
		FFT_VALID | FFT_ARCHIVE | FFT_CUT | FFT_DECODE | FFT_CREATE, 4,
		{ 0x4c, 0x53, 0x00, 0x00 }, // "LS\0\0"
		0, MinusString, MinusString, "Smash 4 DTLS archive (dt00/ls00)" },

	// FF_NUMSHB = 179 (Smash Ultimate SSBH Mesh)
	{ FF_NUMSHB, FF_NUMSHB, 0, "NUMSHB", ".numshb", ".szs", ".numshb",
		FFT_VALID | FFT_CUT | FFT_DECODE, 4, { 0x53, 0x53, 0x42, 0x48 }, // "SSBH"
		0, MinusString, MinusString, "Smash Ultimate SSBH Mesh (NUMSHB)" },

	// FF_UE4_PAK = 180 (Unreal Engine 4 archive)
	{ FF_UE4_PAK, 0, 0, "PAK", ".pak", ".pak", ".pak",
		FFT_VALID | FFT_ARCHIVE | FFT_EXTRACT | FFT_CREATE, 0, { 0 }, 0, MinusString, MinusString,
		"Unreal Engine 4 archive (Mario & Luigi: Brothership .pak)" },

	// FF_SMASH_ARC = 182 (Smash Ultimate data.arc)
	{ FF_SMASH_ARC, 0, 0, "DATA-ARC", ".arc", ".arc", ".arc",
		FFT_VALID | FFT_ARCHIVE | FFT_EXTRACT | FFT_CREATE, 8,
		{ 0x10, 0x32, 0x54, 0x76, 0x98, 0xef, 0xcd, 0xab }, // 0xABCDEF9876543210
		0, MinusString, MinusString, "Super Smash Bros. Ultimate data.arc archive" },

	// FF_PRC = 183 (Smash Parameter binary)
	{ FF_PRC, 0, 0, "PRC", ".prc", ".prc", ".prc", FFT_VALID | FFT_DECODE | FFT_EXTRACT, 4,
		{ 0x70, 0x61, 0x72, 0x61 }, // "para"
		0, MinusString, MinusString, "Smash Parameter binary (.prc / parambinary)" },

	// FF_CNUT = 184 (Compiled Squirrel script / messages)
	{ FF_CNUT, 0, 0, "CNUT", ".cnut", ".cnut", ".cnut",
		FFT_VALID | FFT_ARCHIVE | FFT_DECODE | FFT_ENCODE | FFT_EXTRACT | FFT_CREATE, 6,
		{ 0xfa, 0xfa, 0x53, 0x51, 0x49, 0x52 }, // 0xFAFA + "SQIR"
		0, MinusString, MinusString,
		"Compiled Squirrel script / messages (Wii Party .cnut / SQIR)" },

	// FF_CMP = 185 (HAL Laboratory LZ11 compressed file)
	{ FF_CMP, 0, 0, "CMP", ".cmp", ".szs", ".cmp", FFT_VALID | FFT_COMPRESS | FFT_TRACK, 1,
		{ 0x11 }, 0, MinusString, MinusString, "HAL Laboratory LZ11 compressed file (.cmp)" },

	// FF_HSF = 185 (Hudson Soft 3D Model)
	{ FF_HSF, FF_HSF, 0, "HSF", ".hsf", ".szs", ".hsf", FFT_VALID | FFT_CUT | FFT_DECODE, 4,
		{ 0x48, 0x53, 0x46, 0x56 }, // "HSFV"
		0, MinusString, MinusString, "Hudson Soft 3D Model (Mario Party 4-8 .hsf)" },

	// FF_HSD = 186 (HAL Laboratory SYS/DAT Data/Model)
	{ FF_HSD, FF_HSD, 0, "HSD", ".dat", ".szs", ".dat", FFT_VALID | FFT_CUT | FFT_DECODE, 0, { 0 },
		0, MinusString, MinusString, "HAL Laboratory SYS/DAT Model/Data (Super Smash Bros Melee)" },

	// FF_BNFM = 187 (Nd Cube Wii U 3D Model)
	{ FF_BNFM, FF_BNFM, 0, "BNFM", ".bnfm", ".szs", ".bnfm", FFT_VALID | FFT_CUT | FFT_DECODE, 4,
		{ 0x42, 0x4e, 0x46, 0x4d }, // "BNFM"
		0, MinusString, MinusString, "Nd Cube Wii U 3D Model (Mario Party 10 .bnfm)" },

	// FF_XPCK = 188 (Level-5 3DS/Switch Container Archive)
	{ FF_XPCK, FF_XPCK, 0, "XPCK", ".xc", ".szs", ".xpck",
		FFT_VALID | FFT_ARCHIVE | FFT_CUT | FFT_DECODE | FFT_EXTRACT, 4,
		{ 0x58, 0x50, 0x43, 0x4b }, // "XPCK"
		0, MinusString, MinusString, "Level-5 3DS/Switch Container Archive (.xc / XPCK)" },

	// FF_XIMG = 189 (Level-5 3DS/Switch Image/Texture)
	{ FF_XIMG, FF_XIMG, 0, "XIMG", ".xi", ".szs", ".xi", FFT_VALID | FFT_CUT | FFT_DECODE, 4,
		{ 0x58, 0x49, 0x4d, 0x32 }, // "XIM2"
		0, MinusString, MinusString, "Level-5 3DS/Switch Image/Texture (.xi / XIMG)" },

	// FF_ZTAB = 190 (Camelot GameCube/Wii Archive Table)
	{ FF_ZTAB, FF_ZTAB, 0, "ZTAB", ".ztab", ".szs", ".ztab",
		FFT_VALID | FFT_ARCHIVE | FFT_CUT | FFT_DECODE, 4, { 0x5a, 0x54, 0x41, 0x42 }, // "ZTAB"
		0, MinusString, MinusString, "Camelot GameCube/Wii Archive Table (.ztab / ZTAB)" },

	// FF_GLG = 191 (Next Level Games 3D Model)
	{ FF_GLG, FF_GLG, 0, "GLG", ".glg", ".szs", ".glg", FFT_VALID | FFT_CUT | FFT_DECODE, 0, { 0 },
		0, MinusString, MinusString, "Next Level Games 3D Model (Super Mario Strikers .glg)" },

	// FF_MDR = 192 (Dance Dance Revolution Mario Mix Chunk Archive)
	{ FF_MDR, FF_MDR, 0, "MDR", ".mdr", ".szs", ".mdr",
		FFT_VALID | FFT_ARCHIVE | FFT_CUT | FFT_DECODE | FFT_EXTRACT, 0, { 0 }, 0, MinusString,
		MinusString, "Dance Dance Revolution Mario Mix Chunk Archive (.mdr)" },

	// FF_MSH = 193 (Monster Games Collision Mesh)
	{ FF_MSH, FF_MSH, 0, "MSH", ".msh", ".szs", ".msh",
		FFT_VALID | FFT_CUT | FFT_DECODE | FFT_ENCODE, 4, { 0x50, 0x4d, 0x73, 0x68 }, // "PMsh"
		0, MinusString, MinusString, "Monster Games Collision Mesh (Excite Truck/Bots .msh)" },

	// FF_MOD = 194 (Monster Games Display List Model)
	{ FF_MOD, FF_MOD, 0, "MOD", ".mod", ".szs", ".mod",
		FFT_VALID | FFT_CUT | FFT_DECODE | FFT_ENCODE, 4, { 0x4e, 0x44, 0x4c, 0x33 }, // "NDL3"
		0, MinusString, MinusString, "Monster Games Display List Model (Excite Truck/Bots .mod)" },

	// FF_PERS = 195 (Pokemon Stadium N64 Model / Fragment)
	{ FF_PERS, FF_PERS, 0, "PERS", ".pers", ".szs", ".pers", FFT_VALID | FFT_CUT | FFT_DECODE, 8,
		{ 0x50, 0x45, 0x52, 0x53, 0x2d, 0x53, 0x5a, 0x50 }, // "PERS-SZP"
		0, MinusString, MinusString, "Pokemon Stadium N64 Model / Fragment (.pers / FRAGMENT)" },

	// FF_PVOL = 194 (Pipeworks volume archive container)
	{ FF_PVOL, FF_PVOL, 0, "PVOL", ".pvol", ".szs", ".pvol",
		FFT_VALID | FFT_ARCHIVE | FFT_CUT | FFT_DECODE | FFT_EXTRACT, 0, { 0 }, 0, MinusString,
		MinusString, "Pipeworks volume archive container (.vol / .pvol)" },

	// FF_STPK = 195 (STPK resource archive)
	{ FF_STPK, FF_STPK, 0, "STPK", ".srd", ".szs", ".stpk",
		FFT_VALID | FFT_ARCHIVE | FFT_CUT | FFT_DECODE | FFT_EXTRACT, 4,
		{ 0x53, 0x54, 0x50, 0x4b }, // "STPK"
		0, MinusString, MinusString,
		"STPK resource archive (.srd / STPK)" },

	// FF_G1M = 196 (Koei Tecmo 3D Model)
	{ FF_G1M, FF_G1M, 0, "G1M", ".g1m", ".szs", ".g1m", FFT_VALID | FFT_CUT | FFT_DECODE, 4,
		{ 0x47, 0x31, 0x4d, 0x5f }, // "G1M_"
		0, MinusString, MinusString, "Koei Tecmo 3D Model (Hyrule Warriors / FE Warriors .g1m)" },

	// FF_G1T = 197 (Koei Tecmo Texture Container)
	{ FF_G1T, FF_G1T, 0, "G1T", ".g1t", ".szs", ".g1t", FFT_VALID | FFT_CUT | FFT_DECODE, 4,
		{ 0x47, 0x31, 0x54, 0x5f }, // "G1T_"
		0, MinusString, MinusString,
		"Koei Tecmo Texture Container (Hyrule Warriors / FE Warriors .g1t)" },

	// FF_G4PKM = 198 (unidentified, recognised by extension only)
	// No magic, no decoder, and no game here uses the extension. "pkm" in a
	// Pokemon context names individual save data rather than a model, so even
	// the "3D Model" this used to claim is unsupported.
	{ FF_G4PKM, FF_G4PKM, 0, "G4PKM", ".g4pkm", ".szs", ".g4pkm", FFT_VALID, 0, { 0 }, 0,
		MinusString, MinusString, "Unidentified format, named by its .g4pkm extension" },

	// FF_LMD = 199 (unidentified, recognised by extension only)
	// ".lmd" is not one format -- several unrelated programs use it -- and no
	// sample backs the "Pokemon Masters" attribution this used to make.
	{ FF_LMD, FF_LMD, 0, "LMD", ".lmd", ".szs", ".lmd", FFT_VALID, 0, { 0 }, 0, MinusString,
		MinusString, "Unidentified format, named by its .lmd extension" },

	// FF_XMSG = 200 (Wii Party Message / Text Archive)
	{ FF_XMSG, FF_XMSG, 0, "XMSG", ".bin", ".bin", ".bin",
		FFT_VALID | FFT_ARCHIVE | FFT_DECODE | FFT_ENCODE | FFT_EXTRACT | FFT_CREATE, 8,
		{ 0x58, 0x4D, 0x53, 0x47, 0x20, 0x10, 0x05, 0x03 }, // "XMSG \x10\x05\x03"
		0, MinusString, MinusString, "Wii Party Message / Text Archive (mess.bin / XMSG)" },

	// FF_NWR_LEVELINFO = 201 (Newer SMBW Level Information)
	{ FF_NWR_LEVELINFO, FF_NWR_LEVELINFO, 0, "NWR-LEVELINFO", ".bin", ".bin", ".bin",
		FFT_VALID | FFT_ARCHIVE | FFT_DECODE | FFT_ENCODE | FFT_EXTRACT | FFT_CREATE, 4,
		{ 'N', 'W', 'R', 'p' }, 0, MinusString, MinusString,
		"Newer SMBW Level Information (LevelInfo.bin / NWRp)" },

	// FF_NWR_ANIMTILES = 202 (Newer SMBW Animated Tiles)
	{ FF_NWR_ANIMTILES, FF_NWR_ANIMTILES, 0, "NWR-ANIMTILES", ".bin", ".bin", ".bin",
		FFT_VALID | FFT_ARCHIVE | FFT_DECODE | FFT_ENCODE | FFT_EXTRACT | FFT_CREATE, 4,
		{ 'N', 'W', 'R', 'a' }, 0, MinusString, MinusString,
		"Newer SMBW Animated Tiles (AnimTiles.bin / NWRa)" },

	// FF_NSMBW_CHK = 203 (NSMBW Tileset Collision Attributes)
	{ FF_NSMBW_CHK, FF_NSMBW_CHK, 0, "BGCHK", ".bin", ".bin", ".bin",
		FFT_VALID | FFT_DECODE | FFT_EXTRACT, 0, { 0 }, 0, MinusString, MinusString,
		"NSMBW Tileset Collision Attributes (d_bgchk_*.bin)" },

	// FF_KPBIN = 204 (Koopatlas Binary World Map)
	{ FF_KPBIN, FF_KPBIN, 0, "KPBIN", ".kpbin", ".kpbin", ".kpbin",
		FFT_VALID | FFT_ARCHIVE | FFT_DECODE | FFT_ENCODE | FFT_EXTRACT | FFT_CREATE, 4,
		{ 'K', 'P', '_', 'm' }, 0, MinusString, MinusString,
		"Koopatlas Binary World Map (.kpbin / KP_m)" },

	// FF_KPMAP = 205 (Koopatlas Map Project)
	{ FF_KPMAP, FF_KPMAP, 0, "KPMAP", ".kpmap", ".kpmap", ".kpmap",
		FFT_VALID | FFT_DECODE | FFT_ENCODE, 0, { 0 }, 0, MinusString, MinusString,
		"Koopatlas Map Project (.kpmap / JSON)" },

	// FF_CHANS = 206 (Nintendo Wii ChannelScript)
	{ FF_CHANS, FF_CHANS, 0, "CHANS", ".cs", ".cs", ".cs",
		FFT_VALID | FFT_ARCHIVE | FFT_DECODE | FFT_EXTRACT, 4, { 'R', 'C', 'H', 'E' }, 0,
		MinusString, MinusString, "Nintendo Wii ChannelScript (.cs / RCHE)" },

	// FF_RLG = 207 (Next Level Games 3D Model)
	{ FF_RLG, FF_RLG, 0, "RLG", ".rlg", ".szs", ".rlg", FFT_VALID | FFT_CUT | FFT_DECODE, 0, { 0 },
		0, MinusString, MinusString, "Next Level Games 3D Model (Mario Strikers Charged .rlg)" },

	// FF_GAR = 208 (Grezzo Archive)
	{ FF_GAR, FF_GAR, 0, "GAR", ".zar", ".szs", ".zar",
		FFT_VALID | FFT_ARCHIVE | FFT_CUT | FFT_DECODE | FFT_EXTRACT, 4, { 'Z', 'A', 'R', 0x01 }, 0,
		MinusString, MinusString, "Grezzo Zelda / Luigi's Mansion Archive (.zar / .gar)" },

	// FF_CTXB = 209 (Grezzo Texture Container)
	{ FF_CTXB, FF_CTXB, 0, "CTXB", ".ctxb", ".szs", ".ctxb", FFT_VALID | FFT_CUT | FFT_DECODE, 4,
		{ 'c', 't', 'x', 'b' }, 0, MinusString, MinusString,
		"Grezzo 3DS Texture Container (.ctxb)" },

	// FF_TMPK = 210 (Twilight Princess HD Archive)
	{ FF_TMPK, FF_TMPK, 0, "TMPK", ".pack", ".szs", ".pack",
		FFT_VALID | FFT_ARCHIVE | FFT_CUT | FFT_DECODE | FFT_EXTRACT, 4, { 'T', 'M', 'P', 'K' }, 0,
		MinusString, MinusString, "Twilight Princess HD Archive (.pack / TMPK)" },

	// FF_NXARC = 211 (Nintendo Switch NX Archive)
	{ FF_NXARC, FF_NXARC, 0, "NXARC", ".nxarc", ".szs", ".nxarc",
		FFT_VALID | FFT_ARCHIVE | FFT_CUT | FFT_DECODE | FFT_EXTRACT, 4, { 'R', 'A', 'X', 'N' }, 0,
		MinusString, MinusString, "Nintendo Switch NX Archive (.nxarc / RAXN)" },

	// FF_APAK = 212 (Nintendo APAK Archive)
	{ FF_APAK, FF_APAK, 0, "APAK", ".apak", ".szs", ".apak",
		FFT_VALID | FFT_ARCHIVE | FFT_CUT | FFT_DECODE | FFT_EXTRACT, 4, { 'A', 'P', 'A', 'K' }, 0,
		MinusString, MinusString, "Nintendo APAK Archive (.apak / APAK)" },

	// FF_PKZ = 213 (PlatinumGames Archive)
	{ FF_PKZ, FF_PKZ, 0, "PKZ", ".pkz", ".szs", ".pkz",
		FFT_VALID | FFT_ARCHIVE | FFT_CUT | FFT_DECODE | FFT_EXTRACT, 4, { 'p', 'k', 'z', 0 }, 0,
		MinusString, MinusString, "PlatinumGames Archive (.pkz / pkz)" },

	// FF_VIBS = 214 (Nintendo Switch Joy-Con Vibration Archive)
	{ FF_VIBS, FF_VIBS, 0, "VIBS", ".vibs", ".szs", ".vibs",
		FFT_VALID | FFT_ARCHIVE | FFT_CUT | FFT_DECODE | FFT_EXTRACT, 0, { 0 }, 0, MinusString,
		MinusString, "Nintendo Switch Joy-Con Vibration Archive (.vibs)" },

	// FF_PG_DAT = 215 (PlatinumGames DAT Archive)
	{ FF_PG_DAT, FF_PG_DAT, 0, "PG-DAT", ".dat", ".szs", ".dat",
		FFT_VALID | FFT_ARCHIVE | FFT_CUT | FFT_DECODE | FFT_EXTRACT, 4, { 'D', 'A', 'T', 0 }, 0,
		MinusString, MinusString, "PlatinumGames DAT Archive (.dat / DAT)" },

	// FF_WTA = 216 (PlatinumGames WT Archive)
	{ FF_WTA, FF_WTA, 0, "WTA", ".wta", ".szs", ".wta",
		FFT_VALID | FFT_ARCHIVE | FFT_CUT | FFT_DECODE | FFT_EXTRACT, 4, { 'W', 'T', 'A', ' ' }, 0,
		MinusString, MinusString, "PlatinumGames WT Archive (.wta / WTA )" },

	// FF_GFPAK = 217 (Game Freak Pokemon Archive)
	{ FF_GFPAK, FF_GFPAK, 0, "GFPAK", ".gfpak", ".szs", ".gfpak",
		FFT_VALID | FFT_ARCHIVE | FFT_CUT | FFT_DECODE | FFT_EXTRACT, 8,
		{ 'G', 'F', 'L', 'X', 'P', 'A', 'C', 'K' }, 0, MinusString, MinusString,
		"Game Freak Pokemon Archive (.gfpak / GFLXPACK)" },

	// FF_BARS = 218 (Nintendo Binary Audio Resource Archive)
	{ FF_BARS, FF_BARS, 0, "BARS", ".bars", ".szs", ".bars",
		FFT_VALID | FFT_ARCHIVE | FFT_CUT | FFT_DECODE | FFT_EXTRACT, 4, { 'B', 'A', 'R', 'S' }, 0,
		MinusString, MinusString, "Nintendo Binary Audio Resource Archive (.bars / BARS)" },

	// FF_NLG_DICT = 219 (Next Level Games Dictionary Archive)
	{ FF_NLG_DICT, FF_NLG_DICT, 0, "NLG-DICT", ".dict", ".szs", ".dict",
		FFT_VALID | FFT_ARCHIVE | FFT_CUT | FFT_DECODE | FFT_EXTRACT, 0, { 0 }, 0, MinusString,
		MinusString, "Next Level Games Dictionary Archive (.dict)" },

	// FF_TXTG = 220 (Next Level Games Texture To Go)
	{ FF_TXTG, FF_TXTG, 0, "TXTG", ".txtg", ".szs", ".txtg",
		FFT_VALID | FFT_ARCHIVE | FFT_CUT | FFT_DECODE | FFT_EXTRACT, 4, { '6', 'P', 'K', '0' }, 0,
		MinusString, MinusString, "Next Level Games Texture To Go (.txtg / 6PK0)" },

	// FF_NLOC = 221 (Next Level Games Localization Text)
	{ FF_NLOC, FF_NLOC, 0, "NLOC", ".nloc", ".txt", ".nloc", FFT_VALID | FFT_DECODE | FFT_ENCODE, 4,
		{ 'N', 'L', 'O', 'C' }, 0, MinusString, MinusString,
		"Next Level Games Localization Text (.nloc / NLOC)" },

	// FF_XLNK = 222 (Nintendo Effect Link Binary)
	{ FF_XLNK, FF_XLNK, 0, "XLNK", ".bslnk", ".xml", ".bslnk", FFT_VALID | FFT_DECODE | FFT_ENCODE,
		4, { 'X', 'L', 'N', 'K' }, 0, MinusString, MinusString,
		"Nintendo Effect Link Binary (.bslnk / XLNK)" },

	// FF_ROMFS = 223 (Nintendo 3DS Read-Only File System)
	{ FF_ROMFS, FF_ROMFS, 0, "ROMFS", ".romfs", ".szs", ".romfs",
		FFT_VALID | FFT_ARCHIVE | FFT_CUT | FFT_DECODE | FFT_EXTRACT, 4, { 'I', 'V', 'F', 'C' }, 0,
		MinusString, MinusString, "Nintendo 3DS Read-Only File System (.romfs / IVFC)" },

	// FF_XTX = 224 (Nintendo Switch XTX Texture Container)
	{ FF_XTX, FF_XTX, 0, "XTX", ".xtx", ".szs", ".xtx",
		FFT_VALID | FFT_ARCHIVE | FFT_CUT | FFT_DECODE | FFT_EXTRACT, 4, { 'D', 'F', 'v', 'N' }, 0,
		MinusString, MinusString, "Nintendo Switch XTX Texture Container (.xtx / DFvN)" },

	// FF_TVOL = 225 (Koei Tecmo / Gust Texture Volume Archive)
	{ FF_TVOL, FF_TVOL, 0, "TVOL", ".tvol", ".szs", ".tvol",
		FFT_VALID | FFT_ARCHIVE | FFT_CUT | FFT_DECODE | FFT_EXTRACT, 0, { 0 }, 0, MinusString,
		MinusString, "Koei Tecmo Texture Volume Archive (.tvol)" },

	// FF_TXE = 226 (Pikmin 1 Texture)
	{ FF_TXE, FF_TXE, 0, "TXE", ".txe", ".png", ".txe", FFT_VALID | FFT_CUT | FFT_DECODE, 0, { 0 },
		0, MinusString, MinusString, "Pikmin 1 Texture (.txe)" },

	// FF_MTXT = 227 (Nintendo Switch MTXT Texture Archive)
	{ FF_MTXT, FF_MTXT, 0, "MTXT", ".mtxt", ".szs", ".mtxt",
		FFT_VALID | FFT_ARCHIVE | FFT_CUT | FFT_DECODE | FFT_EXTRACT, 4, { 'M', 'T', 'X', 'T' }, 0,
		MinusString, MinusString, "Nintendo Switch MTXT Texture Archive (.mtxt / MTXT)" },

	// FF_SIR0 = 229 (Pokemon Mystery Dungeon Resource Container)
	{ FF_SIR0, FF_SIR0, 0, "SIR0", ".sir0", ".szs", ".sir0",
		FFT_VALID | FFT_ARCHIVE | FFT_CUT | FFT_DECODE | FFT_EXTRACT, 4, { 'S', 'I', 'R', '0' }, 0,
		MinusString, MinusString, "Pokemon Mystery Dungeon Resource Container (.sir0 / SIR0)" },

	// FF_TEX3DS = 230 (Nintendo 3DS Proprietary Texture)
	{ FF_TEX3DS, FF_TEX3DS, 0, "TEX3DS", ".tex", ".png", ".tex", FFT_VALID | FFT_CUT | FFT_DECODE,
		0, { 0 }, 0, MinusString, MinusString, "Nintendo 3DS Proprietary Texture (.tex)" },

	// FF_PTLG = 231 (Next Level Games Texture Container)
	{ FF_PTLG, FF_PTLG, 0, "PTLG", ".rlt", ".szs", ".rlt",
		FFT_VALID | FFT_ARCHIVE | FFT_CUT | FFT_DECODE | FFT_EXTRACT, 4, { 'P', 'T', 'L', 'G' }, 0,
		MinusString, MinusString, "Next Level Games Texture Container (.glt / .rlt / PTLG)" },

	// FF_BCSTM = 232 (Nintendo 3DS Stream Audio)
	{ FF_BCSTM, FF_BCSTM, 0, "BCSTM", ".bcstm", ".wav", ".bcstm", FFT_VALID | FFT_CUT | FFT_DECODE,
		4, { 'C', 'S', 'T', 'M' }, 0, MinusString, MinusString,
		"Nintendo 3DS Stream Audio (.bcstm / CSTM)" },

	// FF_BFSTM = 233 (Nintendo Wii U / Switch Stream Audio)
	{ FF_BFSTM, FF_BFSTM, 0, "BFSTM", ".bfstm", ".wav", ".bfstm", FFT_VALID | FFT_CUT | FFT_DECODE,
		4, { 'F', 'S', 'T', 'M' }, 0, MinusString, MinusString,
		"Nintendo Wii U / Switch Stream Audio (.bfstm / FSTM)" },

	// FF_BCWAV = 234 (Nintendo 3DS Wave Audio)
	{ FF_BCWAV, FF_BCWAV, 0, "BCWAV", ".bcwav", ".wav", ".bcwav", FFT_VALID | FFT_CUT | FFT_DECODE,
		4, { 'C', 'W', 'A', 'V' }, 0, MinusString, MinusString,
		"Nintendo 3DS Wave Audio (.bcwav / CWAV)" },

	// FF_BFWAV = 235 (Nintendo Wii U / Switch Wave Audio)
	{ FF_BFWAV, FF_BFWAV, 0, "BFWAV", ".bfwav", ".wav", ".bfwav", FFT_VALID | FFT_CUT | FFT_DECODE,
		4, { 'F', 'W', 'A', 'V' }, 0, MinusString, MinusString,
		"Nintendo Wii U / Switch Wave Audio (.bfwav / FWAV)" },

	// FF_BNSH = 236 (Nintendo Switch Binary Shader)
	{ FF_BNSH, FF_BNSH, 0, "BNSH", ".bnsh", ".szs", ".bnsh", FFT_VALID | FFT_CUT | FFT_DECODE, 4,
		{ 'B', 'N', 'S', 'H' }, 0, MinusString, MinusString,
		"Nintendo Switch Binary Shader (.bnsh / BNSH)" },

	// FF_GFBMDL = 237 (Game Freak FlatBuffer Model)
	{ FF_GFBMDL, FF_GFBMDL, 0, "GFBMDL", ".gfbmdl", ".szs", ".gfbmdl",
		FFT_VALID | FFT_CUT | FFT_DECODE, 0, { 0 }, 0, MinusString, MinusString,
		"Game Freak FlatBuffer Model (.gfbmdl)" },

	// FF_GFBANM = 238 (Game Freak FlatBuffer Animation)
	{ FF_GFBANM, FF_GFBANM, 0, "GFBANM", ".gfbanm", ".szs", ".gfbanm",
		FFT_VALID | FFT_CUT | FFT_DECODE, 0, { 0 }, 0, MinusString, MinusString,
		"Game Freak FlatBuffer Animation (.gfbanm)" },

	// FF_BNSTX = 239 (Nintendo Switch Texture Package)
	{ FF_BNSTX, FF_BNSTX, 0, "BNSTX", ".bnstx", ".szs", ".bnstx", FFT_VALID | FFT_CUT | FFT_DECODE,
		4, { 'N', 'S', 'T', 'X' }, 0, MinusString, MinusString,
		"Nintendo Switch Texture Package (.bnstx / NSTX)" },

	// FF_BFLIM = 240 (Nintendo Wii U FLIM Texture)
	{ FF_BFLIM, FF_BFLIM, 0, "BFLIM", ".bflim", ".szs", ".bflim", FFT_VALID | FFT_CUT | FFT_DECODE,
		0, { 0 }, 0, MinusString, MinusString, "Nintendo Wii U FLIM Texture (.bflim / FLIM)" },

	// FF_BCLIM = 241 (Nintendo 3DS CLIM Texture)
	{ FF_BCLIM, FF_BCLIM, 0, "BCLIM", ".bclim", ".szs", ".bclim", FFT_VALID | FFT_CUT | FFT_DECODE,
		0, { 0 }, 0, MinusString, MinusString, "Nintendo 3DS CLIM Texture (.bclim / CLIM)" },

	// FF_AAMP = 242 (Nintendo Binary Parameter Archive)
	{ FF_AAMP, FF_AAMP, 0, "AAMP", ".aamp", ".szs", ".aamp",
		FFT_VALID | FFT_CUT | FFT_DECODE | FFT_ENCODE, 4, { 'A', 'A', 'M', 'P' }, 0, MinusString,
		MinusString, "Nintendo Binary Parameter Archive (.aamp / AAMP)" },

	// FF_BYML = 243 (Nintendo Binary YAML)
	{ FF_BYML, FF_BYML, 0, "BYML", ".byml", ".szs", ".byml", FFT_VALID | FFT_CUT | FFT_DECODE, 2,
		{ 'B', 'Y' }, 0, MinusString, MinusString, "Nintendo Binary YAML (.byml / .byaml / BY)" },

	// FF_MIO = 244 (WarioWare D.I.Y. Game/Comic/Record)
	{ FF_MIO, FF_MIO, 0, "MIO", ".mio", ".szs", ".mio",
		FFT_VALID | FFT_ARCHIVE | FFT_CUT | FFT_DECODE | FFT_EXTRACT, 0, { 0 }, 0, MinusString,
		MinusString, "WarioWare D.I.Y. Game/Comic/Record (.mio)" },

	// FF_IQIPACK = 245 (NVIDIA Shield iQiyi PAK archive)
	{ FF_IQIPACK, FF_IQIPACK, 0, "IQIPACK", ".pak", ".pak", ".pak",
		FFT_VALID | FFT_ARCHIVE | FFT_EXTRACT | FFT_CREATE, 4, { 'P', 'A', 'C', 'K' }, 0,
		MinusString, MinusString, "NVIDIA Shield iQiyi PAK archive (.pak)" },

	// FF_ZDAT = 246 (Animal Crossing: Pocket Camp asset container)
	{ FF_ZDAT, FF_ZDAT, 0, "ZDAT", ".zdat", ".szs", ".zdat", FFT_VALID | FFT_ARCHIVE | FFT_EXTRACT,
		4, { 0x5a, 0x44, 0x41, 0x54 }, // "ZDAT"
		0, MinusString, MinusString, "Animal Crossing: Pocket Camp asset container (.zdat)" },

	// FF_SFX = 247 (Monster Games DSP-ADPCM audio)
	// No magic: identified by its header agreeing with the file (see
	// GetSFXInfo). Decoding is handed to mobipeg, so no decode flag here.
	{ FF_SFX, FF_SFX, 0, "SFX", ".sfx", ".szs", ".sfx", FFT_VALID | FFT_EXTRACT, 0, { 0 }, 0,
		MinusString, MinusString,
		"Monster Games DSP-ADPCM audio (.sfx, Excite Truck / ExciteBots)" },

	// FF_VFF = 248 (Nintendo VFF virtual FAT volume)
	{ FF_VFF, FF_VFF, 0, "VFF", ".vff", ".szs", ".vff", FFT_VALID | FFT_ARCHIVE | FFT_EXTRACT, 4,
		{ 0x56, 0x46, 0x46, 0x20 }, // "VFF "
		0, MinusString, MinusString,
		"Nintendo VFF virtual FAT volume (PrFILE2, Wii channel & save data)" },

	// FF_NDS_BANNER = 249 (Nintendo DS ROM banner)
	// No magic: a u16 version field guarded by its own CRC16 (IsNDSBanner).
	{ FF_NDS_BANNER, 0, 0, "NDS-BANNER", ".banner", ".banner", ".banner",
		FFT_VALID | FFT_GRAPHIC | FFT_DECODE, 0, { 0 }, 0, MinusString, MinusString,
		"Nintendo DS ROM banner (banner.bin: 32x32 icon + per-language titles)" },

	// FF_IMET = 250 (Wii channel banner header)
	// The magic sits at 0x40, not at 0, so the table's magic field stays
	// empty and IsIMET() does the work (see lib-file.c).
	{ FF_IMET, 0, 0, "IMET", ".bnr", ".bnr", ".bnr", FFT_VALID | FFT_ARCHIVE | FFT_EXTRACT, 0,
		{ 0 }, 0, MinusString, MinusString,
		"Wii channel banner: IMET header + U8 archive (opening.bnr)" },

	// FF_IMD5 = 251 (Wii resource wrapper)
	{ FF_IMD5, 0, 0, "IMD5", ".bin", ".bin", ".bin", FFT_VALID | FFT_DECODE, 4,
		{ 0x49, 0x4d, 0x44, 0x35 }, // "IMD5"
		0, MinusString, MinusString,
		"Wii resource wrapper: IMD5 header + optional LZ77 (banner.bin, icon.bin)" },

	// FF_WIBN = 252 (Wii save banner)
	{ FF_WIBN, 0, 0, "WIBN", ".bnr", ".bnr", ".bnr", FFT_VALID | FFT_GRAPHIC | FFT_DECODE, 4,
		{ 0x57, 0x49, 0x42, 0x4e }, // "WIBN"
		0, MinusString, MinusString,
		"Wii save banner (WIBN: 192x64 banner + up to 8 48x48 icon frames)" },

	// FF_NCGR
	{ FF_NCGR, 0, 0, "NCGR", ".ncgr", ".ncgr", ".ncgr", FFT_VALID | FFT_GRAPHIC | FFT_DECODE, 4,
		{ 0x52, 0x47, 0x43, 0x4e }, // "RGCN"
		0, MinusString, MinusString, "Nintendo DS character/tile graphics (NCGR)" },

	// FF_NCLR
	{ FF_NCLR, 0, 0, "NCLR", ".nclr", ".nclr", ".nclr", FFT_VALID | FFT_GRAPHIC | FFT_DECODE, 4,
		{ 0x52, 0x4c, 0x43, 0x4e }, // "RLCN"
		0, MinusString, MinusString, "Nintendo DS palette resource (NCLR)" },

	// FF_NSCR
	{ FF_NSCR, 0, 0, "NSCR", ".nscr", ".nscr", ".nscr", FFT_VALID | FFT_GRAPHIC | FFT_DECODE, 4,
		{ 0x52, 0x43, 0x53, 0x4e }, // "RCSN"
		0, MinusString, MinusString, "Nintendo DS screen/tilemap resource (NSCR)" },

	// FF_NSBMD
	{ FF_NSBMD, 0, 0, "NSBMD", ".nsbmd", ".nsbmd", ".nsbmd", FFT_VALID | FFT_DECODE, 4,
		{ 0x42, 0x4d, 0x44, 0x30 }, // "BMD0"
		0, MinusString, MinusString, "Nintendo DS 3D model (NSBMD)" },

	// FF_NSBCA
	{ FF_NSBCA, 0, 0, "NSBCA", ".nsbca", ".nsbca", ".nsbca", FFT_VALID | FFT_DECODE, 4,
		{ 0x42, 0x43, 0x41, 0x30 }, // "BCA0"
		0, MinusString, MinusString, "Nintendo DS joint animation (NSBCA)" },

	// FF_NSBTA
	{ FF_NSBTA, 0, 0, "NSBTA", ".nsbta", ".nsbta", ".nsbta", FFT_VALID, 4,
		{ 0x42, 0x54, 0x41, 0x30 }, // "BTA0"
		0, MinusString, MinusString, "Nintendo DS texture SRT animation (NSBTA); not decoded yet" },

	// FF_NSBTP
	{ FF_NSBTP, 0, 0, "NSBTP", ".nsbtp", ".nsbtp", ".nsbtp", FFT_VALID, 4,
		{ 0x42, 0x54, 0x50, 0x30 }, // "BTP0"
		0, MinusString, MinusString,
		"Nintendo DS texture pattern animation (NSBTP); not decoded yet" },

	// FF_NSBVA
	{ FF_NSBVA, 0, 0, "NSBVA", ".nsbva", ".nsbva", ".nsbva", FFT_VALID, 4,
		{ 0x42, 0x56, 0x41, 0x30 }, // "BVA0"
		0, MinusString, MinusString, "Nintendo DS visibility animation (NSBVA); not decoded yet" },

	// FF_NSBMA
	{ FF_NSBMA, 0, 0, "NSBMA", ".nsbma", ".nsbma", ".nsbma", FFT_VALID, 4,
		{ 0x42, 0x4d, 0x41, 0x30 }, // "BMA0"
		0, MinusString, MinusString,
		"Nintendo DS material colour animation (NSBMA); not decoded yet" },

	// FF_NSBCK
	{ FF_NSBCK, 0, 0, "NSBCK", ".nsbck", ".nsbck", ".nsbck", FFT_VALID, 4,
		{ 0x42, 0x43, 0x4b, 0x30 }, // "BCK0"
		0, MinusString, MinusString, "Nintendo DS character animation (NSBCK); not decoded yet" },

	// FF_LZ4 = 262 (LZ4 compression)
	{ FF_LZ4, 0, 0, "LZ4", ".lz4", ".lz4", ".lz4", FFT_VALID | FFT_COMPRESS | FFT_TRACK, 4,
		{ 0x04, 0x22, 0x4d, 0x18 }, // LZ4 frame magic 0x184D2204
		0, MinusString, MinusString, "LZ4 compression (.lz4)" },

	// FF_TM0 = 263 (Monster Games high-res GX texture)
	{ FF_TM0, FF_TM0, 0, "TM0", ".tm0", ".png", ".tm0", FFT_VALID | FFT_CUT | FFT_DECODE, 0,
		{ 0 }, // no fixed magic, identified by ScanTM0() header+chain-size math
		0, MinusString, MinusString, "Monster Games high-res GX texture (Excite Truck .tm0)" },

	// FF_PAC = 265 (Nd Cube Wii U flat container)
	{ FF_PAC, FF_PAC, 0, "PAC", ".bin", ".szs", ".bin",
		FFT_VALID | FFT_ARCHIVE | FFT_CUT | FFT_DECODE | FFT_EXTRACT, 4, { 'P', 'A', 'C', 0 }, 0,
		MinusString, MinusString,
		"Nd Cube Wii U flat container (.bin / \"PAC\\0\"); members are ordinary "
		"zlib-compressed data, not encrypted (Mario Party 10 / Animal Crossing: amiibo Festival)" },

	// FF_CPK = 266 (CRIWARE CPK archive)
	{ FF_CPK, FF_CPK, 0, "CPK", ".cpk", ".szs", ".cpk",
		FFT_VALID | FFT_ARCHIVE | FFT_CUT | FFT_DECODE | FFT_EXTRACT, 4, { 'C', 'P', 'K', ' ' }, 0,
		MinusString, MinusString,
		"CRIWARE CPK archive (.cpk / \"CPK \"); UTF tables (optionally XOR-encrypted), "
		"CRILAYLA-compressed members (Star Fox Zero)" },

	// FF_WMB = 267 (PlatinumGames WMB model)
	{ FF_WMB, FF_WMB, 0, "WMB", ".wmb", ".szs", ".wmb", FFT_VALID | FFT_CUT | FFT_DECODE, 4,
		{ 0, 'B', 'M', 'W' }, 0, MinusString, MinusString,
		"PlatinumGames WMB model (.wmb / \"\\0BMW\", Star Fox Zero)" },

	// FF_RFL_RES = 268 (Revolution Face Library Mii resource database)
	{ FF_RFL_RES, FF_RFL_RES, 0, "RFL-RES", ".dat", ".szs", ".dat",
		FFT_VALID | FFT_ARCHIVE | FFT_CUT | FFT_DECODE | FFT_EXTRACT, 0, { 0 }, 0, MinusString,
		MinusString, "Revolution Face Library Mii resource database (RFL_Res.dat)" },

	// FF_CMAB = 269 (Grezzo 3DS material animation with embedded textures)
	{ FF_CMAB, 0, 0, "CMAB", ".cmab", ".cmab", ".cmab", FFT_VALID | FFT_GRAPHIC | FFT_DECODE, 4,
		{ 0x63, 0x6d, 0x61, 0x62 }, // "cmab"
		0, MinusString, MinusString,
		"Grezzo 3DS material animation with embedded PICA textures (.cmab)" },

	{ FF_BTGA, 0, 0, "BTGA", ".btga", ".btga", ".btga",
		FFT_VALID | FFT_GRAPHIC | FFT_DECODE | FFT_ENCODE, 0, { 0 }, 0, MinusString, MinusString,
		"Nintendo 3DS PICA texture wrapper (.btga/.lga)" },
	{ FF_DMPBM, 0, 0, "DMPBM", ".dmpbm", ".dmpbm", ".dmpbm",
		FFT_VALID | FFT_GRAPHIC | FFT_DECODE | FFT_ENCODE, 5, { 'D', 'M', 'P', 'B', 'M' }, 0,
		MinusString, MinusString, "Atlus Nintendo 3DS PICA bitmap (.dmpbm)" },
	{ FF_STEX, 0, 0, "STEX", ".stex", ".stex", ".stex",
		FFT_VALID | FFT_GRAPHIC | FFT_DECODE | FFT_ENCODE, 4, { 'S', 'T', 'E', 'X' }, 0,
		MinusString, MinusString, "Atlus Nintendo 3DS PICA texture (.stex)" },
	{ FF_CMB, 0, 0, "CMB", ".cmb", ".cmb", ".cmb",
		FFT_VALID | FFT_GRAPHIC | FFT_DECODE | FFT_ENCODE, 4, { 'c', 'm', 'b', ' ' }, 0,
		MinusString, MinusString, "Grezzo Nintendo 3DS model texture container (.cmb)" },

	// FF_BCMA = 274 (Nintendo 3DS manual archive)
	{ FF_BCMA, 0, 0, "BCMA", ".bcma", ".bcma", ".bcma",
		FFT_VALID | FFT_ARCHIVE | FFT_EXTRACT | FFT_CREATE, 4, { 0x64, 0x61, 0x72, 0x63 }, // "darc"
		0, MinusString, MinusString, "Nintendo 3DS manual archive (BCMA)" },

	// FF_BCFNT = 275 (Nintendo 3DS / Wii U binary font)
	{ FF_BCFNT, 0, 0, "BCFNT", ".bcfnt", ".bcfnt", ".bcfnt", FFT_VALID | FFT_GRAPHIC | FFT_DECODE,
		4, { 0x43, 0x46, 0x4e, 0x54 }, // "CFNT"
		0, MinusString, MinusString, "Nintendo 3DS / Wii U binary font (BCFNT / BFFNT)" },

	// FF_BFSHA = 276 (NintendoWare Shader Archive)
	{ FF_BFSHA, 0, 0, "BFSHA", ".bfsha", ".bfsha", ".bfsha", FFT_VALID | FFT_ARCHIVE, 4,
		{ 0x46, 0x53, 0x48, 0x41 }, // "FSHA"
		0, MinusString, MinusString, "NintendoWare Shader Archive (BFSHA)" },

	// FF_SHARC = 277 (NintendoWare Shader Source Archive)
	{ FF_SHARC, 0, 0, "SHARC", ".sharc", ".sharc", ".sharc", FFT_VALID | FFT_ARCHIVE | FFT_DECODE,
		4, { 0x41, 0x41, 0x48, 0x53 }, // "AAHS" / "SHAA"
		0, MinusString, MinusString, "NintendoWare Shader Source Archive (SHARC)" },

	// FF_SHARCFB = 278 (NintendoWare Shader Binary Archive)
	{ FF_SHARCFB, 0, 0, "SHARCFB", ".sharcfb", ".sharcfb", ".sharcfb",
		FFT_VALID | FFT_ARCHIVE | FFT_DECODE, 4, { 0x42, 0x41, 0x48, 0x53 }, // "BAHS" / "SHAB"
		0, MinusString, MinusString, "NintendoWare Shader Binary Archive (SHARCFB)" },

	// FF_VFXB = 279 (NintendoWare Particle Effect Archive)
	{ FF_VFXB, FF_VFXB, 0, "VFXB", ".ptcl", ".ptcl", ".ptcl",
		FFT_VALID | FFT_ARCHIVE | FFT_CUT | FFT_DECODE | FFT_EXTRACT, 4,
		{ 0x56, 0x46, 0x58, 0x42 }, // "VFXB"
		0, MinusString, MinusString,
		"NintendoWare Particle Effect Archive (VFXB / .ptcl / .eset)" },

	// FF_BEA = 280 (Nintendo EAD Bezel Engine Archive)
	{ FF_BEA, FF_BEA, 0, "BEA", ".bea", ".szs", ".bea",
		FFT_VALID | FFT_ARCHIVE | FFT_CUT | FFT_DECODE | FFT_EXTRACT, 4, { 'S', 'C', 'N', 'E' }, 0,
		MinusString, MinusString,
		"Nintendo EAD Bezel Engine Archive (.bea / .nx.bea, WarioWare/Mario Party)" },

	// FF_RSTB = 281 (Nintendo Switch Resource Size Table)
	{ FF_RSTB, 0, 0, "RSTB", ".rstb", ".rstb", ".rstb", FFT_VALID | FFT_DECODE, 4,
		{ 'R', 'S', 'T', 'B' }, 0, MinusString, MinusString,
		"Nintendo Switch Resource Size Table (.rstb, BOTW/TOTK)" },

	// FF_WTB = 282 (Nintendo Switch Texture Archive)
	{ FF_WTB, 0, 0, "WTB", ".wta", ".wta", ".wtb", FFT_VALID | FFT_ARCHIVE | FFT_DECODE, 3,
		{ 'W', 'T', 'B' }, 0, MinusString, MinusString,
		"Nintendo Switch Texture Archive (.wta / .wtb, texture headers + image data)" },

	// FF_TRPAK = 283 (Nintendo Switch "tr Package" FlatBuffers archive). No magic bytes exist
	// at all (it's a bare FlatBuffers root table) -- recognized by extension, same convention
	// as the other magic-less FF_* entries above (magic_len 0).
	{ FF_TRPAK, 0, 0, "TRPAK", ".trpak", ".trpak", ".trpak",
		FFT_VALID | FFT_ARCHIVE | FFT_DECODE | FFT_EXTRACT, 0, { 0 }, // no magic
		0, MinusString, MinusString, "Nintendo Switch tr Package FlatBuffers archive (TRPAK)" },

	// FF_NUSHDB = 284 (Bandai Namco SSBH compiled shader container). Shares the
	// same "SSBH"/"HBSS" container magic as FF_NUMSHB at offset 0 -- the two are
	// told apart by the sub-magic at offset 0x10 ("RDHS"/"SHDR" vs "HSEM"/"MESH"),
	// same as the extension-first dispatch NUMSHB's own extractor already uses.
	{ FF_NUSHDB, FF_NUSHDB, 0, "NUSHDB", ".nushdb", ".szs", ".nushdb",
		FFT_VALID | FFT_CUT | FFT_DECODE, 4, { 0x53, 0x53, 0x42, 0x48 }, // "SSBH"
		0, MinusString, MinusString, "Bandai Namco SSBH compiled shader container (NUSHDB)" },

	// FF_NUMATB = 285 (Bandai Namco SSBH material container). Shares the same
	// "SSBH"/"HBSS" container magic as FF_NUMSHB/FF_NUSHDB at offset 0 -- told
	// apart by the sub-magic at offset 0x10 ("LTAM"/"MATL"), same convention.
	{ FF_NUMATB, FF_NUMATB, 0, "NUMATB", ".numatb", ".szs", ".numatb",
		FFT_VALID | FFT_CUT | FFT_DECODE, 4, { 0x53, 0x53, 0x42, 0x48 }, // "SSBH"
		0, MinusString, MinusString, "Bandai Namco SSBH material container (NUMATB)" },

	// FF_NUSKTB = 286 (Bandai Namco SSBH skeleton). Shares the same "SSBH"/
	// "HBSS" container magic as the other SSBH formats above -- told apart by
	// the sub-magic at offset 0x10 ("LEKS"/"SKEL").
	{ FF_NUSKTB, FF_NUSKTB, 0, "NUSKTB", ".nusktb", ".szs", ".nusktb",
		FFT_VALID | FFT_CUT | FFT_DECODE, 4, { 0x53, 0x53, 0x42, 0x48 }, // "SSBH"
		0, MinusString, MinusString, "Bandai Namco SSBH skeleton (NUSKTB)" },

	// FF_NUFXLB = 287 (Bandai Namco SSBH shader-effects library). Shares the
	// same "SSBH"/"HBSS" container magic as the other SSBH formats above --
	// told apart by the sub-magic at offset 0x10 ("XFUN"/"NUFX").
	{ FF_NUFXLB, FF_NUFXLB, 0, "NUFXLB", ".nufxlb", ".szs", ".nufxlb",
		FFT_VALID | FFT_CUT | FFT_DECODE, 4, { 0x53, 0x53, 0x42, 0x48 }, // "SSBH"
		0, MinusString, MinusString, "Bandai Namco SSBH shader-effects library (NUFXLB)" },

	// FF_NUMDLB = 288 (Bandai Namco SSBH model descriptor). Shares the same
	// "SSBH"/"HBSS" container magic as the other SSBH formats above -- told
	// apart by the sub-magic at offset 0x10 ("LDOM"/"MODL").
	{ FF_NUMDLB, FF_NUMDLB, 0, "NUMDLB", ".numdlb", ".szs", ".numdlb",
		FFT_VALID | FFT_CUT | FFT_DECODE, 4, { 0x53, 0x53, 0x42, 0x48 }, // "SSBH"
		0, MinusString, MinusString, "Bandai Namco SSBH model descriptor (NUMDLB)" },

	// FF_NUHLPB = 289 (Bandai Namco SSBH helper-bone constraints). Shares the
	// same "SSBH"/"HBSS" container magic as the other SSBH formats above --
	// told apart by the sub-magic at offset 0x10 ("BPLH"/"HLPB").
	{ FF_NUHLPB, FF_NUHLPB, 0, "NUHLPB", ".nuhlpb", ".szs", ".nuhlpb",
		FFT_VALID | FFT_CUT | FFT_DECODE, 4, { 0x53, 0x53, 0x42, 0x48 }, // "SSBH"
		0, MinusString, MinusString, "Bandai Namco SSBH helper-bone constraints (NUHLPB)" },

	// FF_NULSTB = 290 (Bandai Namco SSBH file-name list). Shares the same
	// "SSBH"/"HBSS" container magic as the other SSBH formats above -- told
	// apart by the sub-magic at offset 0x10 ("TSLN"/"NLST").
	{ FF_NULSTB, FF_NULSTB, 0, "NULSTB", ".nulstb", ".szs", ".nulstb",
		FFT_VALID | FFT_CUT | FFT_DECODE, 4, { 0x53, 0x53, 0x42, 0x48 }, // "SSBH"
		0, MinusString, MinusString, "Bandai Namco SSBH file-name list (NULSTB)" },

	// FF_NURPDB = 291 (Bandai Namco SSBH render-pass data). Shares the same
	// "SSBH"/"HBSS" container magic as the other SSBH formats above -- told
	// apart by the sub-magic at offset 0x10 ("DPRN"/"NRPD").
	{ FF_NURPDB, FF_NURPDB, 0, "NURPDB", ".nurpdb", ".szs", ".nurpdb",
		FFT_VALID | FFT_CUT | FFT_DECODE, 4, { 0x53, 0x53, 0x42, 0x48 }, // "SSBH"
		0, MinusString, MinusString, "Bandai Namco SSBH render-pass data (NURPDB)" },

	// FF_NUANMB = 292 (Bandai Namco SSBH skeletal/material animation). Shares
	// the same "SSBH"/"HBSS" container magic as the other SSBH formats above
	// -- told apart by the sub-magic at offset 0x10 ("MINA"/"ANIM").
	{ FF_NUANMB, FF_NUANMB, 0, "NUANMB", ".nuanmb", ".szs", ".nuanmb",
		FFT_VALID | FFT_CUT | FFT_DECODE, 4, { 0x53, 0x53, 0x42, 0x48 }, // "SSBH"
		0, MinusString, MinusString, "Bandai Namco SSBH skeletal/material animation (NUANMB)" },

	// FF_NTTF = 293 (Nintendo DS / DSi manual texture)
	{ FF_NTTF, 0, 0, "NTTF", ".nttf", ".nttf", ".nttf", FFT_VALID | FFT_GRAPHIC | FFT_DECODE, 0,
		{ 0 }, 0, MinusString, MinusString, "Nintendo DS / DSi manual texture (.nttf / .bnttf)" },

	// FF_MPBIN = 294 (Hudson Soft Mario Party Archive)
	{ FF_MPBIN, FF_MPBIN, 0, "MPBIN", ".bin", ".bin", ".bin",
		FFT_VALID | FFT_ARCHIVE | FFT_CUT | FFT_DECODE | FFT_EXTRACT, 0, { 0 }, 0, MinusString,
		MinusString, "Hudson Soft Mario Party Archive (.bin / .mpb, Mario Party 4-8)" },

	// FF_ATB = 295 (Hudson Soft Animation Texture Bank)
	{ FF_ATB, FF_ATB, 0, "ATB", ".atb", ".atb", ".atb",
		FFT_VALID | FFT_ARCHIVE | FFT_CUT | FFT_DECODE | FFT_EXTRACT, 0, { 0 }, 0, MinusString,
		MinusString, "Hudson Soft Animation Texture Bank (.atb, Mario Party 4-8)" },

	// FF_PTD = 296 (Hudson Soft DSP Audio Archive)
	{ FF_PTD, FF_PTD, 0, "PTD", ".ptd", ".ptd", ".ptd",
		FFT_VALID | FFT_ARCHIVE | FFT_CUT | FFT_DECODE | FFT_EXTRACT, 0, { 0 }, 0, MinusString,
		MinusString, "Hudson Soft DSP ADPCM Audio Archive (.ptd / .pdt, Mario Party 4-8)" },

	// FF_HBDF = 297 (Hudson Soft Nitro 3D Model)
	{ FF_HBDF, FF_HBDF, 0, "HBDF", ".hbdf", ".hbdf", ".hbdf",
		FFT_VALID | FFT_ARCHIVE | FFT_CUT | FFT_DECODE | FFT_EXTRACT, 4, { 'H', 'B', 'D', 'F' }, 0,
		MinusString, MinusString, "Hudson Soft Nitro 3D Model (.hbdf / .hsdf, Mario Party DS)" },

	// FF_LZBIN = 298 (Hudson Soft Nitro Compressed Archive)
	{ FF_LZBIN, FF_LZBIN, 0, "LZBIN", ".bin", ".bin", ".bin",
		FFT_VALID | FFT_ARCHIVE | FFT_CUT | FFT_DECODE | FFT_EXTRACT, 0, { 0 }, 0, MinusString,
		MinusString, "Hudson Soft Nitro Compressed Archive (.bin / .lzbin, Mario Party DS)" },

	// FF_SHDVAR = 299 (NintendoWare Layout Shader Variation Table)
	{ FF_SHDVAR, FF_SHDVAR, 0, "SHDVAR", ".shdvartbl", ".shdvartbl", ".shdvartbl",
		FFT_VALID | FFT_DECODE, 0, { 0 }, 0, MinusString, MinusString,
		"NintendoWare Layout Shader Variation Table (.shdvartbl / .svt)" },

	// FF_DDS = 300 (DirectDraw Surface texture)
	{ FF_DDS, 0, 0, "DDS", ".dds", ".dds", ".dds",
		FFT_VALID | FFT_GRAPHIC | FFT_DECODE | FFT_ENCODE, 4, { 'D', 'D', 'S', ' ' }, 0,
		MinusString, MinusString, "DirectDraw Surface texture (.dds)" },

	// FF_ASTC = 301 (Adaptive Scalable Texture Compression)
	{ FF_ASTC, 0, 0, "ASTC", ".astc", ".astc", ".astc",
		FFT_VALID | FFT_GRAPHIC | FFT_DECODE | FFT_ENCODE, 4, { 0x13, 0xab, 0xa1, 0x5c }, 0,
		MinusString, MinusString, "Adaptive Scalable Texture Compression (.astc)" },

	// FF_EFFN = 302 (Bandai Namco Effect File)
	{ FF_EFFN, FF_EFFN, 0, "EFFN", ".eff", ".eff", ".eff",
		FFT_VALID | FFT_ARCHIVE | FFT_CUT | FFT_DECODE | FFT_EXTRACT, 4, { 'E', 'F', 'F', 'N' }, 0,
		MinusString, MinusString, "Bandai Namco Effect File (.eff / .effn, Super Smash Bros)" },

	// FF_XB = 303 (Nd Cube Binary XML)
	{ FF_XB, FF_XB, 0, "XB", ".xml", ".xml", ".xml", FFT_VALID | FFT_DECODE, 2, { 'X', 'B' }, 0,
		MinusString, MinusString, "Nd Cube Binary XML (.xml / XB, Mario Party 10 / Wii Party U)" },

	// FF_MPMESS = 304 (Mario Party GCN/Wii Message File)
	{ FF_MPMESS, FF_MPMESS, 0, "MPMESS", ".dat", ".dat", ".dat",
		FFT_VALID | FFT_ARCHIVE | FFT_CUT | FFT_DECODE | FFT_EXTRACT, 0, { 0 }, 0, MinusString,
		MinusString, "Mario Party GCN/Wii Message File (.dat, board.dat / mini.dat)" },

	// FF_MPBOARD = 305 (Mario Party Board Data)
	{ FF_MPBOARD, FF_MPBOARD, 0, "MPBOARD", ".bin", ".bin", ".bin", FFT_VALID | FFT_DECODE, 0,
		{ 0 }, 0, MinusString, MinusString,
		"Mario Party Board Data (.bin GC/Wii 4-8, .csv SMP Switch, .xml MP10 Wii U MasuData)" },

	// FF_BGLPBD = 306 (AGL Light Probe Data)
	{ FF_BGLPBD, FF_BGLPBD, 0, "BGLPBD", ".bglpbd", ".szs", ".bglpbd",
		FFT_VALID | FFT_CUT | FFT_DECODE | FFT_ENCODE, 4, { 'A', 'A', 'M', 'P' }, 0, MinusString,
		MinusString, "AGL Light Probe Data (.bglpbd / glpbd)" },

	// FF_J3DBMD = 307 (Nintendo GameCube/Wii Binary Model)
	{ FF_J3DBMD, FF_J3DBMD, 0, "J3DBMD", ".bmd", ".szs", ".bmd", FFT_VALID | FFT_CUT | FFT_DECODE,
		8, { 0x4a, 0x33, 0x44, 0x32, 0x62, 0x6d, 0x64, 0x33 }, // "J3D2bmd3"
		0, MinusString, MinusString,
		"Nintendo GameCube/Wii binary model (J3D BMD, SuperBMD-compatible)" },

	// FF_J3DBDL = 308 (Nintendo GameCube/Wii Binary Display List)
	{ FF_J3DBDL, FF_J3DBDL, 0, "J3DBDL", ".bdl", ".szs", ".bdl", FFT_VALID | FFT_CUT | FFT_DECODE,
		8, { 0x4a, 0x33, 0x44, 0x32, 0x62, 0x64, 0x6c, 0x34 }, // "J3D2bdl4"
		0, MinusString, MinusString,
		"Nintendo GameCube/Wii binary display list (J3D BDL, SuperBMD-compatible)" },

	// FF_XMB = 309 (Smash XMB material/LOD metadata)
	{ FF_XMB, FF_XMB, 0, "XMB", ".xmb", ".szs", ".xmb", FFT_VALID | FFT_CUT | FFT_DECODE, 4,
		{ 0x58, 0x4d, 0x42, 0x20 }, // "XMB "
		0, MinusString, MinusString, "Smash XMB material/LOD metadata (.xmb)" },

	// FF_ADJB = 310 (Smash mesh triangle adjacency; no magic, extension-keyed)
	{ FF_ADJB, FF_ADJB, 0, "ADJB", ".adjb", ".szs", ".adjb", FFT_VALID | FFT_CUT | FFT_DECODE, 0,
		{ 0 }, 0, MinusString, MinusString, "Smash mesh triangle adjacency (model.adjb)" },

	// FF_FEDMODEL = 311 (Next Level Games model container)
	{ FF_FEDMODEL, FF_FEDMODEL, 0, "FEDMODEL", ".fedmodel", ".szs", ".fedmodel",
		FFT_VALID | FFT_CUT | FFT_DECODE, 4, { 'F', 'E', 'D', 'M' }, 0, MinusString, MinusString,
		"Next Level Games model container (.fedmodel / FEDM)" },

	// FF_FEDTEX = 312 (Next Level Games texture container)
	{ FF_FEDTEX, FF_FEDTEX, 0, "FEDTEX", ".fedtex", ".szs", ".fedtex",
		FFT_VALID | FFT_CUT | FFT_DECODE, 4, { 'F', 'E', 'D', 'T' }, 0, MinusString, MinusString,
		"Next Level Games texture container (.fedtex / FEDT)" },

	// FF_FEDSKEL = 313 (Next Level Games skeleton container)
	{ FF_FEDSKEL, FF_FEDSKEL, 0, "FEDSKEL", ".fedskel", ".szs", ".fedskel",
		FFT_VALID | FFT_CUT | FFT_DECODE, 4, { 'F', 'E', 'D', 'S' }, 0, MinusString, MinusString,
		"Next Level Games skeleton container (.fedskel / FEDS)" },

	// FF_SANIM = 314 (Mario Strikers skeleton animation; chunk-walked, extension-keyed)
	{ FF_SANIM, FF_SANIM, 0, "SANIM", ".sanim", ".szs", ".sanim",
		FFT_VALID | FFT_ARCHIVE | FFT_CUT | FFT_DECODE | FFT_EXTRACT, 0, { 0 }, 0, MinusString,
		MinusString, "Mario Strikers skeleton animation (.sanim)" },

	// FF_RZPK = 315 (Mario Party 3DS compressed archive, MPLibrary 3DS/ZDAT.cs)
	{ FF_RZPK, FF_RZPK, 0, "RZPK", ".rzpk", ".szs", ".rzpk",
		FFT_VALID | FFT_ARCHIVE | FFT_EXTRACT | FFT_CREATE, 4, { 'R', 'Z', 'P', 'K' }, 0,
		MinusString, MinusString,
		"Mario Party 3DS compressed archive (.rzpk / RZPK, zlib members)" },

	// FF_TTMODEL = 316 (TT Games NTT engine model)
	{ FF_TTMODEL, FF_TTMODEL, 0, "TTMODEL", ".model", ".glb", ".model",
		FFT_VALID | FFT_CUT | FFT_DECODE, 0, { 0 }, 0, MinusString, MinusString,
		"TT Games NTT engine model (.model, LEGO Star Wars: The Skywalker Saga)" },

	// FF_CSB = 317 (Paper Mario collision scene)
	{ FF_CSB, FF_CSB, 0, "CSB", ".csb", ".glb", ".csb",
		FFT_VALID | FFT_CUT | FFT_DECODE | FFT_ENCODE, 0, { 0 }, 0, MinusString, MinusString,
		"Paper Mario collision scene (TTYD Switch / Origami King LE, Color Splash BE)" },

	// FF_CTB = 318 (Paper Mario collision search table)
	{ FF_CTB, FF_CTB, 0, "CTB", ".ctb", ".txt", ".ctb", FFT_VALID | FFT_CUT | FFT_DECODE, 0, { 0 },
		0, MinusString, MinusString,
		"Paper Mario collision search table (octree over the .csb triangles)" },

	// FF_LMMDL = 319 (Luigi's Mansion actor model)
	{ FF_LMMDL, FF_LMMDL, 0, "LMMDL", ".mdl", ".glb", ".mdl",
		FFT_VALID | FFT_CUT | FFT_DECODE | FFT_ENCODE, 4, { 0x04, 0xb4, 0x00, 0x00 }, 0,
		MinusString, MinusString, "Luigi's Mansion actor model (.mdl, GameCube)" },

	// FF_LMBIN = 320 (Luigi's Mansion room model)
	{ FF_LMBIN, FF_LMBIN, 0, "LMBIN", ".bin", ".glb", ".bin",
		FFT_VALID | FFT_CUT | FFT_DECODE | FFT_ENCODE, 0, { 0 }, 0, MinusString, MinusString,
		"Luigi's Mansion room model (.bin version 2, GameCube)" },

	// FF_PIKMOD = 321 (Pikmin 1 model)
	{ FF_PIKMOD, FF_PIKMOD, 0, "PIKMOD", ".mod", ".glb", ".mod",
		FFT_VALID | FFT_CUT | FFT_DECODE | FFT_ENCODE, 0, { 0 }, 0, MinusString, MinusString,
		"Pikmin 1 model (.mod chunked, GameCube)" },

	// FF_PIKARC = 322 (Pikmin 1 archive pair)
	{ FF_PIKARC, FF_PIKARC, 0, "PIKARC", ".dir", ".szs", ".dir",
		FFT_VALID | FFT_ARCHIVE | FFT_EXTRACT | FFT_CREATE, 0, { 0 }, 0, MinusString, MinusString,
		"Pikmin 1 archive pair (.arc data + .dir index, GameCube)" },

	// FF_WWRSC = 323 (Wario World resource container)
	{ FF_WWRSC, FF_WWRSC, 0, "WWRSC", ".rsc", ".szs", ".rsc",
		FFT_VALID | FFT_ARCHIVE | FFT_EXTRACT | FFT_CREATE, 0, { 0 }, 0, MinusString, MinusString,
		"Wario World resource container (.rsc, GameCube)" },

	// FF_LMJMP = 324 (Luigi's Mansion parameter table)
	{ FF_LMJMP, FF_LMJMP, 0, "LMJMP", ".jmp", ".txt", ".jmp",
		FFT_VALID | FFT_CUT | FFT_DECODE | FFT_ENCODE, 0, { 0 }, 0, MinusString, MinusString,
		"Luigi's Mansion parameter table (.jmp, GameCube)" },

	// FF_LMKEY = 325 (Luigi's Mansion skeletal animation)
	{ FF_LMKEY, FF_LMKEY, 0, "LMKEY", ".key", ".txt", ".key",
		FFT_VALID | FFT_CUT | FFT_DECODE | FFT_ENCODE, 0, { 0 }, 0, MinusString, MinusString,
		"Luigi's Mansion skeletal animation (.key, GameCube)" },

	// FF_LMTMB = 326 (Luigi's Mansion fade-effect timing)
	{ FF_LMTMB, FF_LMTMB, 0, "LMTMB", ".tmb", ".txt", ".tmb",
		FFT_VALID | FFT_CUT | FFT_DECODE | FFT_ENCODE, 0, { 0 }, 0, MinusString, MinusString,
		"Luigi's Mansion fade-effect timing (.tmb, GameCube)" },

	// FF_LMGEB = 327 (Luigi's Mansion sprite data)
	{ FF_LMGEB, FF_LMGEB, 0, "LMGEB", ".geb", ".txt", ".geb",
		FFT_VALID | FFT_CUT | FFT_DECODE | FFT_ENCODE, 0, { 0 }, 0, MinusString, MinusString,
		"Luigi's Mansion sprite data (.geb, GameCube)" },

	// FF_LMSLK = 328 (Luigi's Mansion shape animation)
	{ FF_LMSLK, FF_LMSLK, 0, "LMSLK", ".slk", ".txt", ".slk", FFT_VALID | FFT_CUT | FFT_DECODE, 0,
		{ 0 }, 0, MinusString, MinusString, "Luigi's Mansion shape animation (.slk, GameCube)" },

	// FF_LMSLS = 329 (Luigi's Mansion morph data)
	{ FF_LMSLS, FF_LMSLS, 0, "LMSLS", ".sls", ".txt", ".sls", FFT_VALID | FFT_CUT | FFT_DECODE, 0,
		{ 0 }, 0, MinusString, MinusString, "Luigi's Mansion morph data (.sls, GameCube)" },

	// FF_WWMODEL = 330 (Wario World static/rigged/map model)
	{ FF_WWMODEL, FF_WWMODEL, 0, "WWMODEL", ".ww_static_model", ".glb", ".ww_static_model",
		FFT_VALID | FFT_CUT | FFT_DECODE | FFT_ENCODE, 0, { 0 }, 0, MinusString, MinusString,
		"Wario World static/rigged/map model (GameCube)" },

	// FF_GFMODEL = 331 (Game Freak 3DS model, SPICA GFModel)
	{ FF_GFMODEL, FF_GFMODEL, 0, "GFMODEL", ".gfmodel", ".glb", ".gfmodel",
		FFT_VALID | FFT_CUT | FFT_DECODE, 4, { 0x17, 0x21, 0x12, 0x15 }, // 0x15122117 LE
		0, MinusString, MinusString,
		"Game Freak 3DS model (.gfmodel / 0x15122117, Pokemon X/Y/ORAS)" },

	// FF_GFTEX = 332 (Game Freak 3DS texture, SPICA GFTexture)
	{ FF_GFTEX, FF_GFTEX, 0, "GFTEX", ".gftex", ".png", ".gftex",
		FFT_VALID | FFT_GRAPHIC | FFT_CUT | FFT_DECODE, 4,
		{ 0x13, 0x12, 0x04, 0x15 }, // 0x15041213 LE
		0, MinusString, MinusString, "Game Freak 3DS texture (.gftex / 0x15041213)" },

	// FF_GFMOT = 333 (Game Freak 3DS motion, SPICA GFMotion)
	{ FF_GFMOT, FF_GFMOT, 0, "GFMOT", ".gfmot", ".txt", ".gfmot", FFT_VALID | FFT_CUT | FFT_DECODE,
		4, { 0x00, 0x00, 0x06, 0x00 }, // 0x00060000 LE
		0, MinusString, MinusString, "Game Freak 3DS motion (.gfmot / 0x00060000)" },

	// FF_GFMPACK = 334 (Game Freak model pack, SPICA GFModelPack)
	{ FF_GFMPACK, FF_GFMPACK, 0, "GFMPACK", ".gfpack", ".szs", ".gfpack",
		FFT_VALID | FFT_ARCHIVE | FFT_CUT | FFT_DECODE | FFT_EXTRACT, 4,
		{ 0x00, 0x00, 0x01, 0x00 }, // 0x00010000 LE
		0, MinusString, MinusString, "Game Freak model pack (.gfpack / 0x00010000)" },

	// FF_GFPKG = 335 (Game Freak Gen6/Gen7 package, SPICA GFPackage)
	// No magic: 2 uppercase ASCII bytes + offset table (see IsGFPackage).
	{ FF_GFPKG, FF_GFPKG, 0, "GFPKG", ".gfpkg", ".szs", ".gfpkg",
		FFT_VALID | FFT_ARCHIVE | FFT_CUT | FFT_DECODE | FFT_EXTRACT, 0, { 0 }, 0, MinusString,
		MinusString, "Game Freak Gen6/Gen7 package (.gfpkg)" },

	// FF_GFLX = 336 (Game Freak GFLXPack archive, SPICA GFLXPack)
	{ FF_GFLX, FF_GFLX, 0, "GFLX", ".gflxpack", ".szs", ".gflxpack",
		FFT_VALID | FFT_ARCHIVE | FFT_CUT | FFT_DECODE | FFT_EXTRACT, 8,
		{ 'G', 'F', 'L', 'X', 'P', 'A', 'C', 'K' }, 0, MinusString, MinusString,
		"Game Freak GFLXPack archive (.gflxpack / GFLXPACK)" },

	// FF_GF1MOT = 337 (Game Freak XY/ORAS motion pack, SPICA GF1MotionPack)
	// No magic: validated offset table (see IsGF1Motion).
	{ FF_GF1MOT, FF_GF1MOT, 0, "GF1MOT", ".gf1mot", ".txt", ".gf1mot",
		FFT_VALID | FFT_CUT | FFT_DECODE, 0, { 0 }, 0, MinusString, MinusString,
		"Game Freak XY/ORAS motion pack (.gf1mot)" },

	// FF_MTMOD = 338 (Capcom MT Framework Mobile model, SPICA MTModel)
	{ FF_MTMOD, FF_MTMOD, 0, "MTMOD", ".mtmod", ".glb", ".mod", FFT_VALID | FFT_CUT | FFT_DECODE, 4,
		{ 'M', 'O', 'D', 0 }, 0, MinusString, MinusString,
		"Capcom MT Framework Mobile model (.mod / MOD\\0, 3DS)" },

	// FF_MTTEX = 339 (Capcom MT Framework Mobile texture, SPICA MTTexture)
	{ FF_MTTEX, FF_MTTEX, 0, "MTTEX", ".mttex", ".png", ".tex",
		FFT_VALID | FFT_GRAPHIC | FFT_CUT | FFT_DECODE | FFT_ENCODE, 4, { 'T', 'E', 'X', 0 }, 0, MinusString,
		MinusString, "Capcom MT Framework Mobile texture (.tex / TEX\\0, 3DS)" },

	// FF_MTMRL = 340 (Capcom MT Framework Mobile materials, SPICA MTMaterials)
	{ FF_MTMRL, FF_MTMRL, 0, "MTMRL", ".mrl", ".txt", ".mrl", FFT_VALID | FFT_CUT | FFT_DECODE, 4,
		{ 'M', 'R', 'L', 0 }, 0, MinusString, MinusString,
		"Capcom MT Framework Mobile materials (.mrl / MRL)" },

	// FF_MTMFX = 341 (Capcom MT Framework Mobile shader effects, SPICA MTShaderEffects)
	{ FF_MTMFX, FF_MTMFX, 0, "MTMFX", ".mfx", ".txt", ".mfx", FFT_VALID | FFT_CUT | FFT_DECODE, 4,
		{ 'M', 'F', 'X', 0 }, 0, MinusString, MinusString,
		"Capcom MT Framework Mobile shader effects (.mfx / MFX)" },

	// FF_MBN = 342 (ModelBinary companion buffers, SPICA MBn)
	// No magic: validated descriptor chain (see IsMBN).
	{ FF_MBN, FF_MBN, 0, "MBN", ".mbn", ".glb", ".mbn", FFT_VALID | FFT_CUT | FFT_DECODE, 0, { 0 },
		0, MinusString, MinusString, "ModelBinary companion buffers (.mbn)" },

	// FF_IPK = 343 (Ubisoft UbiArt IPK archive)
	{ FF_IPK, FF_IPK, 0, "IPK", ".ipk", ".szs", ".ipk",
		FFT_VALID | FFT_ARCHIVE | FFT_CUT | FFT_DECODE | FFT_EXTRACT, 4, { 0x50, 0xec, 0x12, 0xba },
		0, MinusString, MinusString,
		"Ubisoft UbiArt IPK archive (.ipk; Just Dance, Rayman Origins/Legends)" },

	// FF_CS_DCT = 344 (Chicken Shoot DCT stage archive)
	{ FF_CS_DCT, FF_CS_DCT, 0, "CS_DCT", ".dct", ".szs", ".dct",
		FFT_VALID | FFT_ARCHIVE | FFT_CUT | FFT_DECODE | FFT_EXTRACT, 0, { 0 }, 0, MinusString,
		MinusString, "Chicken Shoot DCT Stage Archive (.dct; Wii/PC)" },

	// FF_DSP = 345 (Nintendo GameCube/Wii DSP-ADPCM audio)
	{ FF_DSP, FF_DSP, 0, "DSP", ".dsp", ".wav", ".dsp", FFT_VALID | FFT_CUT | FFT_DECODE, 0, { 0 },
		0, MinusString, MinusString, "Nintendo GameCube/Wii DSP-ADPCM audio stream (.dsp)" },

	// FF_HUFF = 346 (Nintendo Huffman-compressed file)
	{ FF_HUFF, 0, 0, "HUFF", ".huff", ".szs", ".huff", FFT_VALID | FFT_COMPRESS | FFT_TRACK, 1,
		{ 0x28 }, 0, MinusString, MinusString,
		"Nintendo Huffman-compressed file (4-bit or 8-bit, GBA BIOS style)" },

	// FF_ZMB = 347 (Konami Bemani skinned character/prop model)
	{ FF_ZMB, FF_ZMB, 0, "ZMB", ".bin", ".bin", ".bin", FFT_VALID | FFT_DECODE, 0, { 0 }, 0,
		MinusString, MinusString,
		"Konami Bemani skinned character/prop model (.bin, Dance Dance Revolution: Winx Club)" },

	// FF_PK2 = 348 (Nordcurrent BigFile multi-part archive)
	{ FF_PK2, FF_PK2, 0, "PK2", ".pk2", ".pk2", ".pk2", FFT_VALID | FFT_DECODE | FFT_ENCODE, 0,
		{ 0 }, 0, MinusString, MinusString,
		"Nordcurrent BigFile multi-part archive (.pk2, 101-in-1 Party Megamix)" },

	// FF_MPT = 349 (Nordcurrent texture)
	{ FF_MPT, FF_MPT, 0, "MPT", ".mpt", ".mpt", ".mpt",
		FFT_VALID | FFT_GRAPHIC | FFT_DECODE | FFT_ENCODE, 4, { 0x4d, 0x50, 0x54, 0x20 }, 0,
		MinusString, MinusString, "Nordcurrent texture (.mpt, 101-in-1 Party Megamix)" },

	// FF_AFS = 350 (Sega/CRI AFS archive)
	// No magic bytes are registered here (see IsAFS() special-case check in
	// GetByMagicFF instead): claiming the "AFS\0" magic in this generic table
	// would route the file through the core SZS/passthrough archive loader,
	// which does not understand the AFS layout, before our own extractor
	// (wired by extension in wszst_cmd/formats.inc) gets a chance to run.
	{ FF_AFS, FF_AFS, 0, "AFS", ".afs", ".afs", ".afs", FFT_VALID | FFT_DECODE, 0, { 0 }, 0,
		MinusString, MinusString,
		"Sega/CRI AFS archive (.afs, Dragon Ball Z: Budokai Tenkaichi 3)" },

	// FF_THOR = 351 (Behaviour Interactive "Thor" resource package)
	// No magic bytes are registered here (see IsThorPkg() special-case check
	// in GetByMagicFF instead): the signature isn't at offset 0 and the
	// extension ".wii" would otherwise collide with generic handling, so
	// detection and dispatch (wszst_cmd/formats.inc) go by content + ext.
	{ FF_THOR, FF_THOR, 0, "THOR", ".wii", ".wii", ".wii", FFT_VALID | FFT_DECODE, 0, { 0 }, 0,
		MinusString, MinusString,
		"Behaviour Interactive \"Thor\" resource package (.wii, Phineas and Ferb: Quest for Cool "
		"Stuff)" },

	// FF_OPOONA_MOL = 352 (Opoona character manifest, reverse-engineered)
	// No magic bytes: a table of (offset,size,name) records (see
	// IsOpoonaMOL() in lib-opoona.c). Only the manifest/lookup structure is
	// understood; the offset field's exact runtime meaning is not.
	{ FF_OPOONA_MOL, FF_OPOONA_MOL, 0, "MOL", ".mol", ".txt", ".mol", FFT_VALID | FFT_DECODE,
		0, { 0 }, 0, MinusString, MinusString,
		"Opoona character manifest (.mol, Wii, ArtePiazza)" },

	// FF_OPOONA_MOT = 353 (Opoona skeletal animation clip, reverse-engineered)
	// No magic bytes: a validated header shape plus a bind-pose bone array
	// (see IsOpoonaMOT() in lib-opoona.c). Only the header and the static
	// bind-pose skeleton are decoded; any per-frame animation-curve data
	// that follows the bone array is NOT decoded (see lib-opoona.h).
	{ FF_OPOONA_MOT, FF_OPOONA_MOT, 0, "MOT", ".mot", ".txt", ".mot", FFT_VALID | FFT_DECODE,
		0, { 0 }, 0, MinusString, MinusString,
		"Opoona skeletal animation clip (.mot, Wii, ArtePiazza; bind pose only)" },

	// FF_TE_ZIP = 354 (T&E Soft "Super Swing Golf"/"We Love Golf" container)
	// Ordinary PKZIP local-file-header magic "PK\x03\x04": the game's .szip
	// files, and surprisingly its top-level .iff files too, are plain zlib-
	// deflate ZIP archives with no custom wrapper at all (see IsTEZip() and
	// DecodeTEZip() in lib-teszip.c). Confirmed byte-exact against a plain
	// Python zipfile.ZipFile() read on multiple samples.
	{ FF_TE_ZIP, FF_TE_ZIP, 0, "TE-ZIP", ".szip", ".txt", ".szip", FFT_VALID | FFT_DECODE, 0, { 0 },
		0, MinusString, MinusString,
		"T&E Soft ZIP container (.szip/.iff, Wii, Super Swing Golf / We Love Golf)" },

	// FF_G3RES = 355 (Sakura Wars: So Long, My Love "G3" resource-chunk tree)
	// Magic "GRO3" (.g3n/.g3r model files) or "GDEN" (.gdn/.gdr/.gde garden/
	// scene files, which wrap a nested GRO3 chunk among others). Generic
	// recursive tag/size/child-offset chunk tree, reverse-engineered from
	// scratch (see IsG3Res()/DecodeG3Res_Text() in lib-g3res.c); only the
	// container shell and one leaf sub-header (PVRT textures) are decoded,
	// mesh/animation/texel payloads are not.
	{ FF_G3RES, FF_G3RES, 0, "G3RES", ".g3n", ".txt", ".g3n", FFT_VALID | FFT_DECODE, 0, { 0 }, 0,
		MinusString, MinusString,
		"Sakura Wars \"G3\" resource-chunk tree (.g3n/.g3r/.gdn/.gdr/.gde, Wii)" },

	// FF_FPK = 356 (Traveller's Tales FPK resource package)
	// No magic bytes registered here (dispatch is by extension in
	// wszst_cmd/formats.inc, like FF_AFS): the real 0x1234567A LE magic at
	// offset 0 is checked structurally in ScanFPK() (lib-fpk.c), reverse
	// engineered from the retail "Bionicle Heroes" disc's DATA/files/audio/
	// *_ngc.fpk packages -- no public spec exists. Little-endian
	// (offset,size,name) entry table + tightly packed name string table;
	// payload is always raw (no compression observed in any sample).
	{ FF_FPK, FF_FPK, 0, "FPK", ".fpk", ".fpk", ".fpk", FFT_VALID | FFT_DECODE, 0, { 0 }, 0,
		MinusString, MinusString,
		"Traveller's Tales FPK resource package (.fpk, Bionicle Heroes)" },

	// FF_CHNK = 354 (Monster 4x4: Stunt Racer chunked container)
	// Magic "CHNK" plus a header size field confirmed byte-exact against
	// the real on-disk file size (see IsCHNK() in lib-monster4x4.c). Only
	// the top-level chunk table (tag/offset/size) is decoded; individual
	// chunk payloads (geometry, textures, audio, layout) are not.
	{ FF_CHNK, FF_CHNK, 0, "CHNK", ".d4c", ".txt", ".d4c", FFT_VALID | FFT_DECODE, 0, { 0 }, 0,
		MinusString, MinusString, "Monster 4x4: Stunt Racer chunked container (CHNK, Wii)" },

	// FF_MAGMA_FAT = 355 (Ubisoft Magma bigfile index)
	// Structural detection only (no fixed magic bytes): a tightly packed
	// run of self-offset/data-offset/data-size/path records that consumes
	// the whole file exactly (see IsMagmaFat() in lib-magma.c). Shared,
	// byte-identical, across Prince of Persia - Rival Swords, Cloudy with
	// a Chance of Meatballs and NCIS - Based on the TV Series.
	{ FF_MAGMA_FAT, FF_MAGMA_FAT, 0, "MAGMA-FAT", ".fat", ".txt", ".fat", FFT_VALID | FFT_DECODE, 0,
		{ 0 }, 0, MinusString, MinusString, "Ubisoft Magma bigfile index (.fat, Wii)" },

	// FF_MAGMA_BF = 356 (Ubisoft Magma self-indexed bigfile)
	// Magic "BIG\0" plus light header sanity. Despite the name this is the
	// Ubisoft Jade BigFile layout; it is extracted by lib-jadebig.c.
	{ FF_MAGMA_BF, FF_MAGMA_BF, 0, "MAGMA-BF", ".bf", ".txt", ".bf", FFT_VALID, 0, { 0 }, 0,
		MinusString, MinusString,
		"Ubisoft Jade/Magma self-indexed bigfile (.bf, Wii; extract with wszst x)" },

	// FF_VOICE_SONG = 357 (The Voice song script)
	// Plain-text XML, xmlns="zoe:Song". Decoded to a normalized manifest
	// of game-mode setups and performance events (see lib-thevoice.h).
	{ FF_VOICE_SONG, FF_VOICE_SONG, 0, "SONG", ".song", ".txt", ".song",
		FFT_VALID | FFT_DECODE, 0, { 0 }, 0, MinusString, MinusString,
		"The Voice song script (.song, Wii)" },

	// FF_VOICE_AMC = 358 (The Voice animesh catalogue)
	// Plain-text Lua-like "animeshcatalogue={...}" list of referenced
	// ".tas" animated-mesh scenes.
	{ FF_VOICE_AMC, FF_VOICE_AMC, 0, "AMC", ".amc", ".txt", ".amc", FFT_VALID | FFT_DECODE, 0,
		{ 0 }, 0, MinusString, MinusString, "The Voice animesh catalogue (.amc, Wii)" },

	// FF_VOICE_AMS = 359 (The Voice animesh sequence)
	// Plain-text Lua-like "animeshsequence={...}" list of timed ".tas"
	// placements.
	{ FF_VOICE_AMS, FF_VOICE_AMS, 0, "AMS", ".ams", ".txt", ".ams", FFT_VALID | FFT_DECODE, 0,
		{ 0 }, 0, MinusString, MinusString, "The Voice animesh sequence (.ams, Wii)" },

	// FF_VOICE_PALCAT = 360 (The Voice palette catalogue)
	// Plain-text Lua-like "palettecatalogue={...}" list of referenced
	// ".pal" raw-RGBA palettes.
	{ FF_VOICE_PALCAT, FF_VOICE_PALCAT, 0, "PALCAT", ".palcat", ".txt", ".palcat",
		FFT_VALID | FFT_DECODE, 0, { 0 }, 0, MinusString, MinusString,
		"The Voice palette catalogue (.palcat, Wii)" },

	// FF_VOICE_PALSEQ = 361 (The Voice palette sequence)
	// Plain-text Lua-like "palettesequence={...}" list of timed palette
	// index swaps.
	{ FF_VOICE_PALSEQ, FF_VOICE_PALSEQ, 0, "PALSEQ", ".palseq", ".txt", ".palseq",
		FFT_VALID | FFT_DECODE, 0, { 0 }, 0, MinusString, MinusString,
		"The Voice palette sequence (.palseq, Wii)" },

	// FF_DOGISLAND_WDS = 362 (The Dog Island WARDP dialogue table)
	// Confirmed interleaved offset/index table plus a raw string blob;
	// decoded to one text field per entry (see lib-dogisland.h).
	{ FF_DOGISLAND_WDS, FF_DOGISLAND_WDS, 0, "WDS", ".wds", ".txt", ".wds",
		FFT_VALID | FFT_DECODE, 0, { 0 }, 0, MinusString, MinusString,
		"The Dog Island WARDP dialogue table (.wds, Wii)" },

	// FF_DOGISLAND_WDB = 363 (The Dog Island offset/string table)
	// Confirmed fixed 24-byte record table with start/end string offsets.
	{ FF_DOGISLAND_WDB, FF_DOGISLAND_WDB, 0, "WDB", ".wdb", ".txt", ".wdb",
		FFT_VALID | FFT_DECODE, 0, { 0 }, 0, MinusString, MinusString,
		"The Dog Island offset/string table (.wdb, Wii)" },

	// FF_DOGISLAND_YOBJ = 364 (The Dog Island YOBJ model)
	// Bare or DUMY-wrapped "YOBJ" chunk; only the outer header is
	// decoded, the internal bone/mesh table is not reverse-engineered.
	{ FF_DOGISLAND_YOBJ, FF_DOGISLAND_YOBJ, 0, "YOBJ", ".ymg", ".txt", ".ymg",
		FFT_VALID | FFT_DECODE, 0, { 0 }, 0, MinusString, MinusString,
		"The Dog Island YOBJ model (.ymg/.ymm, Wii; internal table not decoded)" },

	// FF_DOGISLAND_PMS = 365 (The Dog Island EVNT event script)
	// Confirmed fixed header (magic + LE event id matching the filename);
	// the script bytecode body is not reverse-engineered.
	{ FF_DOGISLAND_PMS, FF_DOGISLAND_PMS, 0, "PMS", ".pms", ".txt", ".pms",
		FFT_VALID | FFT_DECODE, 0, { 0 }, 0, MinusString, MinusString,
		"The Dog Island EVNT event script (.pms, Wii; bytecode body not decoded)" },

	// FF_DOGISLAND_MTT = 366 (The Dog Island DUMY+POF0 container)
	// Also seen reused for ".ypc"/".pac"; only the outer DUMY+POF0 shell
	// is decoded, the packed pointer table is not reverse-engineered.
	{ FF_DOGISLAND_MTT, FF_DOGISLAND_MTT, 0, "MTT", ".mtt", ".txt", ".mtt",
		FFT_VALID | FFT_DECODE, 0, { 0 }, 0, MinusString, MinusString,
		"The Dog Island DUMY+POF0 pointer-fixup container (.mtt/.ypc/.pac, Wii; pointer table not "
		"decoded)" },

	// FF_DOGISLAND_CPRM = 367 (The Dog Island fixed float record table)
	// Fully confirmed big-endian header + 64-byte record layout.
	{ FF_DOGISLAND_CPRM, FF_DOGISLAND_CPRM, 0, "CPRM", ".cprm", ".txt", ".cprm",
		FFT_VALID | FFT_DECODE, 0, { 0 }, 0, MinusString, MinusString,
		"The Dog Island fixed float record table (.cprm, Wii)" },

	// FF_DOGISLAND_SCRIPT = 368 (The Dog Island script bytecode)
	// Covers ".efi"/".sci"/".qci"; structural header probe only, opcode
	// semantics are not reverse-engineered.
	{ FF_DOGISLAND_SCRIPT, FF_DOGISLAND_SCRIPT, 0, "EFI", ".efi", ".txt", ".efi",
		FFT_VALID | FFT_DECODE, 0, { 0 }, 0, MinusString, MinusString,
		"The Dog Island script bytecode (.efi/.sci/.qci, Wii; opcodes not decoded)" },

	// FF_DOGISLAND_MPQ = 369 (The Dog Island custom "MPQ" container)
	// Magic "MPQ\0" -- verified NOT to be Blizzard's MPQ format (which
	// uses "MPQ\x1A" and a different header layout). Outer header only.
	{ FF_DOGISLAND_MPQ, FF_DOGISLAND_MPQ, 0, "MPQ", ".mpq", ".txt", ".mpq",
		FFT_VALID | FFT_DECODE, 0, { 0 }, 0, MinusString, MinusString,
		"The Dog Island custom MPQ-like container (.mpq, Wii; NOT Blizzard MPQ, archive table not "
		"decoded)" },

	// FF_MURAMASA_FCMP = 370 (Muramasa FCMP compressed container)
	// Wraps ".mbs"/".ftx"/".esb"/".nsb"/".abf"/".nms"/".wbf"; a classic
	// Okumura-style LZSS scheme, fully decoded -- see lib-muramasa.h.
	{ FF_MURAMASA_FCMP, FF_MURAMASA_FCMP, 0, "FCMP", ".mbs", ".txt", ".mbs",
		FFT_VALID | FFT_DECODE, 0, { 0 }, 0, MinusString, MinusString,
		"Muramasa FCMP compressed container (.mbs/.ftx/.esb/.nsb/.abf/.nms/.wbf, Wii; LZSS, fully "
		"decoded)" },

	// FF_MURAMASA_OTB = 371 (Muramasa .otb table)
	// Confirmed header only, entry table not reverse-engineered.
	{ FF_MURAMASA_OTB, FF_MURAMASA_OTB, 0, "OTB", ".otb", ".txt", ".otb",
		FFT_VALID | FFT_DECODE, 0, { 0 }, 0, MinusString, MinusString,
		"Muramasa .otb table (Wii; header only, entry table not decoded)" },

	// FF_MURAMASA_NSI = 372 (Muramasa .nsi sound info table)
	// Confirmed header only, entry table not reverse-engineered.
	{ FF_MURAMASA_NSI, FF_MURAMASA_NSI, 0, "NSI", ".nsi", ".txt", ".nsi",
		FFT_VALID | FFT_DECODE, 0, { 0 }, 0, MinusString, MinusString,
		"Muramasa .nsi sound info table (Wii; header only, entry table not decoded)" },

	// FF_REDSTEEL2_ABE = 373 (Red Steel 2 Ubisoft "ABE" bigfile)
	// Confirmed 64-byte header only, directory-tree table not decoded.
	{ FF_REDSTEEL2_ABE, FF_REDSTEEL2_ABE, 0, "ABE", ".bbf", ".txt", ".bbf",
		FFT_VALID | FFT_DECODE, 0, { 0 }, 0, MinusString, MinusString,
		"Red Steel 2 Ubisoft ABE bigfile (.bbf/.BF, Wii; header only, directory table not "
		"decoded)" },

	// FF_REDSTEEL2_REL = 374 (Red Steel 2 / standard Nintendo REL module)
	// Full header + section table decode; relocation/import table bodies
	// not decoded.
	{ FF_REDSTEEL2_REL, FF_REDSTEEL2_REL, 0, "RELMOD", ".rel", ".txt", ".rel",
		FFT_VALID | FFT_DECODE, 0, { 0 }, 0, MinusString, MinusString,
		"Nintendo REL relocatable module (.rel, Wii/GC; header + section table decoded)" },

	// FF_ZACKWIKI_TM2 = 375 (Zack & Wiki PS2-ported TIM2 texture)
	// Standard PS2 TIM2 header + per-image header decoded; GS registers
	// and indexed pixel/palette data not decoded.
	{ FF_ZACKWIKI_TM2, FF_ZACKWIKI_TM2, 0, "TM2", ".tm2", ".txt", ".tm2",
		FFT_VALID | FFT_DECODE, 0, { 0 }, 0, MinusString, MinusString,
		"Zack & Wiki PS2-ported TIM2 texture (.tm2, Wii; GS pixel data not decoded)" },

	// FF_ZACKWIKI_PPG = 376 (Zack & Wiki pCMP zlib-compressed container)
	// Confirmed 16-byte BE header + zlib stream per block, verified by
	// clean zlib inflate against real samples; decompressed payload
	// contents not decoded.
	{ FF_ZACKWIKI_PPG, FF_ZACKWIKI_PPG, 0, "PPG", ".ppg", ".txt", ".ppg",
		FFT_VALID | FFT_DECODE, 0, { 0 }, 0, MinusString, MinusString,
		"Zack & Wiki pCMP zlib-compressed container (.ppg, Wii; decompressed payload not "
		"decoded)" },

	// FF_ZACKWIKI_TSB = 377 (Zack & Wiki sound bank)
	// Confirmed chunk-offset directory + tagged chunk headers (REV/DEL/
	// CHR/RND/TSB); per-record field layout not fully confirmed.
	{ FF_ZACKWIKI_TSB, FF_ZACKWIKI_TSB, 0, "TSB", ".tsb", ".txt", ".tsb",
		FFT_VALID | FFT_DECODE, 0, { 0 }, 0, MinusString, MinusString,
		"Zack & Wiki sound bank (.tsb, Wii; chunk directory decoded, record fields not fully "
		"decoded)" },

	// FF_ZACKWIKI_WHD = 378 (Zack & Wiki sound bank)
	// Same chunk-directory shape as .tsb (PROG/SPLT tagged chunks).
	{ FF_ZACKWIKI_WHD, FF_ZACKWIKI_WHD, 0, "WHD", ".whd", ".txt", ".whd",
		FFT_VALID | FFT_DECODE, 0, { 0 }, 0, MinusString, MinusString,
		"Zack & Wiki sound bank (.whd, Wii; chunk directory decoded, record fields not fully "
		"decoded)" },

	// FF_ZACKWIKI_MDS = 379 (Zack & Wiki MDSV resource/level container)
	// Structural probe only: magic + LOAD/MDFD tag presence.
	{ FF_ZACKWIKI_MDS, FF_ZACKWIKI_MDS, 0, "MDS", ".mds", ".txt", ".mds",
		FFT_VALID | FFT_DECODE, 0, { 0 }, 0, MinusString, MinusString,
		"Zack & Wiki MDSV resource/level container (.mds, Wii; header only, chunk body not "
		"decoded)" },

	// FF_ZACKWIKI_SSD = 380 (Zack & Wiki streamed ADPCM audio)
	// No confirmed magic/structure was found in any real sample;
	// extension-recognized only, same as The Dog Island's .sci/.qci.
	{ FF_ZACKWIKI_SSD, FF_ZACKWIKI_SSD, 0, "SSD", ".ssd", ".txt", ".ssd",
		FFT_VALID | FFT_DECODE, 0, { 0 }, 0, MinusString, MinusString,
		"Zack & Wiki streamed ADPCM audio (.ssd, Wii; NOT reverse-engineered, extension only)" },

	// FF_SAFECRACKER_TOC = 384 (Safecracker bigfile table-of-contents)
	// Little-endian fixed-slot record table: header carries a slot_count
	// and "LE" magic at offset 4, each 36-byte slot holds an id, a constant
	// 0xb067ebb2 tag, a size and an offset (redundantly repeated 3x) into
	// the paired .DAT; offsets are simply the running sum of prior sizes.
	// See IsSafecrackerTOC()/DecodeSafecrackerTOC() in lib-safecracker.c.
	// The .DAT payload itself is not decoded.
	{ FF_SAFECRACKER_TOC, FF_SAFECRACKER_TOC, 0, "TOC", ".TOC", ".txt", ".TOC",
		FFT_VALID | FFT_DECODE, 0, { 0 }, 0, MinusString, MinusString,
		"Safecracker bigfile table-of-contents (.TOC, Wii; indexes paired .DAT, payload not "
		"decoded)" },

	// FF_PAK_TATE = 385 (Go West! A Lucky Luke Adventure "TATE" media archive)
	// Magic "TATE" at offset 0, u32 LE total-file-size at +0x04 (validated
	// against the real file size), u32 LE entry count at +0x08. Fixed
	// 0x80-byte little-endian entry headers with no gap between an entry's
	// data and the next header (rounded up to 0x80); see IsPakTate()/
	// ScanPakTate() in lib-pak-tate.c. Cross-checked byte-exact against
	// three real .PAK samples of very different sizes; only the outer
	// table (name/offset/size) is decoded, per-item payload formats (the
	// undeciphered inner "tate" sub-header, and whatever follows it) are not.
	{ FF_PAK_TATE, FF_PAK_TATE, 0, "PAK-TATE", ".PAK", ".txt", ".PAK", FFT_VALID | FFT_DECODE, 0,
		{ 0 }, 0, MinusString, MinusString,
		"Go West! A Lucky Luke Adventure \"TATE\" media archive (.PAK, Wii)" },

	// FF_PF2_PIFF = 386 (Pony Friends 2 "FFIP" asset container)
	// Magic "FFIP" at offset 0, big-endian u32 body-size at +4 equal to
	// (file_size - 8) -- see IsPF2Piff()/DecodePF2Piff_Text() in
	// lib-pf2-piff.c. Confirmed byte-exact against six real .rbh samples
	// (both plain header files and *VRAM.rbh texel-data files) of very
	// different sizes. Only this 8-byte outer shell is decoded; the
	// original "byte-order-flipped RIFF/WAVE" hypothesis was refuted, and
	// the internal reflection-style record table is not understood well
	// enough to parse structurally, so it is not.
	{ FF_PF2_PIFF, FF_PF2_PIFF, 0, "PIFF", ".rbh", ".txt", ".rbh", FFT_VALID | FFT_DECODE, 0,
		{ 0 }, 0, MinusString, MinusString,
		"Pony Friends 2 \"FFIP\" asset container (.rbh, Wii; outer shell only)" },

	// FF_T3PK = 387 (Top Trumps - Doctor Who "T3PK4.00" resource pack)
	// Magic "T3PK4.00" (8 bytes) at offset 0, u32 BE entry count at +0x08,
	// fixed 40-byte BE entry table at fixed offset 0x40 -- see IsT3PK()/
	// DecodeT3PK_Text() in lib-t3pk.c. Only one real sample exists on the
	// disc (DATA/files/packwii.t3p); the (data_offset,data_size) pair of
	// each entry is confirmed (contiguous packing for ~85% of entries),
	// the remaining per-entry fields and an unindexed ~306 KB gap right
	// after the table are not understood -- see lib-t3pk.h for details.
	{ FF_T3PK, FF_T3PK, 0, "T3PK", ".t3p", ".txt", ".t3p", FFT_VALID | FFT_DECODE, 0, { 0 }, 0,
		MinusString, MinusString,
		"Top Trumps - Doctor Who \"T3PK4.00\" resource pack (.t3p, Wii)" },

	// FF_MERCURY_ZEN = 388 (Mercury Meltdown Revolution scene file)
	// Confirmed fixed "DAED" header plus a NUL-terminated source-path
	// string; the fields after the path are not reverse-engineered.
	{ FF_MERCURY_ZEN, FF_MERCURY_ZEN, 0, "ZEN", ".zen", ".txt", ".zen",
		FFT_VALID | FFT_DECODE, 0, { 0 }, 0, MinusString, MinusString,
		"Mercury Meltdown Revolution DAED scene file (.zen, Wii; outer header + source path "
		"only)" },

	// FF_MERCURY_COL = 389 (Mercury Meltdown Revolution COL0 table)
	// Also seen reused (often as an empty 12-byte instance) for ".cam";
	// only the magic/count and each record's leading name are decoded.
	{ FF_MERCURY_COL, FF_MERCURY_COL, 0, "COL", ".col", ".txt", ".col",
		FFT_VALID | FFT_DECODE, 0, { 0 }, 0, MinusString, MinusString,
		"Mercury Meltdown Revolution COL0 collision/camera table (.col/.cam, Wii; record property "
		"data not decoded)" },

	// FF_MERCURY_PST = 390 (Mercury Meltdown Revolution paletted texture)
	// Confirmed fixed "TSPA" header including big-endian width/height.
	{ FF_MERCURY_PST, FF_MERCURY_PST, 0, "PST", ".pst", ".txt", ".pst",
		FFT_VALID | FFT_DECODE, 0, { 0 }, 0, MinusString, MinusString,
		"Mercury Meltdown Revolution TSPA paletted texture (.pst, Wii; pixel data not decoded)" },

	// FF_MERCURY_MAT = 391 (Mercury Meltdown Revolution material table)
	// No confirmed magic/record layout was found; extension-recognized
	// only, same policy as The Dog Island's .sci/.qci.
	{ FF_MERCURY_MAT, FF_MERCURY_MAT, 0, "MAT", ".mat", ".txt", ".mat",
		FFT_VALID | FFT_DECODE, 0, { 0 }, 0, MinusString, MinusString,
		"Mercury Meltdown Revolution material float-record table (.mat, Wii; NOT "
		"reverse-engineered, extension only)" },

	// FF_MERCURY_NAV = 392 (Mercury Meltdown Revolution navigation mesh)
	// No confirmed header shape was found (and many samples are
	// zero-length); extension-recognized only.
	{ FF_MERCURY_NAV, FF_MERCURY_NAV, 0, "NAV", ".nav", ".txt", ".nav",
		FFT_VALID | FFT_DECODE, 0, { 0 }, 0, MinusString, MinusString,
		"Mercury Meltdown Revolution navigation-mesh table (.nav, Wii; NOT reverse-engineered, "
		"extension only)" },

	// FF_MERCURY_TEX = 393 (Mercury Meltdown Revolution texture reference list)
	// Fully decoded plain-text format: "#TEX FILE" header line followed
	// by one source ".tga" authoring path per line.
	{ FF_MERCURY_TEX, FF_MERCURY_TEX, 0, "TEXLIST", ".TEX", ".txt", ".TEX",
		FFT_VALID | FFT_DECODE, 0, { 0 }, 0, MinusString, MinusString,
		"Mercury Meltdown Revolution texture reference list (.TEX, Wii; plain text)" },

	// FF_OCTOMANIA_SEC = 394 (Octomania secB scene/demo container)
	// Confirmed "secB" header plus a decoded chunk table (names + tags);
	// per-chunk binary payload data not reverse-engineered.
	{ FF_OCTOMANIA_SEC, FF_OCTOMANIA_SEC, 0, "SEC", ".sec", ".txt", ".sec",
		FFT_VALID | FFT_DECODE, 0, { 0 }, 0, MinusString, MinusString,
		"Octomania secB scene/demo container (.sec, Wii; chunk table decoded, payload data not "
		"decoded)" },

	// FF_OCTOMANIA_WT = 395 (Octomania wavetable sample-offset index)
	// Confirmed leading table of sample byte-offsets into the companion
	// .pcm file; trailing index/metadata not reverse-engineered.
	{ FF_OCTOMANIA_WT, FF_OCTOMANIA_WT, 0, "WT", ".wt", ".txt", ".wt",
		FFT_VALID | FFT_DECODE, 0, { 0 }, 0, MinusString, MinusString,
		"Octomania wavetable sample-offset index (.wt, Wii; leading offset table only)" },

	// FF_SPOOKY_EID = 396 (I Spy Spooky Mansion sound-event/effect table)
	// Confirmed header, effect table and "VARS" field-record table,
	// decoded byte-for-byte identically across 160 of the 161 samples.
	{ FF_SPOOKY_EID, FF_SPOOKY_EID, 0, "EID", ".eid", ".txt", ".eid", FFT_VALID | FFT_DECODE,
		0, { 0 }, 0, MinusString, MinusString,
		"I Spy Spooky Mansion sound-event/effect table (.eid, Wii)" },

	// FF_SPOOKY_AST = 397 (I Spy Spooky Mansion "SDASSETF" asset bundle)
	// Confirmed outer header and first top-level chunk header; nested
	// sub-chunk payloads (models/anims/textures) not reverse-engineered.
	{ FF_SPOOKY_AST, FF_SPOOKY_AST, 0, "AST", ".ast", ".txt", ".ast", FFT_VALID | FFT_DECODE,
		0, { 0 }, 0, MinusString, MinusString,
		"I Spy Spooky Mansion \"SDASSETF\" asset-bundle container (.ast, Wii; outer chunk table "
		"only)" },

	// FF_SPOOKY_SDF = 398 (I Spy Spooky Mansion asset-type registry table)
	// Confirmed against the single real sample seen; TYPE-tag records and
	// their embedded "VARS" tables decoded.
	{ FF_SPOOKY_SDF, FF_SPOOKY_SDF, 0, "SDF", ".sdf", ".txt", ".sdf", FFT_VALID | FFT_DECODE,
		0, { 0 }, 0, MinusString, MinusString,
		"I Spy Spooky Mansion asset-type registry table (.sdf, Wii)" },

	// FF_SPOOKY_GES = 399 (I Spy Spooky Mansion Wiimote gesture recording)
	// Magic-less; confirmed byte-for-byte identical shape across all 28
	// real samples (fixed 10-point x/y/z float32 gesture recording).
	{ FF_SPOOKY_GES, FF_SPOOKY_GES, 0, "GES", ".ges", ".txt", ".ges", FFT_VALID | FFT_DECODE,
		0, { 0 }, 0, MinusString, MinusString,
		"I Spy Spooky Mansion Wiimote gesture recording (.ges, Wii; magic-less)" },

	// FF_RFF_HXTB = 400 (Rune Factory: Frontier "HX Table" entry directory)
	// Confirmed 0x20-byte header plus a fully decoded 0x20-byte-stride
	// entry table (name + hash + data byte-range); per-entity data-blob
	// payload content not reverse-engineered.
	{ FF_RFF_HXTB, FF_RFF_HXTB, 0, "HXTB", ".hvt", ".txt", ".hvt", FFT_VALID | FFT_DECODE, 0,
		{ 0 }, 0, MinusString, MinusString,
		"Rune Factory: Frontier \"HX Table\" entry directory (.hvt/.Hvt, Wii; entry table "
		"decoded)" },

	// FF_RFF_HXCB = 401 (Rune Factory: Frontier "HX" collision-box family)
	// Confirmed 0x20-byte header only; post-header record layout not
	// reverse-engineered.
	{ FF_RFF_HXCB, FF_RFF_HXCB, 0, "HXCB", ".Hvc", ".txt", ".Hvc", FFT_VALID | FFT_DECODE, 0,
		{ 0 }, 0, MinusString, MinusString,
		"Rune Factory: Frontier \"HX\" collision-box family (.Hvc, Wii; header only)" },

	// FF_RFF_HXAA = 402 (Rune Factory: Frontier "HX" animation family)
	// Confirmed 0x20-byte header only (magic "HXAA0001" or "HXAB0001");
	// post-header record layout not reverse-engineered.
	{ FF_RFF_HXAA, FF_RFF_HXAA, 0, "HXAA", ".Hvb", ".txt", ".Hvb", FFT_VALID | FFT_DECODE, 0,
		{ 0 }, 0, MinusString, MinusString,
		"Rune Factory: Frontier \"HX\" animation family (.Hvb, Wii; header only)" },

	// FF_RFF_HXMB = 403 (Rune Factory: Frontier "HX" map/motion family)
	// Confirmed 0x20-byte header only; post-header record layout not
	// reverse-engineered.
	{ FF_RFF_HXMB, FF_RFF_HXMB, 0, "HXMB", ".Hvm", ".txt", ".Hvm", FFT_VALID | FFT_DECODE, 0,
		{ 0 }, 0, MinusString, MinusString,
		"Rune Factory: Frontier \"HX\" map/motion family (.Hvm, Wii; header only)" },

	// FF_RFF_HXHB = 404 (Rune Factory: Frontier "HX" hull/height family)
	// Confirmed 0x20-byte header only; post-header record layout not
	// reverse-engineered.
	{ FF_RFF_HXHB, FF_RFF_HXHB, 0, "HXHB", ".Hvh", ".txt", ".Hvh", FFT_VALID | FFT_DECODE, 0,
		{ 0 }, 0, MinusString, MinusString,
		"Rune Factory: Frontier \"HX\" hull/height family (.Hvh, Wii; header only)" },

	// FF_RFF_HXGB = 405 (Rune Factory: Frontier "HX" geometry family)
	// Confirmed 0x20-byte header only; also seen embedded as a leading
	// sub-resource inside FBTI .Mod sections. Post-header record layout
	// not reverse-engineered.
	{ FF_RFF_HXGB, FF_RFF_HXGB, 0, "HXGB", ".Hvg", ".txt", ".Hvg", FFT_VALID | FFT_DECODE, 0,
		{ 0 }, 0, MinusString, MinusString,
		"Rune Factory: Frontier \"HX\" geometry family (.Hvg, Wii; header only)" },

	// FF_RFF_HXTP = 406 (Rune Factory: Frontier "HX" triangle/points index)
	// Confirmed 0x20-byte header only; post-header record layout not
	// reverse-engineered.
	{ FF_RFF_HXTP, FF_RFF_HXTP, 0, "HXTP", ".Hmt", ".txt", ".Hmt", FFT_VALID | FFT_DECODE, 0,
		{ 0 }, 0, MinusString, MinusString,
		"Rune Factory: Frontier \"HX\" triangle/points index (.Hmt, Wii; header only)" },

	// FF_RFF_FBTI = 407 (Rune Factory: Frontier "FBTI" model/motion
	// section container)
	// Confirmed header plus a fully decoded offset/size section table
	// (.Mod/.Mot); per-section payload content beyond an embedded HX
	// header, when present, not reverse-engineered.
	{ FF_RFF_FBTI, FF_RFF_FBTI, 0, "FBTI", ".Mod", ".txt", ".Mod", FFT_VALID | FFT_DECODE, 0,
		{ 0 }, 0, MinusString, MinusString,
		"Rune Factory: Frontier \"FBTI\" model/motion section container (.Mod/.Mot, Wii; section "
		"table decoded)" },

	// FF_HTTYD_RWS = 408 (DreamWorks How to Train Your Dragon chunk-tree
	// audio container). Confirmed recursive 12-byte chunk headers
	// (type/size/marker) walked exactly to EOF across all 118 real
	// samples; leaf audio-sample payload contents not reverse-engineered.
	{ FF_HTTYD_RWS, FF_HTTYD_RWS, 0, "RWS", ".RWS", ".txt", ".RWS", FFT_VALID | FFT_DECODE, 0,
		{ 0 }, 0, MinusString, MinusString,
		"DreamWorks How to Train Your Dragon chunk-tree audio container (.RWS, Wii; chunk tree "
		"decoded, leaf payloads not decoded)" },

	// FF_HTTYD_MTD = 409 (DreamWorks How to Train Your Dragon chunk-tree
	// container, same 12-byte chunk-header layout as .RWS above).
	{ FF_HTTYD_MTD, FF_HTTYD_MTD, 0, "MTD", ".mtd", ".txt", ".mtd", FFT_VALID | FFT_DECODE, 0,
		{ 0 }, 0, MinusString, MinusString,
		"DreamWorks How to Train Your Dragon chunk-tree container (.mtd, Wii; same layout as "
		".RWS)" },

	// FF_HTTYD_KRV = 410 (DreamWorks How to Train Your Dragon gzip-wrapped
	// localization string table). Outer gzip wrapper decoded directly by
	// this module; leading integer header fields not fully pinned down,
	// but the UTF-16LE string run that follows is enumerated in full.
	{ FF_HTTYD_KRV, FF_HTTYD_KRV, 0, "KRV", ".KRV", ".txt", ".KRV", FFT_VALID | FFT_DECODE, 0,
		{ 0 }, 0, MinusString, MinusString,
		"DreamWorks How to Train Your Dragon gzip-wrapped localization string table (.KRV, Wii)" },

	// FF_BERMUDA_MWT = 411 (Planet-G engine "GDATAVERSION" texture envelope: 0x40-byte header, a TPL and an
	// optional 1-bit hit mask; Bermuda Triangle, Rock Blast, Veggy World, Ocean Commander, Arcade Shooting
	// Gallery). See lib-bermudatriangle.h.
	{ FF_BERMUDA_MWT, FF_BERMUDA_MWT, 0, "MWT", ".MWT", ".txt", ".MWT",
		FFT_VALID | FFT_DECODE, 0, { 0 }, 0, MinusString, MinusString,
		"Planet-G GDATAVERSION texture envelope (.MWT, Wii; the wrapped TPL is converted to PNG)" },

	// FF_BERMUDA_PLANETG = 412 (Planet-G "PLANETG" tagged-object resource, .MWG and .MSP). Tag names are
	// decoded by a heuristic walk; the tree shape and numeric fields are not.
	{ FF_BERMUDA_PLANETG, FF_BERMUDA_PLANETG, 0, "PLANETG", ".MWG", ".txt", ".MWG",
		FFT_VALID | FFT_DECODE, 0, { 0 }, 0, MinusString, MinusString,
		"Planet-G PLANETG tagged-object resource (.MWG/.MSP, Wii; tag names decoded)" },

	// FF_BERMUDA_PKI = 413 (Planet-G "IMAGE_WII_COMPACT_FILE_VERSION_1" pack of .MWT files).
	{ FF_BERMUDA_PKI, FF_BERMUDA_PKI, 0, "PKI", ".PKI", ".d", ".PKI",
		FFT_VALID | FFT_DECODE, 0, { 0 }, 0, MinusString, MinusString,
		"Planet-G IMAGE_WII_COMPACT texture pack (.PKI, Wii; entry table decoded)" },

	// FF_BERMUDA_PGF = 414 (Planet-G bitmap font: family, point size, padding, per-glyph atlas rectangles
	// for 256 codes, atlas size, run-length atlas; two-colour atlases decode to PNG).
	{ FF_BERMUDA_PGF, FF_BERMUDA_PGF, 0, "PGF", ".pgf", ".txt", ".pgf",
		FFT_VALID | FFT_DECODE, 0, { 0 }, 0, MinusString, MinusString,
		"Planet-G bitmap font (.pgf, Wii; glyph table decoded, two-colour atlas to PNG)" },

	// FF_AQUAPANIC_RKET = 415 (Eko Software "RKET" resource container, .rck scenes and .spa language
	// packs; Aqua Panic!, SPRay, Cyberbike, ...). See lib-aquapanic.h.
	{ FF_AQUAPANIC_RKET, FF_AQUAPANIC_RKET, 0, "RKET", ".rck", ".txt", ".rck",
		FFT_VALID | FFT_DECODE, 0, { 0 }, 0, MinusString, MinusString,
		"Eko Software RKET resource container (.rck/.spa, Wii; outer header only)" },

	// FF_AQUAPANIC_MAT = 416 (Eko Software "MATF" material chunk table).
	{ FF_AQUAPANIC_MAT, FF_AQUAPANIC_MAT, 0, "MATF", ".mat", ".txt", ".mat",
		FFT_VALID | FFT_DECODE, 0, { 0 }, 0, MinusString, MinusString,
		"Eko Software MATF material chunk table (.mat, Wii; chunk table decoded, payload data not "
		"decoded)" },

	// FF_AQUAPANIC_MB2 = 417 (Eko Software "BNAM" bone/node name table).
	{ FF_AQUAPANIC_MB2, FF_AQUAPANIC_MB2, 0, "MB2", ".mb2", ".txt", ".mb2",
		FFT_VALID | FFT_DECODE, 0, { 0 }, 0, MinusString, MinusString,
		"Eko Software BNAM bone/node name table (.mb2, Wii; fully decoded)" },

	// FF_AQUAPANIC_VIS = 418 (Eko Software per-object visibility lists, no magic; accepted only when the
	// block walk ends exactly at the end of the file).
	{ FF_AQUAPANIC_VIS, FF_AQUAPANIC_VIS, 0, "VISLIST", ".vis", ".txt", ".vis",
		FFT_VALID | FFT_DECODE, 0, { 0 }, 0, MinusString, MinusString,
		"Eko Software visibility lists (.vis, Wii; magic-less, fully decoded)" },

	// FF_AQUAPANIC_LIT = 419 (Eko Software light list: date tag 0x20031126, count, 36-byte lights).
	{ FF_AQUAPANIC_LIT, FF_AQUAPANIC_LIT, 0, "LIT", ".lit", ".txt", ".lit",
		FFT_VALID | FFT_DECODE, 0, { 0 }, 0, MinusString, MinusString,
		"Eko Software light list (.lit, Wii; positions and colours decoded)" },

	// FF_DIABOLIK_RES = 420 (Diabolik: The Original Sin FAAFFAAF resource container)
	// One shared tagged-block container used unchanged across every one of
	// .cfg/.gam/.loc/.ls/.rgn; the TAG/SIZE block tree, embedded ASCII
	// names/ids, and embedded UTF-16BE dialogue/subtitle text are decoded,
	// but individual numeric fields' meaning was not fully pinned down.
	{ FF_DIABOLIK_RES, FF_DIABOLIK_RES, 0, "RES", ".gam", ".txt", ".gam",
		FFT_VALID | FFT_DECODE, 0, { 0 }, 0, MinusString, MinusString,
		"Diabolik: The Original Sin FAAFFAAF resource container (.cfg/.gam/.loc/.ls/.rgn, Wii; "
		"block tree and embedded text decoded)" },

	// FF_DIG = 421 (Bomberman Land "cddata*.dig" streaming resource package)
	// Magic-less flat sector-table container (files/cddata.dig,
	// files/cddata1.dig .. files/cddata14.dig); members carry no on-disk
	// name and are extracted as numbered blobs. The rarer "type == 2"
	// composite table variant (5 of 15 real samples) is not supported.
	{ FF_DIG, FF_DIG, 0, "DIG", ".dig", ".dig", ".dig",
		FFT_VALID | FFT_ARCHIVE | FFT_CUT | FFT_DECODE | FFT_EXTRACT, 0, { 0 }, 0, MinusString,
		MinusString,
		"Bomberman Land cddata*.dig streaming resource package (.dig, Wii; flat sector-table "
		"variant only)" },

	// FF_BOTB_BAG = 422 (Battle of the Bands ".bag" asset container)
	// Fixed 32-byte ASCII "1.00 <N>\n" header over a payload of concatenated
	// sub-resources; a plain-text "name,size,offset" manifest lists them.
	// Individual sub-resource binary layouts are not decoded.
	{ FF_BOTB_BAG, FF_BOTB_BAG, 0, "BAG", ".bag", ".txt", ".bag", FFT_VALID | FFT_DECODE, 0,
		{ 0 }, 0, MinusString, MinusString,
		"Battle of the Bands .bag asset container (Wii; header and sub-resource manifest "
		"decoded)" },

	// FF_HKX = 423 (Havok classic packfile)
	// Havok 4.6.1-era binary tagfile (magic 0x57E0E057), self-describing
	// via an embedded class/type reflection table; header and section
	// table are decoded, plus every embedded Havok class name. The
	// "__data__" section's binary content is not deserialized.
	{ FF_HKX, FF_HKX, 0, "HKX", ".hkx", ".txt", ".hkx", FFT_VALID | FFT_DECODE, 0, { 0 }, 0,
		MinusString, MinusString,
		"Havok classic packfile (.HKX, Wii; header, section table, and embedded class names "
		"decoded)" },

	// FF_T4RES = 424 (Tenchu: Shadow Assassins "T4-*" tagged resource)
	// A family of authoring-tool-exported ".b" resources (camera sets, AI
	// voice/status/script tables) sharing a "T4-<TypeName>" tag plus a
	// packed-BCD date; only the shared tag/date header is decoded, not the
	// type-specific record tables that follow.
	{ FF_T4RES, FF_T4RES, 0, "T4-RES", ".b", ".txt", ".b", FFT_VALID | FFT_DECODE, 0, { 0 }, 0,
		MinusString, MinusString,
		"Tenchu: Shadow Assassins \"T4-*\" tagged resource (.b, Wii; tag/date header only, not the "
		"record table)" },

	// FF_HDVOICE = 425 (Tenchu: Shadow Assassins voice-line manifest)
	// Magic-less but structurally unique to this title's ".hd" files
	// (confirmed on all 102 real samples): a fixed-size slot table mapping
	// per-character voice-line IDs (category/variant) to an index into a
	// parameter table (volume/pitch/priority/etc.), or a sentinel for IDs
	// not recorded in this localization. Fully decoded.
	{ FF_HDVOICE, FF_HDVOICE, 0, "HDVOICE", ".hd", ".txt", ".hd", FFT_VALID | FFT_DECODE, 0, { 0 },
		0, MinusString, MinusString,
		"Tenchu: Shadow Assassins voice-line manifest (.hd, Wii; slot table and parameter table "
		"fully decoded)" },

	// FF_XTD = 426 (Genki "GTI Club: Supermini Festa!" car resource table)
	// Little-endian directory of tagged sub-resources -- distinct from the
	// same title's big-endian ".r3d" GX containers. Every entry seen so far
	// tags "TPL\0" and wraps a bit-exact, unmodified Nintendo TPL texture
	// at a fixed 0x80-byte offset into the entry, decodable as-is.
	{ FF_XTD, FF_XTD, 0, "XTD", ".xtd", ".bin", ".xtd",
		FFT_VALID | FFT_ARCHIVE | FFT_CUT | FFT_EXTRACT, 4, { 0x58, 0x54, 0x44, 0x00 }, // "XTD\0"
		0, MinusString, MinusString,
		"Genki \"GTI Club: Supermini Festa!\" car resource table (.unq.xtd, Wii; wraps raw "
		"Nintendo TPL textures)" },

	// FF_XMD = 427 (Genki "GTI Club: Supermini Festa!" car model container)
	// A thin wrapper concatenating a "RESOURCE:GX" geometry block (same
	// bytes as the sibling ".r3d" file; display-list/vertex format not
	// decoded) and an "XTD\0" texture block (same bytes as the sibling
	// ".unq.xtd" file, extracted the same way).
	{ FF_XMD, FF_XMD, 0, "XMD", ".mdl", ".bin", ".mdl",
		FFT_VALID | FFT_ARCHIVE | FFT_CUT | FFT_EXTRACT, 4, { 0x58, 0x4d, 0x44, 0x01 }, // "XMD\1"
		0, MinusString, MinusString,
		"Genki \"GTI Club: Supermini Festa!\" car model container (.mdl, Wii; RESOURCE:GX geometry "
		"+ XTD textures)" },

	// FF_PFCTEX = 428 (Nintendo Pocket Football Club UI texture)
	// No text magic -- detected structurally by IsPFCTex() (fixed header
	// words + LZ11 marker at +0x14 + a base-image size that fits the
	// LZ11-declared decompressed length). 20-byte header gives width/height
	// in units of 8-pixel tiles, followed by an LZ11 stream that decodes to
	// an 8x8-Morton-tiled RGBA4444 surface. See lib-pfctex.h.
	{ FF_PFCTEX, FF_PFCTEX, 0, "PFCTEX", ".bin", ".bin", ".bin",
		FFT_VALID | FFT_DECODE | FFT_EXTRACT, 0, { 0 }, 0, MinusString, MinusString,
		"Nintendo Pocket Football Club \"CALCIO3DS\" UI texture (.bin, 3DS; LZ11 + 8x8-tiled "
		"RGBA4444)" },

	// FF_BFLAN = 429
	{ FF_BFLAN, FF_BFLAN, 0, "BFLAN", ".bflan", ".szs", ".bflan",
		FFT_VALID | FFT_DECODE, 4, { 'F', 'L', 'A', 'N' }, 0, MinusString, MinusString,
		"Nintendo Wii U / Switch layout animation (.bflan / FLAN)" },

	// FF_BCLAN = 430
	{ FF_BCLAN, FF_BCLAN, 0, "BCLAN", ".bclan", ".szs", ".bclan",
		FFT_VALID | FFT_DECODE, 4, { 'C', 'L', 'A', 'N' }, 0, MinusString, MinusString,
		"Nintendo 3DS layout animation (.bclan / CLAN)" },

	// FF_BFTTF = 431
	{ FF_BFTTF, FF_BFTTF, 0, "BFTTF", ".bfttf", ".ttf", ".bfttf",
		FFT_VALID | FFT_DECODE | FFT_EXTRACT, 0, { 0 }, 0, MinusString, MinusString,
		"Nintendo Binary Font TrueType Font (.bfttf; Switch/Wii U/Win scrambled font)" },

	// FF_BNVIB = 432
	{ FF_BNVIB, FF_BNVIB, FF_BNVIB_TXT, "BNVIB", ".bnvib", ".bin", ".bnvib",
		FFT_VALID | FFT_DECODE | FFT_EXTRACT, 0, { 0 }, 0, MinusString, MinusString,
		"Nintendo Switch Joy-Con Vibration Binary (.bnvib/.nvib)" },

	// FF_BNVIB_TXT = 433
	{ FF_BNVIB_TXT, FF_BNVIB, FF_BNVIB_TXT, "BNVIB-TXT", ".txt", ".txt", ".txt",
		FFT_VALID, 0, { 0 }, 0, MinusString, MinusString,
		"Text representation of BNVIB vibration data" },

	// FF_NACP = 434
	{ FF_NACP, FF_NACP, FF_NACP_TXT, "NACP", ".nacp", ".bin", ".nacp",
		FFT_VALID | FFT_DECODE | FFT_EXTRACT, 0, { 0 }, 0, MinusString, MinusString,
		"Nintendo Switch Application Control Property (.nacp / control.nacp)" },

	// FF_NACP_TXT = 435
	{ FF_NACP_TXT, FF_NACP, FF_NACP_TXT, "NACP-TXT", ".txt", ".txt", ".txt",
		FFT_VALID, 0, { 0 }, 0, MinusString, MinusString,
		"Text representation of NACP metadata" },

	// FF_PFS0 = 436
	{ FF_PFS0, FF_PFS0, 0, "PFS0", ".nsp", ".pfs0", ".nsp",
		FFT_VALID | FFT_ARCHIVE | FFT_CUT | FFT_EXTRACT, 4, { 'P', 'F', 'S', '0' }, 0, MinusString, MinusString,
		"Nintendo Switch Partition File System (.pfs0/.nsp / PFS0)" },

	// FF_HFS0 = 437
	{ FF_HFS0, FF_HFS0, 0, "HFS0", ".hfs0", ".hfs0", ".hfs0",
		FFT_VALID | FFT_ARCHIVE | FFT_CUT | FFT_EXTRACT, 4, { 'H', 'F', 'S', '0' }, 0, MinusString, MinusString,
		"Nintendo Switch Hashed File System (.hfs0 / HFS0)" },

	// FF_NRO = 438
	{ FF_NRO, FF_NRO, FF_NRO_TXT, "NRO", ".nro", ".nro", ".nro",
		FFT_VALID | FFT_ARCHIVE | FFT_CUT | FFT_EXTRACT, 4, { 'N', 'R', 'O', '0' }, 0, MinusString, MinusString,
		"Nintendo Switch Executable (.nro / NRO0)" },

	// FF_NRO_TXT = 439
	{ FF_NRO_TXT, FF_NRO, FF_NRO_TXT, "NRO-TXT", ".txt", ".txt", ".txt",
		FFT_VALID, 0, { 0 }, 0, MinusString, MinusString,
		"Text representation of NRO executable headers" },

	// FF_NSO = 440
	{ FF_NSO, FF_NSO, FF_NSO_TXT, "NSO", ".nso", ".nso", ".nso",
		FFT_VALID | FFT_ARCHIVE | FFT_CUT | FFT_EXTRACT, 4, { 'N', 'S', 'O', '0' }, 0, MinusString, MinusString,
		"Nintendo Switch Executable (.nso / NSO0)" },

	// FF_NSO_TXT = 441
	{ FF_NSO_TXT, FF_NSO, FF_NSO_TXT, "NSO-TXT", ".txt", ".txt", ".txt",
		FFT_VALID, 0, { 0 }, 0, MinusString, MinusString,
		"Text representation of NSO executable headers" },

	// FF_CNMT = 442
	{ FF_CNMT, FF_CNMT, FF_CNMT_TXT, "CNMT", ".cnmt", ".cnmt", ".cnmt",
		FFT_VALID, 0, { 0 }, 0, MinusString, MinusString,
		"Nintendo Switch Content Metadata (.cnmt)" },

	// FF_CNMT_TXT = 443
	{ FF_CNMT_TXT, FF_CNMT, FF_CNMT_TXT, "CNMT-TXT", ".txt", ".txt", ".txt",
		FFT_VALID, 0, { 0 }, 0, MinusString, MinusString,
		"Text representation of CNMT metadata" },

	// FF_NPDM = 444
	{ FF_NPDM, FF_NPDM, FF_NPDM_TXT, "NPDM", ".npdm", ".npdm", ".npdm",
		FFT_VALID, 4, { 'M', 'E', 'T', 'A' }, 0, MinusString, MinusString,
		"Nintendo Switch Program Descriptor (.npdm / META)" },

	// FF_NPDM_TXT = 445
	{ FF_NPDM_TXT, FF_NPDM, FF_NPDM_TXT, "NPDM-TXT", ".txt", ".txt", ".txt",
		FFT_VALID, 0, { 0 }, 0, MinusString, MinusString,
		"Text representation of NPDM program descriptor" },

	// FF_XCI = 446
	{ FF_XCI, FF_XCI, 0, "XCI", ".xci", ".xci", ".xci",
		FFT_VALID | FFT_ARCHIVE | FFT_CUT | FFT_EXTRACT, 4, { 'H', 'E', 'A', 'D' }, 0, MinusString, MinusString,
		"Nintendo Switch Game Cartridge Image (.xci / HEAD)" },

	// FF_DAHBWU_STREAM = 447 (Destroy All Humans! Big Willy Unleashed asset stream)
	// Confirmed fixed-shape outer envelope (per-asset tag + constant "4" +
	// ASCII-hex content hash + zlib payload) across all 93 real samples;
	// the decompressed "Chunk"-tagged payload itself is not decoded.
	{ FF_DAHBWU_STREAM, FF_DAHBWU_STREAM, 0, "STREAM", ".stream", ".txt", ".stream",
		FFT_VALID | FFT_DECODE, 0, { 0 }, 0, MinusString, MinusString,
		"Destroy All Humans! Big Willy Unleashed asset stream (.stream, Wii; outer envelope "
		"decoded, inner Chunk payload not decoded)" },

	// FF_DAHBWU_TBL = 448 (Destroy All Humans! Big Willy Unleashed string table)
	// No fixed magic (opens directly with a big-endian entry count); fully
	// reverse-engineered and confirmed against all 370 real samples.
	{ FF_DAHBWU_TBL, FF_DAHBWU_TBL, 0, "TBL", ".tbl", ".txt", ".tbl",
		FFT_VALID | FFT_DECODE, 0, { 0 }, 0, MinusString, MinusString,
		"Destroy All Humans! Big Willy Unleashed localized UTF-16BE string table (.tbl, Wii; "
		"fully decoded)" },

	// FF_DAHBWU_CNV = 449 (Destroy All Humans! Big Willy Unleashed conversation table)
	// No fixed magic (opens directly with a big-endian record count); fully
	// reverse-engineered and confirmed against all 300 real samples.
	{ FF_DAHBWU_CNV, FF_DAHBWU_CNV, 0, "CNV", ".cnv", ".txt", ".cnv",
		FFT_VALID | FFT_DECODE, 0, { 0 }, 0, MinusString, MinusString,
		"Destroy All Humans! Big Willy Unleashed conversation/speaker/line table (.cnv, Wii; "
		"fully decoded)" },

	// FF_DAHBWU_AUDPCM = 450 (Destroy All Humans! Big Willy Unleashed headerless PCM)
	// Most ".AUD" files on this disc (19745/19938, 99.03%) are already the
	// standard Nintendo GC/Wii mono DSP-ADPCM stream this project detects
	// generically as FF_DSP -- no new format needed for those. The
	// remaining 193/19938 (large background music/ambient tracks) have no
	// header at all: confirmed (via a smoothness/delta check against every
	// one of the 193 real samples) to be plain big-endian 16-bit PCM from
	// byte 0. No fixed magic exists, so this is extension-recognized only,
	// same policy as Mercury Meltdown Revolution's ".mat"/".nav" above; the
	// sample rate is not stored in the file and was NOT confirmed.
	{ FF_DAHBWU_AUDPCM, FF_DAHBWU_AUDPCM, 0, "AUDPCM", ".AUD", ".txt", ".AUD",
		FFT_VALID | FFT_DECODE, 0, { 0 }, 0, MinusString, MinusString,
		"Destroy All Humans! Big Willy Unleashed headerless raw BE16 PCM audio (.AUD, Wii; sample "
		"rate not stored in file, NOT confirmed)" },

	// FF_SEGA_PVR = 451 (Illvelo Sega PVR texture)
	// Tags "XIBG"/"TRVP" are byte-reversed ASCII for the well-known Sega
	// Dreamcast "GBIX"/"PVRT" texture tags, with all numeric fields
	// big-endian instead of the original little-endian; confirmed
	// byte-exact (size field, width, height) across all 626 samples. The
	// texel payload's pixel encoding could not be confirmed against any
	// twiddled/raw x big/little-endian combination and is NOT decoded.
	{ FF_SEGA_PVR, FF_SEGA_PVR, 0, "SEGA-PVR", ".pvr", ".txt", ".pvr", FFT_VALID | FFT_DECODE, 0,
		{ 0 }, 0, MinusString, MinusString,
		"Illvelo Sega PVR texture (.pvr, Wii; header only, texel payload not decoded)" },

	// FF_NINJA = 452 (Illvelo Sega "Ninja" chunk model/motion)
	// Tags "LTJN"/"MCJN"/"MDMN" are byte-reversed ASCII for Sega's
	// well-known Dreamcast-era Ninja engine tags NJTL/NJCM/NMDM, with all
	// numeric fields big-endian. Only the NJTL texture list is decoded
	// (confirmed byte-exact); NJCM chunk-model and NMDM chunk-motion
	// payloads are reported as opaque chunks only.
	{ FF_NINJA, FF_NINJA, 0, "NINJA", ".nj", ".txt", ".nj", FFT_VALID | FFT_DECODE, 0, { 0 }, 0,
		MinusString, MinusString,
		"Illvelo Sega \"Ninja\" chunk model/motion (.nj/.njm, Wii; NJTL texture list decoded, "
		"NJCM/NMDM payload not)" },

	// FF_BABYZ_WIZ = 453 (Imagine: Party Babyz "!Ce" compressed container)
	// Classic Okumura-style LZSS (N=4096, F=18, THRESHOLD=3) behind a
	// 12-byte header; fully decoded -- see lib-babyz.h. Wraps eleven
	// on-disc extensions plus extensionless generated .c/.h sources.
	// Once decompressed, the inner ".wsp" GX texture and ".msk" GX-I8
	// mask payloads are also fully decoded (ExportBabyzWspPng()/
	// ExportBabyzMskPng()); the remaining inner formats (.wiz/.wsn/.tan/
	// .wan/.spt/.snd/.wik/.lmc/.eff) are not.
	{ FF_BABYZ_WIZ, FF_BABYZ_WIZ, 0, "WIZ", ".wiz", ".txt", ".wiz", FFT_VALID | FFT_DECODE, 0,
		{ 0 }, 0, MinusString, MinusString,
		"Imagine: Party Babyz \"!Ce\" compressed container (.wiz/.wsp/.wsn/.tan/.wan/.msk/.spt/"
		".snd/.wik/.lmc/.eff, Wii; LZSS, fully decoded; inner .wsp texture/.msk mask also "
		"decoded)" },

	// FF_SOMA_OBP = 454 (Monolith Soft Soma Bringer sprite/object texture sheet)
	{ FF_SOMA_OBP, FF_SOMA_OBP, FF_SOMA_OBP, "OBP", ".obp", ".txt", ".obp", FFT_VALID | FFT_DECODE, 4,
		{ 'O', 'B', 'P', '1' }, 0, MinusString, MinusString,
		"Monolith Soft Soma Bringer sprite/object texture sheet (.obp / .ntp / OBP1, NDS; fully decoded)" },

	// FF_SOMA_BGP = 455 (Monolith Soft Soma Bringer background graphic)
	{ FF_SOMA_BGP, FF_SOMA_BGP, FF_SOMA_BGP, "BGP", ".bgp", ".txt", ".bgp", FFT_VALID | FFT_DECODE, 4,
		{ 'B', 'G', 'P', '1' }, 0, MinusString, MinusString,
		"Monolith Soft Soma Bringer background graphic (.bgp / BGP1, NDS; fully decoded)" },

	// FF_SOMA_DAD = 456 (Monolith Soft Soma Bringer LZSS compressed container)
	{ FF_SOMA_DAD, FF_SOMA_DAD, FF_SOMA_DAD, "DAD", ".dad", ".bin", ".dad", FFT_VALID | FFT_ARCHIVE | FFT_DECODE, 4,
		{ 'D', 'A', 'D', 0x01 }, 0, MinusString, MinusString,
		"Monolith Soft Soma Bringer LZSS compressed container (.dad / DAD, NDS; fully decoded)" },

	// FF_SOMA_PCS = 457 (Monolith Soft Soma Bringer 2D animation / layout sequence)
	{ FF_SOMA_PCS, FF_SOMA_PCS, FF_SOMA_PCS, "PCS", ".pcs", ".txt", ".pcs", FFT_VALID | FFT_DECODE, 4,
		{ 'p', 'c', 's', 0 }, 0, MinusString, MinusString,
		"Monolith Soft Soma Bringer 2D animation / layout sequence (.pcs / pcs, NDS; fully decoded)" },

	// FF_CV_SPR = 458 (Konami Castlevania DS sprite object definition)
	{ FF_CV_SPR, FF_CV_SPR, FF_CV_SPR, "SPR", ".dat", ".txt", ".dat", FFT_VALID | FFT_DECODE, 4,
		{ 0x0d, 0xf0, 0xef, 0xbe }, 0, MinusString, MinusString,
		"Konami Castlevania DS sprite object definition (.dat / 0xBEEFF00D, NDS; fully decoded)" },

	// FF_CPAC = 459 (Capcom CPAC multi-section archive container)
	{ FF_CPAC, FF_CPAC, 0, "CPAC", ".bin", ".bin", ".bin",
		FFT_VALID | FFT_ARCHIVE | FFT_CUT | FFT_EXTRACT, 0, { 0 }, 0, MinusString, MinusString,
		"Capcom CPAC multi-section archive container (.bin / BKEY / PKEY, NDS; fully decoded)" },

	// FF_RL = 460 (Nintendo Run Length 8-bit compressed file)
	{ FF_RL, 0, 0, "RL", ".rl", ".szs", ".rl", FFT_VALID | FFT_COMPRESS | FFT_TRACK, 1,
		{ 0x30 }, 0, MinusString, MinusString,
		"Nintendo Run Length 8-bit compressed file (GBA BIOS / DS style, 0x30)" },

	// FF_L5_PAC = 461 (Level-5 / Armor Project PAC archive container)
	{ FF_L5_PAC, FF_L5_PAC, 0, "L5-PAC", ".pac", ".pac", ".pac",
		FFT_VALID | FFT_ARCHIVE | FFT_CUT | FFT_EXTRACT, 0, { 0 }, 0, MinusString, MinusString,
		"Level-5 / Armor Project PAC archive container (.pac / .dat, NDS; fully decoded)" },

	// FF_SSZL = 462 (Namco Museum SSZL LZSS0 compressed container)
	{ FF_SSZL, 0, 0, "SSZL", ".lzs", ".szs", ".lzs",
		FFT_VALID | FFT_COMPRESS | FFT_TRACK, 4, { 'S', 'S', 'Z', 'L' }, 0, MinusString, MinusString,
		"Namco Museum SSZL LZSS0 compressed container (.lzs / SSZL, Wii; fully decoded)" },

	// FF_VCRA = 463 (Namco Museum Remix archive container)
	{ FF_VCRA, FF_VCRA, 0, "VCRA", ".vcra", ".vcra", ".vcra",
		FFT_VALID | FFT_ARCHIVE | FFT_CUT | FFT_EXTRACT, 4, { 'V', 'C', 'R', 'A' }, 0, MinusString, MinusString,
		"Namco Museum Remix archive container (.vcra / .bin / VCRA, Wii; fully decoded)" },

	// FF_INIO_LZO = 464 (iNiS LZO1X compressed container)
	{ FF_INIO_LZO, 0, 0, "INIO-LZO", ".bin", ".szs", ".bin",
		FFT_VALID | FFT_COMPRESS | FFT_TRACK, 4, { '1', 'O', 'Z', 'L' }, 0, MinusString, MinusString,
		"iNiS LZO1X compressed container (1OZL, Ouendan / Elite Beat Agents, NDS; fully decoded)" },

	// FF_CING_WPF = 465 (CiNG Wish Pack File archive container)
	{ FF_CING_WPF, FF_CING_WPF, 0, "CING-WPF", ".wpf", ".wpf", ".wpf",
		FFT_VALID | FFT_ARCHIVE | FFT_CUT | FFT_EXTRACT, 0, { 0 }, 0, MinusString, MinusString,
		"CiNG Wish Pack File archive container (.wpf, Hotel Dusk / Trace Memory, NDS; fully extracted)" },

	// FF_JUPITER_PCK = 466 (Jupiter Corp Nintendo DS Model/Motion Package)
	{ FF_JUPITER_PCK, FF_JUPITER_PCK, 0, "JUPITER-PCK", ".pck", ".pck", ".pck",
		FFT_VALID | FFT_ARCHIVE | FFT_CUT | FFT_EXTRACT, 0, { 0 }, 0, MinusString, MinusString,
		"Jupiter Corp Nintendo DS Model/Motion Package (.pck, TWEWY / Kingdom Hearts; fully extracted)" },

	// FF_PROCYON_SWD = 467 (Procyon Studio Sound Wave Data)
	{ FF_PROCYON_SWD, FF_PROCYON_SWD, 0, "PROCYON-SWD", ".swd", ".swd", ".swd",
		FFT_VALID | FFT_CUT, 4, { 0x73, 0x77, 0x64, 0x6c }, // "swdl"
		0, MinusString, MinusString,
		"Procyon Studio Sound Wave Data (swdl; Professor Layton / Inazuma Eleven / PMD)" },

	// FF_PROCYON_SMD = 468 (Procyon Studio Standard MIDI / Song Data)
	{ FF_PROCYON_SMD, FF_PROCYON_SMD, 0, "PROCYON-SMD", ".smd", ".smd", ".smd",
		FFT_VALID | FFT_CUT, 4, { 0x73, 0x6d, 0x64, 0x6c }, // "smdl"
		0, MinusString, MinusString,
		"Procyon Studio Standard MIDI / Song Data (smdl; Professor Layton / PMD)" },

	// FF_CAMELOT_MDLR = 469 (Camelot Software Planning Model/Map Object Definition)
	{ FF_CAMELOT_MDLR, FF_CAMELOT_MDLR, 0, "CAMELOT-MDLR", ".mdlr", ".mdlr", ".mdlr",
		FFT_VALID | FFT_CUT, 4, { 'M', 'D', 'L', 'R' },
		0, MinusString, MinusString,
		"Camelot Software Planning Model/Map Object Definition (.mdlr / MDLR; Golden Sun: Dark Dawn)" },

	// FF_TREASURE_MRG = 470 (Treasure Multi-Resource Archive)
	{ FF_TREASURE_MRG, FF_TREASURE_MRG, 0, "TREASURE-MRG", ".mrg", ".mrg", ".mrg",
		FFT_VALID | FFT_ARCHIVE | FFT_CUT | FFT_EXTRACT, 0, { 0 },
		0, MinusString, MinusString,
		"Treasure Co., Ltd. Nintendo DS Multi-Resource Archive (.mrg, Bleach / Bangai-O; fully extracted)" },

	// FF_CAPCOM_MODS = 471 (Capcom Ghost Trick Animation Stream)
	{ FF_CAPCOM_MODS, FF_CAPCOM_MODS, 0, "CAPCOM-MODS", ".mods", ".mods", ".mods",
		FFT_VALID | FFT_CUT, 4, { 'M', 'O', 'D', 'S' },
		0, MinusString, MinusString,
		"Capcom Ghost Trick Animation Stream (.mods / MODSN3; Ghost Trick: Phantom Detective)" },

	// FF_CAPCOM_GML1 = 472 (Capcom Game Message / Script Binary)
	{ FF_CAPCOM_GML1, FF_CAPCOM_GML1, 0, "CAPCOM-GML1", ".xml.bin", ".bin", ".xml.bin",
		FFT_VALID | FFT_CUT, 4, { '1', 'L', 'M', 'G' },
		0, MinusString, MinusString,
		"Capcom Game Message / Script Binary (.xml.bin / 1LMG; Ghost Trick: Phantom Detective)" },

	// FF_ATLUS_NDX = 473 (Atlus Directory Index)
	{ FF_ATLUS_NDX, FF_ATLUS_NDX, 0, "ATLUS-NDX", ".ndx", ".ndx", ".ndx",
		FFT_VALID | FFT_ARCHIVE | FFT_CUT | FFT_EXTRACT, 0, { 0 },
		0, MinusString, MinusString,
		"Atlus Nintendo DS/3DS Directory Index (.ndx, Radiant Historia / SMT; fully extracted)" },

	// FF_ARTE_TEX = 474 (ArtePiazza Texture Container)
	{ FF_ARTE_TEX, FF_ARTE_TEX, 0, "ARTE-TEX", ".tex", ".tex", ".tex",
		FFT_VALID | FFT_GRAPHIC | FFT_CUT | FFT_EXTRACT, 0, { 0 },
		0, MinusString, MinusString,
		"ArtePiazza Nintendo DS Texture Container (.tex, Dragon Quest IV/V/VI; decoded to .png)" },

	// FF_SEDB = 475 (Square Enix SEDB resource container)
	{ FF_SEDB, FF_SEDB, 0, "SEDB", ".rps", ".rps", ".rps",
		FFT_VALID | FFT_ARCHIVE | FFT_CUT | FFT_EXTRACT, 4, { 0x53, 0x45, 0x44, 0x42 }, // "SEDB"
		0, MinusString, MinusString,
		"Square Enix SEDB resource container (.rps/.txb/.shd/.phb/.lyb, Dragon Quest X)" },

	// FF_MPH_ARC = 476 (Metroid Prime Hunters SNDFILE archive)
	{ FF_MPH_ARC, FF_MPH_ARC, 0, "SNDFILE", ".arc", ".arc", ".arc",
		FFT_VALID | FFT_ARCHIVE | FFT_CUT | FFT_EXTRACT, 8, { 'S', 'N', 'D', 'F', 'I', 'L', 'E', 0 },
		0, MinusString, MinusString,
		"Metroid Prime Hunters SNDFILE archive (.arc, Nintendo DS; fully extracted)" },

	// FF_MPH_MODEL = 477 (Metroid Prime Hunters model)
	{ FF_MPH_MODEL, FF_MPH_MODEL, 0, "MODEL", "_Model.bin", "_Model.bin", "_Model.bin",
		FFT_VALID | FFT_CUT | FFT_EXTRACT, 0, { 0 },
		0, MinusString, MinusString,
		"Metroid Prime Hunters model (_Model.bin, Nintendo DS; converted to .glb with PNG textures)" },
	// FF_BINK = 478
	{ FF_BINK, FF_BINK, 0, "BINK", ".bik", ".bik", ".bik",
		FFT_VALID, 0, { 0 }, 0, MinusString, MinusString,
		"Bink 1 video (.bik / BIKb-BIKk; RAD Game Tools; identified only, passed through unchanged)" },

	// FF_BINK2 = 479
	{ FF_BINK2, FF_BINK2, 0, "BINK2", ".bk2", ".bk2", ".bk2",
		FFT_VALID, 0, { 0 }, 0, MinusString, MinusString,
		"Bink 2 video (.bk2 / KB2; RAD Game Tools; identified only, passed through unchanged)" },

	// FF_DPG = 480
	{ FF_DPG, FF_DPG, 0, "DPG", ".dpg", ".dpg", ".dpg",
		FFT_VALID, 0, { 0 }, 0, MinusString, MinusString,
		"Nintendo DS DPG video (.dpg / DPG0-DPG4; MoonShell; identified only, passed through unchanged)" },

	// FF_HVQM4 = 481
	{ FF_HVQM4, FF_HVQM4, 0, "HVQM4", ".h4m", ".h4m", ".h4m",
		FFT_VALID, 0, { 0 }, 0, MinusString, MinusString,
		"GameCube / Wii HVQM4 video (.h4m / HVQM4 1.3, 1.5; Hudson Soft; identified only, passed through unchanged)" },

	// FF_MIVF = 482
	{ FF_MIVF, FF_MIVF, 0, "MIVF", ".mivf", ".mivf", ".mivf",
		FFT_VALID, 0, { 0 }, 0, MinusString, MinusString,
		"Nintendo 3DS MIVF video (.mivf / MIVF; identified only, passed through unchanged)" },

	// FF_RVID = 483
	{ FF_RVID, FF_RVID, 0, "RVID", ".rvid", ".rvid", ".rvid",
		FFT_VALID, 0, { 0 }, 0, MinusString, MinusString,
		"Nintendo DS RocketVideo (.rvid / RVID; identified only, passed through unchanged)" },

	// FF_MOBICLIP = 484
	{ FF_MOBICLIP, FF_MOBICLIP, 0, "MOBICLIP", ".mo", ".mo", ".mo",
		FFT_VALID, 0, { 0 }, 0, MinusString, MinusString,
		"MobiClip video (.mo / MOC2, MOC3, MOC5; Nintendo DS / Wii; identified only, passed through unchanged)" },

	// FF_BPK = 485
	{ FF_BPK, FF_BPK, 0, "BPK", ".bpk", ".bpk", ".bpk",
		FFT_VALID, 0, { 0 }, 0, MinusString, MinusString,
		"Nintendo 3DS Swapdoodle / Swapnote BPK1 (.bpk / BPK1; identified only, passed through unchanged)" },

	// FF_FLIPNOTE = 486
	{ FF_FLIPNOTE, FF_FLIPNOTE, 0, "FLIPNOTE", ".ppm", ".ppm", ".ppm",
		FFT_VALID, 0, { 0 }, 0, MinusString, MinusString,
		"Flipnote Studio movie (.ppm / PARA, Nintendo DSi; .kwz / KFH, Nintendo 3DS; identified only, passed through unchanged; mobipeg converts them)" },

	// FF_FVDS = 487
	{ FF_FVDS, FF_FVDS, 0, "FVDS", ".fv", ".fv", ".fv",
		FFT_VALID, 0, { 0 }, 0, MinusString, MinusString,
		"FastVideo DS (.fv / FVDS; Nintendo DS; identified only, passed through unchanged)" },

	// FF_VXDS = 488
	{ FF_VXDS, FF_VXDS, 0, "VXDS", ".vx", ".vx", ".vx",
		FFT_VALID, 0, { 0 }, 0, MinusString, MinusString,
		"VX video (.vx / VXDS; Nintendo DS; identified only, passed through unchanged)" },

	// FF_NMCR = 489 (Nitro multi cell resource)
	{ FF_NMCR, FF_NMCR, 0, "NMCR", ".nmcr", ".szs", ".rcmn",
		FFT_VALID | FFT_CUT | FFT_DECODE, 4, { 0x52, 0x43, 0x4d, 0x4e }, // "RCMN"
		0, MinusString, MinusString, "Nintendo DS Multi Cell resource" },
	// FF_NMAR = 490 (Nitro multi animation resource)
	{ FF_NMAR, FF_NMAR, 0, "NMAR", ".nmar", ".szs", ".ramn",
		FFT_VALID | FFT_CUT | FFT_DECODE, 4, { 0x52, 0x41, 0x4d, 0x4e }, // "RAMN"
		0, MinusString, MinusString, "Nintendo DS Multi Animation resource" },

	// FF_FSPACK = 491 (Nintendo DS FileSystemPacked archive)
	// No magic: validated bank table (see IsFsPack).
	{ FF_FSPACK, FF_FSPACK, 0, "FSPACK", ".pak", ".pak", ".pak",
		FFT_VALID | FFT_ARCHIVE | FFT_CUT | FFT_EXTRACT, 0, { 0 },
		0, MinusString, MinusString,
		"Nintendo DS FileSystemPacked archive (.pak / FileSystem.pak; American Girl: Julie Finds a Way)" },

	// FF_N
	{ 0 }
};

//
///////////////////////////////////////////////////////////////////////////////
//////////////////////////////   FileTypeTab[]   //////////////////////////////
///////////////////////////////////////////////////////////////////////////////

const KeywordTab_t cmdtab_FileType[] = { // INFO: cmd->opt := ff_attrib_t

	{ FF_YAZ0, "YAZ", "YAZ0", 0x103 }, { FF_YAZ1, "YAZ1", 0, 0x103 }, { FF_XYZ, "XYZ", 0, 0x103 },
	{ FF_BZ, "BZ", 0, 0x103 }, { FF_YBZ, "YBZ", 0, 0x103 }, { FF_BZIP2, "BZ2", "BZIP2", 0x103 },
	{ FF_LZ, "LZ", 0, 0x103 }, { FF_YLZ, "YLZ", 0, 0x103 }, { FF_LZMA, "LZMA", 0, 0x103 },
	{ FF_XZ, "XZ", 0, 0x3 }, { FF_U8, "U8", 0, 0x10f05 }, { FF_WU8, "WU8", 0, 0x10f05 },
	{ FF_RARC, "ARC", "RARC", 0xe05 }, { FF_BRRES, "BRES", "BRRES", 0xe05 },
	{ FF_BREFF, "BREFF", "REFF", 0x605 }, { FF_BREFT, "BREFT", "REFT", 0xe05 },
	{ FF_RKC, "RKC", 0, 0xe05 }, { FF_PACK, "PACK", 0, 0xe05 },
	{ FF_USE_LTA, "USE-LTA", "USELTA", 0x1 }, { FF_LTA, "", "LTA", 0xe05 },
	{ FF_LFL, "LFL", 0, 0xe05 }, { FF_CHR, "CHR", "CHR0", 0x861 }, { FF_CLR, "CLR", "CLR0", 0x861 },
	{ FF_MDL, "MDL", "MDL0", 0x9861 }, { FF_PAT, "PAT", "PAT0", 0x3821 },
	{ FF_SCN, "SCN", "SCN0", 0x861 }, { FF_SHP, "SHP", "SHP0", 0x861 },
	{ FF_SRT, "SRT", "SRT0", 0x861 }, { FF_TEX, "TEX", "TEX0", 0x3829 },
	{ FF_TEX_CT, "TEX", "TEX+CT", 0xb829 }, { FF_TEX_CT, "TEX-CT", "TEX0", 0xb829 },
	{ FF_TEX_CT, "TEXCT", 0, 0xb829 }, { FF_CTDEF, "CT-DEF", "CTDEF", 0x7011 },
	{ FF_CT0_CODE, "C0CODE", "CT0-CODE", 0x1 }, { FF_CT0_CODE, "CT0CODE", 0, 0x1 },
	{ FF_CT0_DATA, "C0DATA", "CT0-DATA", 0x1 }, { FF_CT0_DATA, "CT0DATA", 0, 0x1 },
	{ FF_CT1_CODE, "C1CODE", "CT1-CODE", 0x1 }, { FF_CT1_CODE, "CT1CODE", 0, 0x1 },
	{ FF_CT1_DATA, "C1DATA", "CT1-DATA", 0x9801 }, { FF_CT1_DATA, "CT1DATA", "CTCODE", 0x9801 },
	{ FF_CUP1, "CUP1", 0, 0x1 }, { FF_CRS1, "CRS1", 0, 0x1 }, { FF_MOD1, "MOD1", 0, 0x1 },
	{ FF_MOD2, "MOD2", 0, 0x1 }, { FF_OVR1, "OVR1", 0, 0x1 },
	{ FF_LE_BIN, "LE-BIN", "LEBIN", 0x9801 }, { FF_LEX, "LEX", 0, 0x3801 },
	{ FF_LEX_TXT, "LEX-TXT", "LEXTXT", 0x7011 }, { FF_LPAR, "LPAR", 0, 0x7011 },
	{ FF_LEDEF, "LE-DEF", "LEDEF", 0x7011 }, { FF_LEDIS, "LE-DIS", "LEDIS", 0x3011 },
	{ FF_LEREF, "LE-REF", "LEREF", 0x3011 }, { FF_LESTR, "LE-STR", "LESTR", 0x3011 },
	{ FF_SHA1REF, "SHA1REF", 0, 0x2011 }, { FF_SHA1ID, "SHA1ID", 0, 0x2011 },
	{ FF_PREFIX, "PREFIX", 0, 0x3011 }, { FF_MTCAT, "MTCAT", 0, 0x3011 },
	{ FF_CT_SHA1, "CT-SHA1", "CTSHA1", 0x11 }, { FF_MDL_TXT, "MDL-TXT", "MDLTXT", 0x11 },
	{ FF_PAT_TXT, "PAT-TXT", "PATTXT", 0x7011 }, { FF_CHR_TXT, "CHR-TXT", "CHRTXT", 0x7011 },
	{ FF_SRT_TXT, "SRT-TXT", "SRTTXT", 0x7011 }, { FF_VIS, "VIS", "VIS0", 0x861 },
	{ FF_VIS_TXT, "VIS-TXT", "VISTXT", 0x7011 }, { FF_CLR_TXT, "CLR-TXT", "CLRTXT", 0x7011 },
	{ FF_SHP_TXT, "SHP-TXT", "SHPTXT", 0x7011 }, { FF_SCN_TXT, "SCN-TXT", "SCNTXT", 0x7011 },
	{ FF_TPL, "TPL", 0, 0x3809 }, { FF_TPLX, "TPL", "TPLX", 0x3809 },
	{ FF_CUPICON, "CUPICON", "TPL", 0x2009 }, { FF_CUPICON, "TPLX", 0, 0x2009 },
	{ FF_BTI, "BTI", "BTIENV", 0x3809 }, { FF_BTI, "BTIMAT", 0, 0x3809 },
	{ FF_BREFT_IMG, "BREFT-IMG", "BREFTIMG", 0x3809 }, { FF_BREFT_IMG, "BT-IMG", "BTIMG", 0x3809 },
	{ FF_BMG, "BMG", "MESGBMG1", 0x3801 }, { FF_BMG, "BMG", "GSEM1GMB", 0x3801 },
	{ FF_BMG_TXT, "BMG-TXT", "BMGTXT", 0x3011 },
	{ FF_KCL, "KCL", 0, 0xb801 }, { FF_KCL_TXT, "KCL-TXT", "KCLTXT", 0x7011 },
	{ FF_WAV_OBJ, "WAV-OBJ", "WAVOBJ", 0x7011 }, { FF_SKP_OBJ, "SKP-OBJ", "SKPOBJ", 0x7011 },
	{ FF_KMP, "KMP", 0, 0x3801 }, { FF_KMP_TXT, "KMP-TXT", "KMPTXT", 0x7011 },
	{ FF_ITEMSLT, "ITEMSLT", "SLT", 0x1 }, { FF_ITEMSLT_TXT, "ITEMSLT-TXT", "ITEMSLTTXT", 0x11 },
	{ FF_KMG, "KMG", 0, 0x3001 }, { FF_KMG_TXT, "KMG-TXT", "KMGTXT", 0x7011 },
	{ FF_KRM, "KRM", 0, 0x1 }, { FF_KRM_TXT, "KRM-TXT", "KRMTXT", 0x11 }, { FF_KRT, "KRT", 0, 0x1 },
	{ FF_KRT_TXT, "KRT-TXT", "KRTTXT", 0x11 }, { FF_OBJFLOW, "OBFLOW", "OBJFLOW", 0x3001 },
	{ FF_OBJFLOW_TXT, "OBJFLOW-TXT", "OBJFLOWTXT", 0x7011 },
	{ FF_OBJFLOW_TXT, "OF-TXT", "OFTXT", 0x7011 }, { FF_GH_ITEM, "GH-ITEM", "GHITEM", 0x3001 },
	{ FF_GH_ITEM_TXT, "GH-ITEM-TXT", "GHITEMTXT", 0x7011 },
	{ FF_GH_ITEM_TXT, "GI-TXT", "GITXT", 0x7011 }, { FF_GH_IOBJ, "GH-IOBJ", "GHIOBJ", 0x3001 },
	{ FF_GH_IOBJ_TXT, "GH-IOBJ-TXT", "GHIOBJTXT", 0x7011 }, { FF_GH_IOBJ_TXT, "GIOTXT", 0, 0x7011 },
	{ FF_GH_KART, "GH-KART", "GHKART", 0x3001 },
	{ FF_GH_KART_TXT, "GH-KART-TXT", "GHKARTTXT", 0x7011 },
	{ FF_GH_KART_TXT, "GK-TXT", "GKTXT", 0x7011 }, { FF_GH_KOBJ, "GH-KOBJ", "GHKOBJ", 0x3001 },
	{ FF_GH_KOBJ_TXT, "GH-KOBJ-TXT", "GHKOBJTXT", 0x7011 }, { FF_GH_KOBJ_TXT, "GKOTXT", 0, 0x7011 },
	{ FF_DRIVER, "DRIVER", "DRV", 0x1 }, { FF_VEHICLE, "VEH", "VEHICLE", 0x1 },
	{ FF_BRASD, "BRASD", 0, 0x1 }, { FF_RKG, "RKG", 0, 0x1 }, { FF_RKCO, "RKCO", 0, 0x1 },
	{ FF_STATICR, "REL", "STATICR", 0x8001 }, { FF_DOL, "DOL", 0, 0x8401 },
	{ FF_GCT, "GCT", 0, 0x1 }, { FF_GCT_TXT, "GCT", "GCT-TXT", 0x1 },
	{ FF_GCT_TXT, "GCTTXT", 0, 0x1 }, { FF_GCH, "GCH", 0, 0x1 }, { FF_WCH, "WCH", 0, 0x1 },
	{ FF_WPF, "WPF", 0, 0x1 }, { FF_XPF, "XPF", 0, 0x1 }, { FF_DISTRIB, "DISTRIB", 0, 0x11 },
	{ FF_PNG, "PNG", 0, 0x3089 }, { FF_PORTDB, "PORTDB", 0, 0x81 },
	{ FF_SCRIPT, "SCRIPT", 0, 0x91 }, { FF_JSON, "JSON", 0, 0x91 }, { FF_SH, "SH", 0, 0x91 },
	{ FF_BASH, "BASH", "SH", 0x91 }, { FF_PHP, "PHP", 0, 0x91 },
	{ FF_MAKEDOC, "MAKEDOC", "MD", 0x91 }, { FF_DIRECTORY, "DIRECTORY", 0, 0x80 },
	{ FF_PLT0, "PLT0", 0, 0x3809 }, { FF_BRLYT, "BRLYT", 0, 0x3001 },
	{ FF_BRLAN, "BRLAN", 0, 0x3001 }, { FF_BFLYT, "BFLYT", 0, 0x3001 },
	{ FF_BCLYT, "BCLYT", 0, 0x3001 }, { FF_BNTX, "BNTX", 0, 0x3001 }, { FF_GFA, "GFA", 0, 0x3001 },
	{ FF_BCH, "BCH", 0, 0x3001 }, { FF_BCRES, "BCRES", "CGFX", 0x3001 },
	{ FF_CMAB, "CMAB", 0, 0x3809 }, { FF_AJPG, "AJPG", "AJPG", 0x0100 },
	{ FF_RST, "RST", "0TSR", 0xe05 }, { FF_RST_TOC, "RST-TOC", "0SERCOTE", 0xc05 },
	{ FF_THP, "THP", "THP", 0x3801 }, { FF_MSBT, "MSBT", "MSGSTDBN", 0x3001 },
	{ FF_MSBP, "MSBP", "MSGPRJBN", 0x3001 }, { FF_MSBF, "MSBF", "MSGFLWBN", 0x3001 },
	{ FF_MSBT_TXT, "MSBT-TXT", "MSBTTXT", 0x7011 }, { FF_MSBP_TXT, "MSBP-TXT", "MSBPTXT", 0x7011 },
	{ FF_MSBF_TXT, "MSBF-TXT", "MSBFTXT", 0x7011 }, { FF_SDAT, "SDAT", "SDAT", 0x3801 },
	{ FF_BCSAR, "BCSAR", "CSAR", 0x3801 }, { FF_BFSAR, "BFSAR", "FSAR", 0x3801 },
	{ FF_BCWAR, "BCWAR", "CWAR", 0x3801 }, { FF_BFWAR, "BFWAR", "FWAR", 0x3801 },
	{ FF_BCGRP, "BCGRP", "CGRP", 0x3801 }, { FF_BFGRP, "BFGRP", "FGRP", 0x3801 },
	{ FF_GTX, "GTX", "GFX2", 0x3001 }, { FF_FZIP, "FZIP", "FZIP", 0x103 },
	{ FF_GVR, "GVR", "GCIX", 0x3809 }, { FF_SMDH, "SMDH", 0, 0x3009 },
	{ FF_SARC, "SARC", "SARC", 0xe05 }, { FF_AAMP, "AAMP", "AAMP", 0x3001 },
	{ FF_BFMA, "BFMA", "BFMA", 0xe05 }, { FF_ZLIB, "ZLIB", "ZLIB", 0x103 },
	{ FF_ZLIB, "DEFLATE", 0, 0x103 }, { FF_ZSTD, "ZSTD", "ZSTD", 0x103 },
	{ FF_ZSTD, "ZST", "ZST", 0x103 }, { FF_ZSTD, "ZS", "ZS", 0x103 },
	{ FF_LZ4, "LZ4", "LZ4", 0x103 }, { FF_NSBTX, "NSBTX", "BTX0", 0x3829 },
	{ FF_NFTR, "NFTR", "FNTR", 0x3809 }, { FF_BNFR, "BNFR", "RNFB", 0x3809 },
	{ FF_BNLL, "BNLL", "LLNB", 0x3001 }, { FF_BNCL, "BNCL", "LCNB", 0x3001 },
	{ FF_BNBL, "BNBL", "LBNB", 0x3001 }, { FF_VLX, "VLX", 0, 0x103 },
	{ FF_PUCRUNCH, "PUCRUNCH", "PCRUNCH", 0x103 }, { FF_LZX, "LZX", 0, 0x103 },
	{ FF_DIFF, "DIFF", 0, 0x103 }, { FF_LZOVL, "LZOVL", "OVL", 0x103 },
	{ FF_ALAR, "ALAR", 0, 0xe05 }, { FF_DARC, "DARC", 0, 0xe05 }, { FF_SADL, "SADL", 0, 0x861 },
	{ FF_NCER, "NCER", "RECN", 0x3001 }, { FF_NANR, "NANR", "RNAN", 0x3001 },
	{ FF_NUT, "NUT", "NTP3", 0x3809 }, { FF_NUD, "NUD", "NDP3", 0x3001 },
	{ FF_DTLS, "DTLS", "LS", 0xe05 }, { FF_NUMSHB, "NUMSHB", "SSBH", 0x3001 },
	{ FF_UE4_PAK, "PAK", "UE4PAK", 0xe05 }, { FF_SMASH_ARC, "DATA-ARC", "SMASHARC", 0xe05 }, { FF_SMASH_ARC, "SMASH-ARC", "SMASH-ARC", 0xe05 },
	{ FF_PRC, "PRC", "PARAM", 0x3001 }, { FF_CNUT, "CNUT", "SQIR", 0xe05 },
	{ FF_CMP, "CMP", 0, 0x103 }, { FF_HSF, "HSF", "HSFV", 0x3001 },
	{ FF_HSD, "HSD", "HALDAT", 0x3001 }, { FF_BNFM, "BNFM", 0, 0x3001 },
	{ FF_XPCK, "XPCK", "XC", 0xe05 }, { FF_XIMG, "XIMG", "XI", 0x3809 },
	{ FF_ZTAB, "ZTAB", 0, 0xe05 }, { FF_GLG, "GLG", "RLG", 0x3001 }, { FF_MDR, "MDR", 0, 0xe05 },
	{ FF_MSH, "MSH", "PMSH", 0x3001 }, { FF_MOD, "MOD", "NDL3", 0x3001 },
	{ FF_PERS, "PERS", "FRAGMENT", 0x3001 }, { FF_PVOL, "PVOL", 0, 0xe05 },
	{ FF_STPK, "STPK", "SRD", 0xe05 }, { FF_G1M, "G1M", 0, 0x3001 }, { FF_G1T, "G1T", 0, 0x3809 },
	{ FF_G4PKM, "G4PKM", 0, 0x3001 }, { FF_LMD, "LMD", 0, 0x3001 },
	{ FF_XMSG, "XMSG", "MESS", 0xe05 }, { FF_NWR_LEVELINFO, "NWR-LEVELINFO", "LEVELINFO", 0xe05 },
	{ FF_NWR_ANIMTILES, "NWR-ANIMTILES", "ANIMTILES", 0xe05 },
	{ FF_NSMBW_CHK, "BGCHK", "BGCHK", 0x3001 }, { FF_NSMBW_CHK, "NSMBW-CHK", "NSMBW-CHK", 0x3001 }, { FF_KPBIN, "KPBIN", "KP_M", 0xe05 },
	{ FF_KPMAP, "KPMAP", 0, 0x3001 }, { FF_CHANS, "CHANS", "RCHE", 0xe05 },
	{ FF_RLG, "RLG", 0, 0x3001 }, { FF_GAR, "GAR", "ZAR", 0xe05 }, { FF_CTXB, "CTXB", 0, 0x3809 },
	{ FF_TMPK, "TMPK", 0, 0xe05 }, { FF_NXARC, "NXARC", "RAXN", 0xe05 },
	{ FF_APAK, "APAK", 0, 0xe05 }, { FF_PKZ, "PKZ", 0, 0xe05 }, { FF_VIBS, "VIBS", 0, 0xe05 },
	{ FF_PG_DAT, "PG-DAT", "PGDAT", 0xe05 }, { FF_WTA, "WTA", 0, 0xe05 },
	{ FF_GFPAK, "GFPAK", "GFLXPACK", 0xe05 }, { FF_BARS, "BARS", 0, 0xe05 },
	{ FF_NLG_DICT, "NLG-DICT", "DICT", 0xe05 }, { FF_TXTG, "TXTG", "6PK0", 0xe05 },
	{ FF_NLOC, "NLOC", 0, 0x3001 }, { FF_XLNK, "XLNK", "BSLNK", 0x3001 },
	{ FF_ROMFS, "ROMFS", "IVFC", 0xe05 }, { FF_XTX, "XTX", "DFVN", 0xe05 },
	{ FF_TVOL, "TVOL", 0, 0xe05 }, { FF_TXE, "TXE", 0, 0x3809 }, { FF_MTXT, "MTXT", 0, 0xe05 },
	{ FF_SIR0, "SIR0", 0, 0xe05 }, { FF_TEX3DS, "TEX3DS", "TEX", 0x3809 },
	{ FF_PTLG, "PTLG", "RLT", 0xe05 },
	// Super Mario Strikers (GameCube) names the same container .glt, which
	// ExtractPTLGArchive() already accepts; without this the name did not
	// resolve and nothing could tell that a .glt destination was not PTLG.
	{ FF_PTLG, "GLT", 0, 0xe05 }, { FF_BCSTM, "BCSTM", "CSTM", 0x3801 },
	{ FF_BFSTM, "BFSTM", "FSTM", 0x3801 }, { FF_BCWAV, "BCWAV", "CWAV", 0x3801 },
	{ FF_BFWAV, "BFWAV", "FWAV", 0x3801 }, { FF_BNSH, "BNSH", 0, 0x3001 },
	{ FF_NDS_BANNER, "NDS-BANNER", "NDSBANNER", 0x3009 }, { FF_IMET, "IMET", 0, 0xe05 },
	{ FF_IMD5, "IMD5", 0, 0x9 }, { FF_WIBN, "WIBN", 0, 0x3009 },
	{ FF_NCGR, "NCGR", "RGCN", 0x3009 }, { FF_NCLR, "NCLR", "RLCN", 0x3009 },
	{ FF_NSCR, "NSCR", "RCSN", 0x3009 }, { FF_NSBMD, "NSBMD", "BMD0", 0x9 },
	{ FF_NSBCA, "NSBCA", "BCA0", 0x1 }, { FF_NSBTA, "NSBTA", "BTA0", 0x1 },
	{ FF_NSBTP, "NSBTP", "BTP0", 0x1 }, { FF_NSBVA, "NSBVA", "BVA0", 0x1 },
	{ FF_NSBMA, "NSBMA", "BMA0", 0x1 }, { FF_MIO, "MIO", 0, 0xe05 },
	{ FF_ZDAT, "ZDAT", "ZDAT", 0xe05 }, { FF_SFX, "SFX", 0, 0xe05 },
	{ FF_VFF, "VFF", "VFF", 0xe05 }, { FF_IQIPACK, "IQIPACK", "PACK", 0xe05 },
	{ FF_CPK, "CPK", 0, 0xe05 }, { FF_WMB, "WMB", 0, 0xe05 },
	{ FF_RFL_RES, "RFL-RES", "RFLRES", 0xe05 }, { FF_BTGA, "BTGA", 0, 0x3809 },
	{ FF_BTGA, "LGA", 0, 0x3809 }, { FF_DMPBM, "DMPBM", 0, 0x3809 }, { FF_STEX, "STEX", 0, 0x3809 },
	{ FF_CMB, "CMB", 0, 0x3809 }, { FF_BCMA, "BCMA", "BCMA", 0xe05 },
	{ FF_BCFNT, "BCFNT", "CFNT", 0x3009 }, { FF_BCFNT, "BFFNT", "FFNT", 0x3009 },
	{ FF_BFSHA, "BFSHA", "FSHA", 0xe05 }, { FF_SHARC, "SHARC", "SHAA", 0xe05 },
	{ FF_SHARCFB, "SHARCFB", "SHAB", 0xe05 }, { FF_VFXB, "VFXB", "VFXB", 0xe05 },
	{ FF_BEA, "BEA", "SCNE", 0xe05 }, { FF_RSTB, "RSTB", "RSTB", 0xe05 },
	{ FF_WTB, "WTB", "WTB", 0xe05 }, { FF_NUSHDB, "NUSHDB", "SSBH", 0x3001 },
	{ FF_NUMATB, "NUMATB", "SSBH", 0x3001 }, { FF_NUSKTB, "NUSKTB", "SSBH", 0x3001 },
	{ FF_NUFXLB, "NUFXLB", "SSBH", 0x3001 }, { FF_NUMDLB, "NUMDLB", "SSBH", 0x3001 },
	{ FF_NUHLPB, "NUHLPB", "SSBH", 0x3001 }, { FF_NULSTB, "NULSTB", "SSBH", 0x3001 },
	{ FF_NURPDB, "NURPDB", "SSBH", 0x3001 }, { FF_NUANMB, "NUANMB", "SSBH", 0x3001 },
	{ FF_NTTF, "NTTF", 0, 0x1409 }, { FF_NTTF, "BNTTF", 0, 0x1409 },
	{ FF_MPBIN, "MPBIN", "MPB", 0xe05 }, { FF_ATB, "ATB", 0, 0xe05 },
	{ FF_PTD, "PTD", "PDT", 0xe05 }, { FF_HBDF, "HBDF", "HSDF", 0x3001 },
	{ FF_LZBIN, "LZBIN", 0, 0xe05 }, { FF_SHDVAR, "SHDVAR", "SVT", 0x3001 },
	{ FF_SHDVAR, "SHDVARTBL", 0, 0x3001 }, { FF_DDS, "DDS", 0, 0x3009 },
	{ FF_ASTC, "ASTC", 0, 0x3009 }, { FF_EFFN, "EFFN", "EFF", 0xe05 }, { FF_EFFN, "EFF", 0, 0xe05 },
	{ FF_XB, "XB", 0, 0x3001 }, { FF_MPMESS, "MPMESS", 0, 0xe05 },
	{ FF_MPBOARD, "MPBOARD", 0, 0x3001 }, { FF_BGLPBD, "BGLPBD", 0, 0x3001 },
	{ FF_XMB, "XMB", "XMB ", 0x3001 }, { FF_ADJB, "ADJB", 0, 0x3001 },
	{ FF_FEDMODEL, "FEDMODEL", "FEDM", 0x3001 }, { FF_FEDTEX, "FEDTEX", "FEDT", 0x3001 },
	{ FF_FEDSKEL, "FEDSKEL", "FEDS", 0x3001 }, { FF_SANIM, "SANIM", 0, 0xe05 },
	{ FF_J3DBMD, "J3DBMD", 0, 0x3001 }, { FF_J3DBDL, "J3DBDL", 0, 0x3001 },
	{ FF_RZPK, "RZPK", "RZPK", 0xe05 }, { FF_TTMODEL, "TTMODEL", 0, 0x3001 },
	{ FF_CSB, "CSB", 0, 0x3001 }, { FF_CTB, "CTB", 0, 0x3001 }, { FF_LMMDL, "LMMDL", 0, 0x3001 },
	{ FF_LMBIN, "LMBIN", 0, 0x3001 }, { FF_PIKMOD, "PIKMOD", 0, 0x3001 },
	{ FF_PIKARC, "PIKARC", 0, 0xe05 }, { FF_WWRSC, "WWRSC", 0, 0xe05 },
	{ FF_LMJMP, "LMJMP", 0, 0xe05 }, { FF_LMKEY, "LMKEY", 0, 0xe05 },
	{ FF_LMTMB, "LMTMB", 0, 0xe05 }, { FF_LMGEB, "LMGEB", 0, 0xe05 },
	{ FF_LMSLK, "LMSLK", 0, 0xe05 }, { FF_LMSLS, "LMSLS", 0, 0xe05 },
	{ FF_WWMODEL, "WWMODEL", 0, 0x3001 }, { FF_GFMODEL, "GFMODEL", "GFMODEL", 0x3001 },
	{ FF_GFTEX, "GFTEX", "GFTEX", 0x3809 }, { FF_GFMOT, "GFMOT", "GFMOT", 0xe05 },
	{ FF_GFMPACK, "GFMPACK", "GFMPACK", 0xe05 }, { FF_GFPKG, "GFPKG", "GFPKG", 0xe05 },
	{ FF_GFLX, "GFLX", "GFLXPACK", 0xe05 }, { FF_GF1MOT, "GF1MOT", "GF1MOT", 0xe05 },
	{ FF_MTMOD, "MTMOD", "MTMOD", 0x3001 }, { FF_MTTEX, "MTTEX", "MTTEX", 0x3809 },
	{ FF_MTMRL, "MTMRL", "MTMRL", 0xe05 }, { FF_MTMFX, "MTMFX", "MTMFX", 0xe05 },
	{ FF_MBN, "MBN", 0, 0x3001 }, { FF_IPK, "IPK", 0, 0xe05 },
	{ FF_CS_DCT, "CS_DCT", "CS_DCT", 0xe05 }, { FF_DSP, "DSP", "DSP", 0x3801 },
	{ FF_HUFF, "HUFF", 0, 0x103 }, { FF_ZMB, "ZMB", 0, 0x3001 }, { FF_PK2, "PK2", "PK2", 0xe05 },
	{ FF_MPT, "MPT", "MPT", 0x3809 }, { FF_AFS, "AFS", "AFS", 0xe05 },
	{ FF_THOR, "THOR", "THOR", 0xe05 }, { FF_OPOONA_MOL, "MOL", "OPOONA-MOL", 0xe05 },
	{ FF_OPOONA_MOT, "MOT", "OPOONA-MOT", 0xe05 }, { FF_TE_ZIP, "TE-ZIP", "TE-ZIP", 0xe05 },
	{ FF_G3RES, "G3RES", "G3RES", 0xe05 }, { FF_CHNK, "CHNK", "CHNK", 0xe05 },
	{ FF_MAGMA_FAT, "MAGMA-FAT", "MAGMA-FAT", 0xe05 },
	{ FF_MAGMA_BF, "MAGMA-BF", "MAGMA-BF", 0xe05 },
	{ FF_VOICE_SONG, "SONG", "VOICE-SONG", 0xe05 },
	{ FF_VOICE_AMC, "AMC", "VOICE-AMC", 0xe05 },
	{ FF_VOICE_AMS, "AMS", "VOICE-AMS", 0xe05 },
	{ FF_VOICE_PALCAT, "PALCAT", "VOICE-PALCAT", 0xe05 },
	{ FF_VOICE_PALSEQ, "PALSEQ", "VOICE-PALSEQ", 0xe05 },
	{ FF_DOGISLAND_WDS, "WDS", "DOGISLAND-WDS", 0xe05 },
	{ FF_DOGISLAND_WDB, "WDB", "DOGISLAND-WDB", 0xe05 },
	{ FF_DOGISLAND_YOBJ, "YOBJ", "DOGISLAND-YOBJ", 0xe05 },
	{ FF_DOGISLAND_PMS, "PMS", "DOGISLAND-PMS", 0xe05 },
	{ FF_DOGISLAND_MTT, "MTT", "DOGISLAND-MTT", 0xe05 },
	{ FF_DOGISLAND_CPRM, "CPRM", "DOGISLAND-CPRM", 0xe05 },
	{ FF_DOGISLAND_SCRIPT, "EFI", "DOGISLAND-SCRIPT", 0xe05 },
	{ FF_DOGISLAND_MPQ, "MPQ", "DOGISLAND-MPQ", 0xe05 },
	{ FF_MURAMASA_FCMP, "FCMP", "MURAMASA-FCMP", 0xe05 },
	{ FF_MURAMASA_OTB, "OTB", "MURAMASA-OTB", 0xe05 },
	{ FF_MURAMASA_NSI, "NSI", "MURAMASA-NSI", 0xe05 },
	{ FF_REDSTEEL2_ABE, "ABE", "REDSTEEL2-ABE", 0xe05 },
	{ FF_REDSTEEL2_REL, "RELMOD", "REDSTEEL2-REL", 0xe05 },
	{ FF_ZACKWIKI_TM2, "TM2", "ZACKWIKI-TM2", 0xe05 },
	{ FF_ZACKWIKI_PPG, "PPG", "ZACKWIKI-PPG", 0xe05 },
	{ FF_ZACKWIKI_TSB, "TSB", "ZACKWIKI-TSB", 0xe05 },
	{ FF_ZACKWIKI_WHD, "WHD", "ZACKWIKI-WHD", 0xe05 },
	{ FF_ZACKWIKI_MDS, "MDS", "ZACKWIKI-MDS", 0xe05 },
	{ FF_ZACKWIKI_SSD, "SSD", "ZACKWIKI-SSD", 0xe05 },
	{ FF_SAFECRACKER_TOC, "TOC", "SAFECRACKER-TOC", 0xe05 },
	{ FF_PAK_TATE, "PAK-TATE", "PAK-TATE", 0xe05 }, { FF_PF2_PIFF, "PIFF", "PF2-PIFF", 0xe05 },
	{ FF_T3PK, "T3PK", "T3PK", 0xe05 }, { FF_MERCURY_ZEN, "ZEN", "MERCURY-ZEN", 0xe05 },
	{ FF_MERCURY_COL, "COL", "MERCURY-COL", 0xe05 },
	{ FF_MERCURY_PST, "PST", "MERCURY-PST", 0xe05 },
	{ FF_MERCURY_MAT, "MAT", "MERCURY-MAT", 0xe05 },
	{ FF_MERCURY_NAV, "NAV", "MERCURY-NAV", 0xe05 },
	{ FF_MERCURY_TEX, "TEXLIST", "MERCURY-TEX", 0xe05 },
	{ FF_OCTOMANIA_SEC, "SEC", "OCTOMANIA-SEC", 0xe05 },
	{ FF_OCTOMANIA_WT, "WT", "OCTOMANIA-WT", 0xe05 },
	{ FF_SPOOKY_EID, "EID", "SPOOKY-EID", 0xe05 },
	{ FF_SPOOKY_AST, "AST", "SPOOKY-AST", 0xe05 },
	{ FF_SPOOKY_SDF, "SDF", "SPOOKY-SDF", 0xe05 },
	{ FF_SPOOKY_GES, "GES", "SPOOKY-GES", 0xe05 },
	{ FF_RFF_HXTB, "HXTB", "RFF-HXTB", 0xe05 }, { FF_RFF_HXCB, "HXCB", "RFF-HXCB", 0xe05 },
	{ FF_RFF_HXAA, "HXAA", "RFF-HXAA", 0xe05 }, { FF_RFF_HXMB, "HXMB", "RFF-HXMB", 0xe05 },
	{ FF_RFF_HXHB, "HXHB", "RFF-HXHB", 0xe05 }, { FF_RFF_HXGB, "HXGB", "RFF-HXGB", 0xe05 },
	{ FF_RFF_HXTP, "HXTP", "RFF-HXTP", 0xe05 }, { FF_RFF_FBTI, "FBTI", "RFF-FBTI", 0xe05 },
	{ FF_HTTYD_RWS, "RWS", "HTTYD-RWS", 0xe05 },
	{ FF_HTTYD_MTD, "MTD", "HTTYD-MTD", 0xe05 },
	{ FF_HTTYD_KRV, "KRV", "HTTYD-KRV", 0xe05 },
	{ FF_BERMUDA_MWT, "MWT", "BERMUDA-MWT", 0xe05 },
	{ FF_BERMUDA_PLANETG, "PLANETG", "BERMUDA-PLANETG", 0xe05 },
	{ FF_BERMUDA_PKI, "PKI", "BERMUDA-PKI", 0xe05 },
	{ FF_BERMUDA_PGF, "PGF", "BERMUDA-PGF", 0xe05 },
	{ FF_AQUAPANIC_RKET, "RKET", "AQUAPANIC-RKET", 0xe05 },
	{ FF_AQUAPANIC_MAT, "MATF", "AQUAPANIC-MAT", 0xe05 },
	{ FF_AQUAPANIC_MB2, "MB2", "AQUAPANIC-MB2", 0xe05 },
	{ FF_AQUAPANIC_VIS, "VISLIST", "AQUAPANIC-VIS", 0xe05 },
	{ FF_AQUAPANIC_LIT, "LIT", "AQUAPANIC-LIT", 0xe05 },
	{ FF_DIABOLIK_RES, "RES", "DIABOLIK-RES", 0xe05 }, { FF_DIG, "DIG", "DIG", 0xe05 },
	{ FF_BOTB_BAG, "BAG", "BOTB-BAG", 0xe05 }, { FF_HKX, "HKX", "HKX", 0xe05 },
	{ FF_T4RES, "T4-RES", "T4-RES", 0xe05 }, { FF_HDVOICE, "HDVOICE", "HDVOICE", 0xe05 },
	{ FF_XTD, "XTD", "XTD", 0xe05 }, { FF_XMD, "XMD", "XMD", 0xe05 },
	{ FF_PFCTEX, "PFCTEX", "PFCTEX", 0xe05 },
	{ FF_BFLAN, "BFLAN", "BFLAN", 0xe05 }, { FF_BCLAN, "BCLAN", "BCLAN", 0xe05 },
	{ FF_BFTTF, "BFTTF", "BFTTF", 0xe05 },
	{ FF_BNVIB, "BNVIB", "NVIB", 0xe05 }, { FF_BNVIB_TXT, "BNVIB-TXT", 0, 0xe05 },
	{ FF_NACP, "NACP", "NACP", 0xe05 }, { FF_NACP_TXT, "NACP-TXT", 0, 0xe05 },
	{ FF_PFS0, "PFS0", "NSP", 0xe05 }, { FF_HFS0, "HFS0", "HFS0", 0xe05 },
	{ FF_NRO, "NRO", "NRO", 0xe05 }, { FF_NRO_TXT, "NRO-TXT", 0, 0xe05 },
	{ FF_NSO, "NSO", "NSO", 0xe05 }, { FF_NSO_TXT, "NSO-TXT", 0, 0xe05 },
	{ FF_CNMT, "CNMT", "CNMT", 0xe05 }, { FF_CNMT_TXT, "CNMT-TXT", 0, 0xe05 },
	{ FF_NPDM, "NPDM", "NPDM", 0xe05 }, { FF_NPDM_TXT, "NPDM-TXT", 0, 0xe05 },
	{ FF_XCI, "XCI", "XCI", 0xe05 },
	{ FF_DAHBWU_STREAM, "STREAM", "DAHBWU-STREAM", 0xe05 },
	{ FF_DAHBWU_TBL, "TBL", "DAHBWU-TBL", 0xe05 },
	{ FF_DAHBWU_CNV, "CNV", "DAHBWU-CNV", 0xe05 },
	{ FF_DAHBWU_AUDPCM, "AUDPCM", "DAHBWU-AUDPCM", 0xe05 },
	{ FF_SEGA_PVR, "SEGA-PVR", "SEGA-PVR", 0xe05 }, { FF_NINJA, "NINJA", "NINJA", 0xe05 },
	{ FF_SOMA_OBP, "OBP", "SOMA-OBP", 0xe05 },
	{ FF_SOMA_BGP, "BGP", "SOMA-BGP", 0xe05 },
	{ FF_SOMA_DAD, "DAD", "SOMA-DAD", 0xe05 },
	{ FF_SOMA_PCS, "PCS", "SOMA-PCS", 0xe05 },
	{ FF_CV_SPR, "SPR", "CV-SPR", 0xe05 }, { FF_BABYZ_WIZ, "WIZ", "BABYZ-WIZ", 0xe05 },
	{ FF_CPAC, "CPAC", "CPAC", 0xe05 },
	{ FF_RL, "RL", "RL", 0x103 },
	{ FF_L5_PAC, "L5-PAC", "L5-PAC", 0xe05 },
	{ FF_SSZL, "SSZL", "SSZL", 0x103 },
	{ FF_VCRA, "VCRA", "VCRA", 0xe05 },
	{ FF_INIO_LZO, "INIO-LZO", "1OZL", 0x103 },
	{ FF_CING_WPF, "CING-WPF", "CINGWPF", 0xe05 },
	{ FF_JUPITER_PCK, "JUPITER-PCK", "JUPITERPCK", 0xe05 },
	{ FF_PROCYON_SWD, "PROCYON-SWD", "SWDL", 0x861 },
	{ FF_PROCYON_SMD, "PROCYON-SMD", "SMDL", 0x861 },
	{ FF_CAMELOT_MDLR, "CAMELOT-MDLR", "MDLR", 0x861 },
	{ FF_TREASURE_MRG, "TREASURE-MRG", "TREASUREMRG", 0xe05 },
	{ FF_CAPCOM_MODS, "CAPCOM-MODS", "MODS", 0x861 },
	{ FF_CAPCOM_GML1, "CAPCOM-GML1", "1LMG", 0x861 },
	{ FF_ATLUS_NDX, "ATLUS-NDX", "ATLUSNDX", 0xe05 },
	{ FF_ARTE_TEX, "ARTE-TEX", "ARTETEX", 0x861 },
	{ FF_SEDB, "SEDB", "SEDB", 0xe05 },
	{ FF_MPH_ARC, "SNDFILE", "SNDFILE", 0xe05 }, { FF_MPH_ARC, "MPH-ARC", "MPH-ARC", 0xe05 },
	{ FF_MPH_MODEL, "MODEL", "MPHMODEL", 0x861 }, { FF_MPH_MODEL, "MPH-MODEL", "MPH-MODEL", 0x861 },
	{ FF_BINK, "BINK", "BINK", 0x3001 }, { FF_BINK2, "BINK2", "BINK2", 0x3001 }, { FF_DPG, "DPG", "DPG", 0x3001 }, { FF_HVQM4, "HVQM4", "HVQM4", 0x3001 }, { FF_MIVF, "MIVF", "MIVF", 0x3001 }, { FF_RVID, "RVID", "RVID", 0x3001 }, { FF_MOBICLIP, "MOBICLIP", "MOBICLIP", 0x3001 }, { FF_BPK, "BPK", "BPK", 0x3001 }, { FF_FLIPNOTE, "FLIPNOTE", "FLIPNOTE", 0x3001 }, { FF_FVDS, "FVDS", "FVDS", 0x3001 }, { FF_VXDS, "VXDS", "VXDS", 0x3001 },
	{ FF_NMCR, "NMCR", "RCMN", 0x3001 }, { FF_NMAR, "NMAR", "RAMN", 0x3001 },
	{ FF_FSPACK, "FSPACK", "FSPACK", 0xe05 },

	{ 0, 0, 0, 0 }
};

//
///////////////////////////////////////////////////////////////////////////////
//////////////////////////////////   E N D   //////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
