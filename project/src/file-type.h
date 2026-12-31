
//
///////////////////////////////////////////////////////////////////////////////
//////   This file is created by a script. Modifications will be lost!   //////
///////////////////////////////////////////////////////////////////////////////

#ifndef SZS_FILE_TYPE_H
#define SZS_FILE_TYPE_H 1

#include "types.h"
#include "dclib-basics.h"

//
///////////////////////////////////////////////////////////////////////////////
////////////////////////////   enum ff_attrib_t   /////////////////////////////
///////////////////////////////////////////////////////////////////////////////

// [[ff_attrib_t]]
typedef enum ff_attrib_t
{
	FFT_VALID = 0x00001, // a valid file format

	FFT_COMPRESS = 0x00002, // is a compression format
	FFT_ARCHIVE = 0x00004, // is a supported archive
	FFT_GRAPHIC = 0x00008, // graphic image format
	FFT_TEXT = 0x00010, // (decoded) text file
	FFT_M_FTYPE = 0x0001e, // mask of file types

	FFT_BRSUB = 0x00020, // is a BRRES sub file
	FFT_BRSUB2 = 0x00040, // have a scondary file structure like a BRSUB
	FFT_EXTERNAL = 0x00080, // external file format
	FFT_TRACK = 0x00100, // can be a track file
	FFT_M_CLASS = 0x001e0, // mask of file classes

	FFT_CREATE = 0x00200, // creation supported
	FFT_EXTRACT = 0x00400, // extracting supported
	FFT_CUT = 0x00800, // 'cut-files' supported
	FFT_DECODE = 0x01000, // decoding supported
	FFT_ENCODE = 0x02000, // encoding supported
	FFT_PARSER = 0x04000, // parser support on encoding
	FFT_PATCH = 0x08000, // patching of binaries
	FFT_LINK = 0x10000, // hardlinks supported
	FFT_M_SUPPORT = 0x1fe00, // mask of supported operations

	FFT_NONE = 0x00000, // none set
	FFT_M_ALL = 0x1ffff // all flags of above

} ff_attrib_t;

//
///////////////////////////////////////////////////////////////////////////////
///////////////////////////   enum file_format_t   ////////////////////////////
///////////////////////////////////////////////////////////////////////////////

