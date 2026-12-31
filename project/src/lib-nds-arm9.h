#ifndef LIB_NDS_ARM9_H
#define LIB_NDS_ARM9_H

#include "lib-nintendo.h"

// Carve the Nitro resources embedded in a Nintendo DS ARM9 binary (arm9.bin).
//
// The whole image is scanned for the known container signatures (NARC, RLCN,
// RGCN, RAHC, NCLR, NCGR, NCER, NANR, NSCR, SDAT, SWAV, SBNK, SSEQ, SMAP).
// A hit is accepted only if its byte-order mark is valid and its declared
// size (u32 at +8) fits inside the image. Assets nested inside an accepted
// asset are skipped, so nothing is written twice.
//
// Each accepted asset is written to dest_dir as "<offset>_<MAGIC>.<ext>".
// NARC archives are additionally opened, and their member files are written
// to "<offset>_NARC.d/NNNN.bin".
//
// Returns ERR_OK on success, ERR_NO_SOURCE_FOUND if src cannot be read, or
// ERR_WRITE_FAILED if an output file cannot be written.
enumError CarveNDSArm9Assets ( ccp src, ccp dest_dir, uint *n_assets );

#endif