// [[file_format_t]]
typedef enum file_format_t
{
	FF_UNKNOWN = 0, // definitley 0

	//--- file modes

	FF_YAZ0, //  1
	FF_YAZ1, //  2
	FF_XYZ, //  3
	FF_BZ, //  4
	FF_YBZ, //  5
	FF_BZIP2, //  6
	FF_LZ, //  7
	FF_YLZ, //  8
	FF_LZMA, //  9
	FF_XZ, // 10

	FF_U8, // 11
	FF_WU8, // 12
	FF_RARC, // 13
	FF_BRRES, // 14
	FF_BREFF, // 15
	FF_BREFT, // 16
	FF_RKC, // 17
	FF_PACK, // 18
	FF_USE_LTA, // 19
	FF_LTA, // 20
	FF_LFL, // 21

	FF_CHR, // 22
	FF_CLR, // 23
	FF_MDL, // 24
	FF_PAT, // 25
	FF_SCN, // 26
	FF_SHP, // 27
	FF_SRT, // 28
	FF_TEX, // 29

	FF_TEX_CT, // 30
	FF_CTDEF, // 31

	FF_CT0_CODE, // 32
	FF_CT0_DATA, // 33
	FF_CT1_CODE, // 34
	FF_CT1_DATA, // 35

	FF_CUP1, // 36
	FF_CRS1, // 37
	FF_MOD1, // 38
	FF_MOD2, // 39
	FF_OVR1, // 40

	FF_LE_BIN, // 41
	FF_LEX, // 42
	FF_LEX_TXT, // 43

	FF_LPAR, // 44
	FF_LEDEF, // 45
	FF_LEDIS, // 46
	FF_LEREF, // 47
	FF_LESTR, // 48
	FF_SHA1REF, // 49
	FF_SHA1ID, // 50
	FF_PREFIX, // 51
	FF_MTCAT, // 52
	FF_CT_SHA1, // 53

	FF_MDL_TXT, // 54

	FF_PAT_TXT, // 55

	FF_TPL, // 56
	FF_TPLX, // 57
	FF_CUPICON, // 58
	FF_BTI, // 59
	FF_BREFT_IMG, // 60

	FF_BMG, // 61
	FF_BMG_TXT, // 62

	FF_KCL, // 63
	FF_KCL_TXT, // 64
	FF_WAV_OBJ, // 65
	FF_SKP_OBJ, // 66

	FF_KMP, // 67
	FF_KMP_TXT, // 68

	FF_ITEMSLT, // 69
	FF_ITEMSLT_TXT, // 70

	FF_KMG, // 71
	FF_KMG_TXT, // 72

	FF_KRM, // 73
	FF_KRM_TXT, // 74

	FF_KRT, // 75
	FF_KRT_TXT, // 76

	FF_OBJFLOW, // 77
	FF_OBJFLOW_TXT, // 78

	FF_GH_ITEM, // 79
	FF_GH_ITEM_TXT, // 80

	FF_GH_IOBJ, // 81
	FF_GH_IOBJ_TXT, // 82

	FF_GH_KART, // 83
	FF_GH_KART_TXT, // 84

	FF_GH_KOBJ, // 85
	FF_GH_KOBJ_TXT, // 86

	FF_DRIVER, // 87
	FF_VEHICLE, // 88

	FF_BRASD, // 89
	FF_RKG, // 90
	FF_RKCO, // 91

	FF_STATICR, // 92
	FF_DOL, // 93

	FF_GCT, // 94
	FF_GCT_TXT, // 95
	FF_GCH, // 96
	FF_WCH, // 97
	FF_WPF, // 98
	FF_XPF, // 99
	FF_DISTRIB, // 100

	FF_PNG, // 101
	FF_PORTDB, // 102

	FF_TXT, // 103
	FF_SCRIPT, // 104
	FF_JSON, // 105
	FF_SH, // 106
	FF_BASH, // 107
	FF_PHP, // 108
	FF_MAKEDOC, // 109

	FF_DIRECTORY, // 110

	// Nintendo DS / Wii U / 3DS formats (added by fork)
	FF_PLT0, // 111 - NDS/Wii BRRES palette
	FF_BRLYT, // 112 - Wii layout binary
	FF_BRLAN, // 113 - Wii layout animation
	FF_BFLYT, // 114 - Wii U/Switch layout binary
	FF_BCLYT, // 115 - 3DS layout binary
	FF_BFLYT_TXT, // 116 - Wii U/Switch layout text (.tflyt)
	FF_BCLYT_TXT, // 117 - 3DS layout text (.ctlyt)
	FF_BNTX, // 118 - Switch texture container (detection only)
	FF_GFA, // 119 - Good-Feel archive (GFAC)
	FF_BCH, // 120 - 3DS CTR H3D container
	FF_BCRES, // 121 - 3DS CGFX/BCRES container
	FF_AJPG, // 122 - Nintendo AJPG/ODH image
	FF_RST, // 123 - Monster Games archive (0TSR)
	FF_RST_TOC, // 124 - Monster Games TOC (0SERCOTE)
	FF_THP, // 125 - Nintendo GameCube/Wii THP video
	FF_MSBT, // 126 - Nintendo Message Studio Binary Text (MsgStdBn)
	FF_MSBP, // 127 - Nintendo Message Studio Binary Project (MsgPrjBn)
	FF_MSBF, // 128 - Nintendo Message Studio Binary Flow (MsgFlwBn)
	FF_MSBT_TXT, // 129 - MSBT text representation
	FF_MSBP_TXT, // 130 - MSBP text representation
	FF_MSBF_TXT, // 131 - MSBF text representation
	FF_SDAT, // 132 - Nintendo DS Sound Archive (SDAT)
	FF_BCSAR, // 133 - Nintendo 3DS Sound Archive (CSAR)
	FF_BFSAR, // 134 - Nintendo Wii U / Switch Sound Archive (FSAR)
	FF_BCWAR, // 135 - Nintendo 3DS Sound Wave Archive (CWAR)
	FF_BFWAR, // 136 - Nintendo Wii U / Switch Sound Wave Archive (FWAR)
	FF_BCGRP, // 137 - Nintendo 3DS Sound Group (CGRP)
	FF_BFGRP, // 138 - Nintendo Wii U / Switch Sound Group (FGRP)
	FF_GTX, // 139 - Wii U GX2 texture/shader container (Gfx2/GTX/GSH)
	FF_RSEQ, // 140 - Nintendo Wii Revolution Sequence (.rseq / .brseq)
	FF_CSEQ, // 141 - Nintendo 3DS CTR Sequence (.cseq / .bcseq)
	FF_FSEQ, // 142 - Nintendo Wii U / Switch Format Sequence (.fseq / .bfseq)
	FF_SSEQ, // 143 - Nintendo DS Nitro Sequence (.sseq)
	FF_SEQ_TXT, // 144 - Nintendo Sequence MML text (.rseq.txt / .mml)
	FF_MIDI, // 145 - Standard MIDI File (.mid)
	FF_FZIP, // 146 - Game & Wario FZIP compression (.fzip)
	FF_GVR, // 147 - Sega GameCube/Wii texture (GCIX/GVRT)
	FF_SMDH, // 148 - Nintendo 3DS icon/title metadata (SMDH)
	FF_SARC, // 149 - Nintendo SARC archive (SARC / .sarc)
	FF_BFMA, // 150 - Nintendo Wii U manual archive (.bfma)
	FF_ZLIB, // 151 - Zlib deflate compression (.zlib)
	FF_CHR_TXT, // 152 - Text version of CHR
	FF_SRT_TXT, // 153 - Text version of SRT
	FF_VIS, // 154 - NW4R node visibility animation (VIS0)
	FF_VIS_TXT, // 155 - Text version of VIS
	FF_CLR_TXT, // 156 - Text version of CLR
	FF_SHP_TXT, // 157 - Text version of SHP
	FF_ZSTD, // 158 - Zstandard compression (.zs / .zst / .zstd)
	FF_NSBTX, // 159 - Nintendo DS 3D texture archive (.nsbtx / BTX0)
	FF_NFTR, // 160 - Nintendo DS font resource (.nftr / RTNF)
	FF_BNFR, // 161 - Nintendo DS binary font resource (.bnfr / RNFB)
	FF_BNLL, // 162 - Nintendo DS binary layout (.bnll / LLNB)
	FF_BNCL, // 163 - Nintendo DS binary cell layout (.bncl / LCNB)
	FF_BNBL, // 164 - Nintendo DS binary block layout (.bnbl / LBNB)
	FF_VLX, // 165 - Namco/Pac-Man World DS compression (.vlx)
	FF_PUCRUNCH, // 166 - Griptonite Games DS compression (.pucrunch)
	FF_LZX, // 167 - Nintendo DS extended LZ11 (.lzx)
	FF_DIFF, // 168 - Nintendo differential filter (.diff)
	FF_SCN_TXT, // 169 - Text version of SCN
	FF_LZOVL, // 170 - Nintendo DS Overlay LZSS compression (.ovl)
	FF_ALAR, // 171 - Jump Ultimate Stars archive (.alar)
	FF_DARC, // 172 - Level-5 / Layton archive (.darc)
	FF_SADL, // 173 - Level-5 / Layton SADL sound archive (.sad)
	FF_NCER, // 174 - Nintendo DS Cell resource (.ncer / RECN)
	FF_NANR, // 175 - Nintendo DS Animation resource (.nanr / RNAN)
	FF_NUT, // 176 - Namco Universal Texture (.nut / NTP3 / NTWU)
	FF_NUD, // 177 - Namco Universal Data model (.nud / NDP3 / NDWU)
	FF_DTLS, // 178 - Smash 4 data/lookup archive (dt00 / ls00)
	FF_NUMSHB, // 179 - Smash Ultimate SSBH Mesh (.numshb)
	FF_UE4_PAK, // 180 - Unreal Engine 4 archive (Mario & Luigi: Brothership .pak)
	FF_SMASH_ARC, // 181 - Super Smash Bros. Ultimate data.arc archive
	FF_PRC, // 182 - Smash Parameter binary (.prc / parambinary)
	FF_CNUT, // 183 - Compiled Squirrel script / messages (Wii Party .cnut / SQIR)
	FF_CMP, // 184 - HAL Laboratory LZ11 compressed file (.cmp)
	FF_HSF, // 185 - Hudson Soft 3D Model (Mario Party 4-8 .hsf)
	FF_HSD, // 186 - HAL Laboratory SYS/DAT Data/Model (Super Smash Bros Melee .dat)
	FF_BNFM, // 187 - Nd Cube Wii U 3D Model (Mario Party 10 .bnfm)
	FF_XPCK, // 188 - Level-5 3DS/Switch Container Archive (Layton/Inazuma/Yokai .xc / XPCK)
	FF_XIMG, // 189 - Level-5 3DS/Switch Image/Texture (.xi / XIMG)
	FF_ZTAB, // 190 - Camelot GameCube/Wii Archive Table (.ztab / ZTAB)
	FF_GLG, // 191 - Next Level Games 3D Model (Super Mario Strikers .glg)
	FF_MDR, // 192 - Dance Dance Revolution Mario Mix Chunk Archive (.mdr)
	FF_MSH, // 193 - Monster Games collision mesh (.msh)
	FF_MOD, // 194 - Monster Games display list model (.mod)
	FF_PERS, // 195 - Pokemon Stadium N64 Model / Fragment (.pers / FRAGMENT)
	FF_PVOL, // 194 - Pipeworks Volume Archive Container (.vol / .pvol)
	FF_STPK, // 195 - Jump Super Stars / Jump Ultimate Stars DS Archive (.srd / STPK)
	FF_G1M, // 196 - Koei Tecmo 3D Model (Hyrule Warriors / FE Warriors .g1m)
	FF_G1T, // 197 - Koei Tecmo Texture Container (Hyrule Warriors / FE Warriors .g1t)
	FF_G4PKM, // 198 - Level-5 / Nintendo 3D Model (.g4pkm)
	FF_LMD, // 199 - Pokemon Masters 3D Model (.lmd)
	FF_XMSG, // 200 - Wii Party Message / Text Archive (mess.bin / XMSG)
	FF_NWR_LEVELINFO, // 201 - Newer SMBW Level Information (LevelInfo.bin / NWRp)
	FF_NWR_ANIMTILES, // 202 - Newer SMBW Animated Tiles (AnimTiles.bin / NWRa)
	FF_NSMBW_CHK, // 203 - NSMBW Tileset Collision Attributes (d_bgchk_*.bin)
	FF_KPBIN, // 204 - Koopatlas Binary World Map (.kpbin / KP_m)
	FF_KPMAP, // 205 - Koopatlas Map Project (.kpmap / JSON)
	FF_CHANS, // 206 - Nintendo Wii ChannelScript (.cs / RCHE)
	FF_RLG, // 207 - Next Level Games 3D Model (Mario Strikers Charged .rlg)
	FF_GAR, // 208 - Grezzo Zelda / Luigi's Mansion Archive (.zar / .gar)
	FF_CTXB, // 209 - Grezzo 3DS Texture Container (.ctxb)
	FF_TMPK, // 210 - Twilight Princess HD Archive (.pack / TMPK)
	FF_NXARC, // 211 - Nintendo Switch NX Archive (.nxarc / RAXN)
	FF_APAK, // 212 - Nintendo APAK Archive (.apak / APAK)
	FF_PKZ, // 213 - PlatinumGames Archive (.pkz / pkz)
	FF_VIBS, // 214 - Nintendo Switch Joy-Con Vibration Archive (.vibs)
	FF_PG_DAT, // 215 - PlatinumGames DAT Archive (.dat / DAT)
	FF_WTA, // 216 - PlatinumGames WT Archive (.wta / WTA )
	FF_GFPAK, // 217 - Game Freak Pokemon Archive (.gfpak / GFLXPACK)
	FF_BARS, // 218 - Nintendo Binary Audio Resource Archive (.bars / BARS)
	FF_NLG_DICT, // 219 - Next Level Games Dictionary Archive (.dict / LM2 / LM3 / Punch-Out!!)
	FF_TXTG, // 220 - Next Level Games Texture To Go (.txtg / 6PK0)
	FF_NLOC, // 221 - Next Level Games Localization Text (.nloc / .loc / NLOC)
	FF_XLNK, // 222 - Nintendo Effect Link Binary (.bslnk / .belnk / XLNK)
	FF_ROMFS, // 223 - Nintendo 3DS Read-Only File System (.romfs / IVFC)
	FF_XTX, // 224 - Nintendo Switch XTX Texture Container (.xtx / DFvN)
	FF_TVOL, // 225 - Koei Tecmo / Gust Texture Volume Archive (.tvol)
	FF_TXE, // 226 - Pikmin 1 Texture (.txe)
	FF_MTXT, // 228 - Nintendo Switch MTXT Texture Archive (.mtxt / MTXT)
	FF_SIR0, // 229 - Pokemon Mystery Dungeon Resource Container (.sir0 / SIR0)
	FF_TEX3DS, // 230 - Nintendo 3DS Proprietary Texture (.tex)
	FF_PTLG, // 231 - Next Level Games Texture Container (.glt / .rlt / PTLG)
	FF_BCSTM, // 232 - Nintendo 3DS Stream Audio (.bcstm / CSTM)
	FF_BFSTM, // 233 - Nintendo Wii U / Switch Stream Audio (.bfstm / FSTM)
	FF_BCWAV, // 234 - Nintendo 3DS Wave Audio (.bcwav / CWAV)
	FF_BFWAV, // 235 - Nintendo Wii U / Switch Wave Audio (.bfwav / FWAV)
	FF_BNSH, // 236 - Nintendo Switch Binary Shader (.bnsh / BNSH)
	FF_GFBMDL, // 237 - Game Freak FlatBuffer Model (.gfbmdl)
	FF_GFBANM, // 238 - Game Freak FlatBuffer Animation (.gfbanm)
	FF_BNSTX, // 239 - Nintendo Switch Texture Package (.bnstx / NSTX)
	FF_BFLIM, // 240 - Nintendo Wii U FLIM Texture (.bflim / FLIM)
	FF_BCLIM, // 241 - Nintendo 3DS CLIM Texture (.bclim / CLIM)
	FF_AAMP, // 242 - Nintendo Binary Parameter Archive (.aamp / AAMP)
	FF_BYML, // 243 - Nintendo Binary YAML (.byml / .byaml / BY)
	FF_MIO, // 244 - WarioWare D.I.Y. Game/Comic/Record (.mio)
	FF_IQIPACK, // 245 - NVIDIA Shield iQiyi PAK archive (.pak / PACK)
	FF_ZDAT, // 246 - Animal Crossing: Pocket Camp asset container (.zdat / ZDAT)
	FF_SFX, // 247 - Monster Games DSP-ADPCM audio (.sfx, Excite Truck / ExciteBots)
	FF_VFF, // 248 - Nintendo VFF virtual FAT volume (.vff / "VFF ")
	FF_NDS_BANNER, // 249 - Nintendo DS ROM banner (banner.bin: icon + titles)
	FF_IMET, // 250 - Wii channel banner header (opening.bnr / IMET)
	FF_IMD5, // 251 - Wii resource wrapper (banner.bin / icon.bin / IMD5)
	FF_WIBN, // 252 - Wii save banner (WIBN: 192x64 banner + 48x48 icons)
	// Nintendo DS Nitro resources the toolset already decodes or extracts but
	// never named, so `FILETYPE` reported them as unknown.
	FF_NCGR, // 253 - Nintendo DS character/tile graphics (.ncgr / RGCN)
	FF_NCLR, // 254 - Nintendo DS palette resource (.nclr / RLCN)
	FF_NSCR, // 255 - Nintendo DS screen/tilemap resource (.nscr / RCSN)
	FF_NSBMD, // 256 - Nintendo DS 3D model (.nsbmd / BMD0)
	FF_NSBCA, // 257 - Nintendo DS joint animation (.nsbca / BCA0)
	FF_NSBTA, // 258 - Nintendo DS texture SRT animation (.nsbta / BTA0)
	FF_NSBTP, // 259 - Nintendo DS texture pattern animation (.nsbtp / BTP0)
	FF_NSBVA, // 260 - Nintendo DS visibility animation (.nsbva / BVA0)
	FF_NSBMA, // 261 - Nintendo DS material colour animation (.nsbma / BMA0)
	FF_NSBCK, // 262 - Nintendo DS character animation (.nsbck / BCK0)
	FF_LZ4, // 263 - LZ4 compression (.lz4)
	FF_TM0, // 264 - Monster Games high-res GX texture (.tm0, Excite Truck)
	FF_PAC, // 265 - Nd Cube Wii U flat container (.bin / "PAC\0", Mario Party 10 / Amiibo Festival)
	FF_CPK, // 266 - CRIWARE CPK archive (.cpk / "CPK ", Star Fox Zero)
	FF_WMB, // 267 - PlatinumGames WMB model (.wmb / "\0BMW", Star Fox Zero)
	FF_RFL_RES, // 268 - Revolution Face Library Mii resource database (RFL_Res.dat)
	FF_CMAB, // 269 - Grezzo 3DS material animation with embedded textures (.cmab)
	FF_BTGA, // 270 - Lego Nintendo 3DS texture (.btga/.lga)
	FF_DMPBM, // 271 - Atlus Nintendo 3DS bitmap (.dmpbm)
	FF_STEX, // 272 - Atlus Nintendo 3DS texture (.stex)
	FF_CMB, // 273 - Grezzo Nintendo 3DS model texture chunk (.cmb)
	FF_BCMA, // 274 - Nintendo 3DS manual archive (.bcma)
	FF_BCFNT, // 275 - Nintendo 3DS / Wii U binary font (.bcfnt / .bffnt / CFNT / FFNT)
	FF_BFSHA, // 276 - NintendoWare Shader Archive (.bfsha / FSHA)
	FF_SHARC, // 277 - NintendoWare Shader Source Archive (.sharc / AAHS / SHAA)
	FF_SHARCFB, // 278 - NintendoWare Shader Binary Archive (.sharcfb / BAHS / SHAB)
	FF_VFXB, // 279 - NintendoWare Particle Effect Archive (.ptcl / .eset / VFXB)
	FF_BEA, // 280 - Nintendo EAD Bezel Engine Archive (.bea / .nx.bea / SCNE)
	FF_RSTB, // 281 - Nintendo Switch Resource Size Table (.rstb / RSTB)
	FF_WTB, // 282 - Nintendo Switch Texture Archive (.wta / .wtb, WTB)
	FF_TRPAK, // 283 - Nintendo Switch "tr Package" FlatBuffers archive (.trpak)
	FF_NUSHDB, // 284 - Bandai Namco SSBH compiled shader container (.nushdb)
	FF_NUMATB, // 285 - Bandai Namco SSBH material container (.numatb)
	FF_NUSKTB, // 286 - Bandai Namco SSBH skeleton (.nusktb)
	FF_NUFXLB, // 287 - Bandai Namco SSBH shader-effects library (.nufxlb)
	FF_NUMDLB, // 288 - Bandai Namco SSBH model descriptor (.numdlb / .nusrcmdlb)
	FF_NUHLPB, // 289 - Bandai Namco SSBH helper-bone constraints (.nuhlpb)
	FF_NULSTB, // 290 - Bandai Namco SSBH file-name list (.nulstb)
	FF_NURPDB, // 291 - Bandai Namco SSBH render-pass data (.nurpdb)
	FF_NUANMB, // 292 - Bandai Namco SSBH skeletal/material animation (.nuanmb)
	FF_NTTF, // 293 - Nintendo DS / DSi manual texture (.nttf / .bnttf)
	FF_MPBIN, // 294 - Hudson Soft Multi-File Archive (.bin / .mpb, Mario Party 4-8)
	FF_ATB, // 295 - Hudson Soft Animation / Texture Bank (.atb, Mario Party 4-8)
	FF_PTD, // 296 - Hudson Soft DSP ADPCM Audio Archive (.ptd / .pdt, Mario Party 4-8)
	FF_HBDF, // 297 - Hudson Soft Nitro 3D Model (.hbdf / .hsdf, Mario Party DS)
	FF_LZBIN, // 298 - Hudson Soft Nitro Compressed Archive (.bin / .lzbin, Mario Party DS)
	FF_SHDVAR, // 299 - NintendoWare Layout Shader Variation Table (.shdvartbl / .svt)
	FF_DDS, // 300 - DirectDraw Surface texture (.dds)
	FF_ASTC, // 301 - Adaptive Scalable Texture Compression (.astc)
	FF_EFFN, // 302 - Bandai Namco Effect File (.eff / .effn, EFFN)
	FF_XB, // 303 - Nd Cube Binary XML (.xml / XB)
	FF_MPMESS, // 304 - Mario Party GCN/Wii Message File (.dat / board.dat / mini.dat)
	FF_MPBOARD, // 305 - Mario Party Board Data (.bin / .csv)
	FF_BGLPBD, // 306 - AGL Light Probe Data (.bglpbd / glpbd)
	FF_J3DBMD, // 307 - Nintendo GameCube/Wii Binary Model (.bmd / J3D2bmd3, legacy bmd2)
	FF_J3DBDL, // 308 - Nintendo GameCube/Wii Binary Display List (.bdl / J3D2bdl4)
	FF_XMB, // 309 - Smash XMB material/LOD metadata (.xmb / XMB )
	FF_ADJB, // 310 - Smash mesh triangle adjacency (model.adjb / .adjb)
	FF_FEDMODEL, // 311 - Next Level Games model container (.fedmodel / FEDM)
	FF_FEDTEX, // 312 - Next Level Games texture container (.fedtex / FEDT)
	FF_FEDSKEL, // 313 - Next Level Games skeleton container (.fedskel / FEDS)
	FF_SANIM, // 314 - Mario Strikers skeleton animation (.sanim)
	FF_RZPK, // 315 - Mario Party 3DS compressed archive (.rzpk / RZPK, MPLibrary ZDAT)
	FF_TTMODEL, // 316 - TT Games NTT engine model (.model, LEGO Star Wars: The Skywalker Saga)
	FF_CSB, // 317 - Paper Mario collision scene (.csb)
	FF_CTB, // 318 - Paper Mario collision search table (.ctb)
	FF_LMMDL, // 319 - Luigi's Mansion actor model (.mdl / 0x04B40000)
	FF_LMBIN, // 320 - Luigi's Mansion room model (.bin version 2)
	FF_PIKMOD, // 321 - Pikmin 1 model (.mod chunked)
	FF_PIKARC, // 322 - Pikmin 1 archive pair (.arc + .dir)
	FF_WWRSC, // 323 - Wario World resource container (.rsc)
	FF_LMJMP, // 324 - Luigi's Mansion parameter table (.jmp)
	FF_LMKEY, // 325 - Luigi's Mansion skeletal animation (.key)
	FF_LMTMB, // 326 - Luigi's Mansion fade-effect timing (.tmb)
	FF_LMGEB, // 327 - Luigi's Mansion sprite data (.geb)
	FF_LMSLK, // 328 - Luigi's Mansion shape animation (.slk)
	FF_LMSLS, // 329 - Luigi's Mansion morph data (.sls)
	FF_WWMODEL, // 330 - Wario World static/rigged/map model (.ww_static_model, ...)
	FF_GFMODEL, // 331 - Game Freak 3DS model (.gfmodel / 0x15122117, Pokemon X/Y/ORAS)
	FF_GFTEX, // 332 - Game Freak 3DS texture (.gftex / 0x15041213)
	FF_GFMOT, // 333 - Game Freak 3DS motion (.gfmot / 0x00060000)
	FF_GFMPACK, // 334 - Game Freak model pack container (.gfpack / 0x00010000)
	FF_GFPKG, // 335 - Game Freak Gen6/Gen7 package (.gfpkg, 2-letter magic)
	FF_GFLX, // 336 - Game Freak GFLXPack archive (.gflxpack / GFLXPACK)
	FF_GF1MOT, // 337 - Game Freak XY/ORAS motion pack (.gf1mot)
	FF_MTMOD, // 338 - Capcom MT Framework Mobile model (.mod / MOD\0, 3DS)
	FF_MTTEX, // 339 - Capcom MT Framework Mobile texture (.tex / TEX\0, 3DS)
	FF_MTMRL, // 340 - Capcom MT Framework Mobile materials (.mrl / MRL)
	FF_MTMFX, // 341 - Capcom MT Framework Mobile shader effects (.mfx / MFX)
	FF_MBN, // 342 - ModelBinary companion buffers (.mbn, SPICA MBn)
	FF_IPK, // 343 - Ubisoft UbiArt IPK archive (.ipk, Just Dance / Rayman)
	FF_CS_DCT, // 344 - Chicken Shoot DCT stage/graphics archive (.dct)
	FF_DSP, // 345 - Nintendo GameCube/Wii DSP-ADPCM audio stream (.dsp)
	FF_HUFF, // 346 - Nintendo Huffman-compressed file (4-bit or 8-bit, GBA BIOS style)
	FF_ZMB, // 347 - Konami Bemani skinned character/prop model (.bin, Dance Dance Revolution: Winx
			// Club)
	FF_PK2, // 348 - Nordcurrent BigFile multi-part archive (.pk2)
	FF_MPT, // 349 - Nordcurrent texture (.mpt)
	FF_AFS, // 350 - Sega/CRI AFS archive (.afs)
	FF_THOR, // 351 - Behaviour Interactive "Thor" resource package (.wii)
	FF_OPOONA_MOL, // 352 - Opoona character manifest (.mol)
	FF_OPOONA_MOT, // 353 - Opoona skeletal animation clip (.mot)
	FF_TE_ZIP, // 354 - T&E Soft PKZIP container (.szip/.iff, Super Swing Golf)
	FF_G3RES, // 355 - Sakura Wars "G3" resource-chunk tree (.g3n/.g3r/.gdn/.gdr/.gde)
	FF_FPK, // 356 - Traveller's Tales FPK resource package (.fpk)
	FF_CHNK, // 357 - Monster 4x4: Stunt Racer chunked container
			 // (.bnk/.d4l/.d4c/.gfx/.mec/.pmu/.pak/.ppx/.an4)
	FF_MAGMA_FAT, // 355 - Ubisoft Magma bigfile index (.fat)
	FF_MAGMA_BF, // 356 - Ubisoft Magma self-indexed bigfile (.bf)
	FF_VOICE_SONG, // 357 - The Voice song script (.song)
	FF_VOICE_AMC, // 358 - The Voice animesh catalogue (.amc)
	FF_VOICE_AMS, // 359 - The Voice animesh sequence (.ams)
	FF_VOICE_PALCAT, // 360 - The Voice palette catalogue (.palcat)
	FF_VOICE_PALSEQ, // 361 - The Voice palette sequence (.palseq)
	FF_DOGISLAND_WDS, // 362 - The Dog Island WARDP dialogue table (.wds)
	FF_DOGISLAND_WDB, // 363 - The Dog Island offset/string table (.wdb)
	FF_DOGISLAND_YOBJ, // 364 - The Dog Island YOBJ model (.ymg/.ymm)
	FF_DOGISLAND_PMS, // 365 - The Dog Island EVNT event script (.pms)
	FF_DOGISLAND_MTT, // 366 - The Dog Island DUMY+POF0 container (.mtt/.ypc/.pac)
	FF_DOGISLAND_CPRM, // 367 - The Dog Island fixed float record table (.cprm)
	FF_DOGISLAND_SCRIPT, // 368 - The Dog Island script bytecode (.efi/.sci/.qci)
	FF_DOGISLAND_MPQ, // 369 - The Dog Island custom MPQ-like container (.mpq; NOT Blizzard MPQ)
	FF_MURAMASA_FCMP, // 370 - Muramasa FCMP compressed container (.mbs/.ftx/.esb/.nsb/.abf/.nms;
					  // payload not decoded)
	FF_MURAMASA_OTB, // 371 - Muramasa .otb table (header only)
	FF_MURAMASA_NSI, // 372 - Muramasa .nsi sound info table (header only)
	FF_REDSTEEL2_ABE, // 373 - Red Steel 2 Ubisoft "ABE" bigfile (.bbf/.BF; header only)
	FF_REDSTEEL2_REL, // 374 - Red Steel 2 Nintendo REL relocatable module (.rel)
	FF_ZACKWIKI_TM2, // 375 - Zack & Wiki PS2-ported TIM2 texture (.tm2)
	FF_ZACKWIKI_PPG, // 376 - Zack & Wiki pCMP zlib-compressed container (.ppg)
	FF_ZACKWIKI_TSB, // 377 - Zack & Wiki sound bank (.tsb)
	FF_ZACKWIKI_WHD, // 378 - Zack & Wiki sound bank (.whd)
	FF_ZACKWIKI_MDS, // 379 - Zack & Wiki MDSV resource/level container (.mds; header only)
	FF_ZACKWIKI_SSD, // 383 - Zack & Wiki streamed ADPCM audio (.ssd; extension only, no confirmed
					 // structure)
	FF_SAFECRACKER_TOC, // 384 - Safecracker bigfile table-of-contents (.TOC, pairs with .DAT)
	FF_PAK_TATE, // 385 - Go West! A Lucky Luke Adventure "TATE" media archive (.PAK)
	FF_PF2_PIFF, // 386 - Pony Friends 2 "FFIP" asset container (.rbh; outer shell only)
	FF_T3PK, // 387 - Top Trumps - Doctor Who "T3PK4.00" resource pack (.t3p)
	FF_MERCURY_ZEN, // 388 - Mercury Meltdown Revolution "DAED" scene file (.zen; outer header only)
	FF_MERCURY_COL, // 389 - Mercury Meltdown Revolution "COL0" collision/camera table (.col/.cam)
	FF_MERCURY_PST, // 390 - Mercury Meltdown Revolution "TSPA" paletted texture (.pst)
	FF_MERCURY_MAT, // 391 - Mercury Meltdown Revolution material float-record table (.mat;
					// magic-less)
	FF_MERCURY_NAV, // 392 - Mercury Meltdown Revolution navigation mesh table (.nav; magic-less,
					// header only)
	FF_MERCURY_TEX, // 393 - Mercury Meltdown Revolution "#TEX FILE" texture reference list (.TEX)
	FF_OCTOMANIA_SEC, // 394 - Octomania "secB" scene/demo resource container (.sec)
	FF_OCTOMANIA_WT, // 395 - Octomania wavetable sample-offset index (.wt, pairs with .pcm)
	FF_SPOOKY_EID, // 396 - I Spy Spooky Mansion sound-event/effect table (.eid)
	FF_SPOOKY_AST, // 397 - I Spy Spooky Mansion "SDASSETF" asset-bundle container (.ast)
	FF_SPOOKY_SDF, // 398 - I Spy Spooky Mansion asset-type registry table (.sdf)
	FF_SPOOKY_GES, // 399 - I Spy Spooky Mansion Wiimote gesture recording (.ges; magic-less)
	FF_RFF_HXTB, // 400 - Rune Factory: Frontier "HX Table" entry directory (.hvt/.Hvt; entry table
				 // decoded)
	FF_RFF_HXCB, // 401 - Rune Factory: Frontier "HX" collision-box family (.Hvc; header only)
	FF_RFF_HXAA, // 402 - Rune Factory: Frontier "HX" animation family (.Hvb; header only)
	FF_RFF_HXMB, // 403 - Rune Factory: Frontier "HX" map/motion family (.Hvm; header only)
	FF_RFF_HXHB, // 404 - Rune Factory: Frontier "HX" hull/height family (.Hvh; header only)
	FF_RFF_HXGB, // 405 - Rune Factory: Frontier "HX" geometry family (.Hvg; header only)
	FF_RFF_HXTP, // 406 - Rune Factory: Frontier "HX" triangle/points index (.Hmt; header only)
	FF_RFF_FBTI, // 407 - Rune Factory: Frontier "FBTI" model/motion section container (.Mod/.Mot)
	FF_HTTYD_RWS, // 408 - DreamWorks How to Train Your Dragon chunk-tree audio container (.RWS)
	FF_HTTYD_MTD, // 409 - DreamWorks How to Train Your Dragon chunk-tree container (.mtd; same
				  // layout as .RWS)
	FF_HTTYD_KRV, // 410 - DreamWorks How to Train Your Dragon gzip-wrapped localization string
				  // table (.KRV)
	FF_BERMUDA_MWT, // 411 - Bermuda Triangle "GDATAVERSION" resource envelope (.MWT; wraps a
					// Camelot GX texture bank)
	FF_BERMUDA_PLANETG, // 412 - Bermuda Triangle "PLANETG" tagged-object resource (.MWG/.MSP)
	FF_BERMUDA_PKI, // 413 - Bermuda Triangle "IMAGE_WII_COMPACT" texture-pack container (.PKI)
	FF_BERMUDA_PGF, // 414 - Planet-G bitmap font (.pgf; metrics + two-colour atlas)
	FF_AQUAPANIC_RKET, // 415 - Aqua Panic! "RKET" resource container (.rck/.spa; outer header only)
	FF_AQUAPANIC_MAT, // 416 - Aqua Panic! "MATF" material chunk table (.mat)
	FF_AQUAPANIC_MB2, // 417 - Aqua Panic! "BNAM" name-string table (.mb2)
	FF_AQUAPANIC_VIS, // 418 - Aqua Panic! visibility/flag record (.vis; magic-less, fixed 24 bytes)
	FF_AQUAPANIC_LIT, // 419 - Aqua Panic! single-light record (.lit; magic-less, fixed 48 bytes)
	FF_DIABOLIK_RES, // 420 - Diabolik: The Original Sin FAAFFAAF tagged-block resource container
					 // (.cfg/.gam/.loc/.ls/.rgn)
	FF_DIG, // 421 - Bomberman Land "cddata*.dig" streaming resource package (.dig; extract-only,
			// flat table variant)
	FF_BOTB_BAG, // 422 - Battle of the Bands ".bag" asset container (header + sub-resource manifest
				 // only)
	FF_HKX, // 423 - Havok classic packfile (.HKX; header + section table + embedded class names)
	FF_T4RES, // 424 - Tenchu: Shadow Assassins "T4-*" tagged resource (.b; header/name/date only)
	FF_HDVOICE, // 425 - Tenchu: Shadow Assassins voice-line manifest (.hd; slot table + parameter
				// table, fully decoded)
	FF_XTD, // 426 - Genki "GTI Club: Supermini Festa!" car resource table (.unq.xtd; wraps raw
			// Nintendo TPL textures)
	FF_XMD, // 427 - Genki "GTI Club: Supermini Festa!" car model container (.mdl; wraps a
			// RESOURCE:GX geometry block + an XTD texture block)
	FF_PFCTEX, // 428 - Nintendo Pocket Football Club "CALCIO3DS" UI texture (.bin; LZ11 + 8x8-tiled
			   // RGBA4444, no text magic)
	FF_BFLAN, // 429 - Nintendo Wii U / Switch layout animation (.bflan / FLAN)
	FF_BCLAN, // 430 - Nintendo 3DS layout animation (.bclan / CLAN)
	FF_BFTTF, // 431 - Nintendo Binary Font TrueType Font (.bfttf)
	FF_BNVIB, // 432 - Nintendo Switch Joy-Con Vibration Binary (.bnvib / .nvib)
	FF_BNVIB_TXT, // 433 - Text version of BNVIB
	FF_NACP, // 434 - Nintendo Switch Application Control Property (.nacp / control.nacp)
	FF_NACP_TXT, // 435 - Text version of NACP
	FF_PFS0, // 436 - Nintendo Switch Partition File System (.pfs0 / .nsp / PFS0)
	FF_HFS0, // 437 - Nintendo Switch Hashed File System (.hfs0 / HFS0)
	FF_NRO, // 438 - Nintendo Switch Executable (.nro / NRO0)
	FF_NRO_TXT, // 439 - Text version of NRO
	FF_NSO, // 440 - Nintendo Switch Executable (.nso / NSO0)
	FF_NSO_TXT, // 441 - Text version of NSO
	FF_CNMT, // 442 - Nintendo Switch Content Metadata (.cnmt)
	FF_CNMT_TXT, // 443 - Text version of CNMT
	FF_NPDM, // 444 - Nintendo Switch Program Descriptor (.npdm / META)
	FF_NPDM_TXT, // 445 - Text version of NPDM
	FF_XCI, // 446 - Nintendo Switch Game Cartridge Image (.xci / HEAD)
	FF_DAHBWU_STREAM, // 447 - Destroy All Humans! Big Willy Unleashed asset stream (.stream)
	FF_DAHBWU_TBL, // 448 - Destroy All Humans! Big Willy Unleashed UTF-16BE string table (.tbl)
	FF_DAHBWU_CNV, // 449 - Destroy All Humans! Big Willy Unleashed conversation table (.cnv)
	FF_DAHBWU_AUDPCM, // 450 - Destroy All Humans! Big Willy Unleashed headerless raw PCM (.AUD)
	FF_SEGA_PVR, // 451 - Illvelo Sega PVR texture (.pvr; header only, byte-reversed tags + BE
				 // fields, texel encoding not confirmed)
	FF_NINJA, // 452 - Illvelo Sega "Ninja" chunk model/motion (.nj/.njm; NJTL texture list
			  // decoded, NJCM/NMDM payload not)
	FF_BABYZ_WIZ, // 453 - Imagine: Party Babyz "Wizard" engine LZSS-compressed asset container
				  // (.wiz/.wsp/.wsn/.tan/.wan/.msk/.spt/.snd/.wik/.lmc/.eff; fully decoded)
	FF_SOMA_OBP, // 454 - Monolith Soft Soma Bringer sprite/object texture sheet (.obp / .ntp / OBP1)
	FF_SOMA_BGP, // 455 - Monolith Soft Soma Bringer background graphic (.bgp / BGP1)
	FF_SOMA_DAD, // 456 - Monolith Soft Soma Bringer LZSS compressed container (.dad / DAD)
	FF_SOMA_PCS, // 457 - Monolith Soft Soma Bringer 2D animation / layout sequence (.pcs / pcs)
	FF_CV_SPR,	 // 458 - Konami Castlevania DS sprite object definition (.dat / 0xBEEFF00D)
	FF_CPAC,	 // 459 - Capcom CPAC multi-section archive container (.bin / BKEY / PKEY)
	FF_RL,		 // 460 - Nintendo Run Length 8-bit compressed file (.rl / 0x30)
	FF_L5_PAC,	 // 461 - Level-5 / Armor Project PAC archive container (.pac / .dat)
	FF_SSZL,	 // 462 - Namco Museum SSZL LZSS0 compressed container (.lzs / SSZL)
	FF_VCRA,	 // 463 - Namco Museum Remix archive container (.vcra / .bin / VCRA)
	FF_INIO_LZO, // 464 - iNiS LZO1X compressed container (1OZL / Ouendan / EBA)
	FF_CING_WPF, // 465 - CiNG Wish Pack File archive container (.wpf, Hotel Dusk / Trace Memory)
	FF_JUPITER_PCK, // 466 - Jupiter Corp Nintendo DS Model/Motion Package (.pck, TWEWY / Kingdom Hearts)
	FF_PROCYON_SWD, // 467 - Procyon Studio Sound Wave Data (.swd / swdl; Layton / Inazuma / PMD)
	FF_PROCYON_SMD, // 468 - Procyon Studio Standard MIDI / Song Data (.smd / smdl; Layton / PMD)
	FF_CAMELOT_MDLR, // 469 - Camelot Software Planning Model/Map Object Definition (.mdlr / MDLR; Golden Sun)
	FF_TREASURE_MRG, // 470 - Treasure Co., Ltd. Nintendo DS Multi-Resource Archive (.mrg; Bleach / Bangai-O)
	FF_CAPCOM_MODS,	 // 471 - Capcom Ghost Trick Animation Stream (.mods / MODSN3)
	FF_CAPCOM_GML1,	 // 472 - Capcom Game Message/Script Binary (.xml.bin / 1LMG; Ghost Trick)
	FF_ATLUS_NDX,	 // 473 - Atlus Nintendo DS / 3DS Directory Index (.ndx; Radiant Historia / SMT)
	FF_ARTE_TEX,	 // 474 - ArtePiazza Nintendo DS Texture Container (.tex; Dragon Quest IV/V/VI)
	FF_SEDB,	 // 475 - Square Enix SEDB resource container (.rps / .txb / .shd / .phb / .lyb; Dragon Quest X)
	FF_MPH_ARC,	 // 476 - Metroid Prime Hunters SNDFILE archive (.arc)
	FF_MPH_MODEL,	 // 477 - Metroid Prime Hunters Nitro model (_Model.bin)
	FF_BINK, // 478 - Bink 1 video (.bik)
	FF_BINK2, // 479 - Bink 2 video (.bk2)
	FF_DPG, // 480 - Nintendo DS DPG video (.dpg)
	FF_HVQM4, // 481 - GameCube / Wii HVQM4 video (.h4m)
	FF_MIVF, // 482 - Nintendo 3DS MIVF video (.mivf)
	FF_RVID, // 483 - Nintendo DS RocketVideo (.rvid)
	FF_MOBICLIP, // 484 - MobiClip video (.mo)
	FF_BPK, // 485 - Nintendo 3DS Swapdoodle / Swapnote BPK1 (.bpk)
	FF_FLIPNOTE, // 486 - Flipnote Studio movie (.ppm)
	FF_FVDS, // 487 - FastVideo DS (.fv)
	FF_VXDS, // 488 - VX video (.vx)
	FF_NMCR,	 // 489 - Nintendo DS Multi Cell resource (.nmcr / RCMN)
	FF_NMAR,	 // 490 - Nintendo DS Multi Animation resource (.nmar / RAMN)
	FF_FSPACK,	 // 491 - Nintendo DS FileSystemPacked archive (FileSystem.pak; American Girl: Julie Finds a Way)

	//--- number of elements

	FF_N,
	FF_AUTO = FF_N,

	//--- some more values

	FF_INVALID = -1,
	FF__FIRST_BRSUB = FF_CHR,
	FF__LAST_BRSUB = FF_TEX,

} file_format_t;

//
///////////////////////////////////////////////////////////////////////////////
///////////////////////////   struct file_type_t   ////////////////////////////
///////////////////////////////////////////////////////////////////////////////

// [[file_type_t]]
typedef struct file_type_t
{
	file_format_t fform; // file format
	file_format_t fform_bin; // file format of binary partner (or 0=FF_UNKOWN)
	file_format_t fform_txt; // file format of text partner (or 0=FF_UNKOWN)

	ccp name; // name
	ccp ext; // standard file extension
	ccp ext_compr; // file extension if compressed
	ccp ext_magic; // magic based file extension

	ff_attrib_t attrib; // file atributes

	u8 magic_len; // length of magic, usually 0, 4 or 8 bytes
	u8 magic[8 + 1]; // usual magic, NULL terminated
	ccp subdir; // NULL or BRRES directory name

	ccp read_info; // info about reading support, never NULL
	ccp write_info; // info about writing support, never NULL
	ccp remark; // remark about file type, never NULL

} file_type_t;

extern const file_type_t FileTypeTab[FF_N + 1];
extern const struct KeywordTab_t cmdtab_FileType[];
extern const char filetype_info_unknown[];
extern const char filetype_info_not_supported[];

//
///////////////////////////////////////////////////////////////////////////////
//////////////////////////////////   E N D   //////////////////////////////////
///////////////////////////////////////////////////////////////////////////////

#endif // SZS_FILE_TYPE_H
