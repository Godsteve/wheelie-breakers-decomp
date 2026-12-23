/* lib/libs/rvl_sdk_homebuttonmenulib_nw4hbm_lyt_lyt_material__801D2714/lyt_material.cpp. Whole file, kept in src_hand/units/lyt_material.cpp */
/* wb-unit: 801D2714 801D282C */
/* wb-flags: -lang=c++ -ipa file -inline auto -fp_contract off -Cpp_exceptions off -use_lmw_stmw off -sdata 0 -sdata2 0 -DNDEBUG=1 -DTARGET_RVL -i libs/ipl/include/global -i libs/ipl/libs/NW4R/include -i libs/ipl/libs/RVL_SDK/include -i libs/ipl/libs/MSL/include */
/* wb-raw: the two functions are private to their file, and the compiler builds the name of the file into their names */
#include "wb/hbm_material.h"
#include "wb/hbm_material_mtx.h"

/* The compiler leaves out private functions and constants that nobody uses. In the original file the
 * constructor (801D2A3C) uses the two colours and SetupGX (801D49D4) the functions. The colours are needed
 * here too: they stand in front of the other constants, which are addressed from the same start. */
extern const GXColorS10 *const gWhite = &sWhite;
extern const GXColorS10 *const gBlack = &sBlack;
extern void (*const gCalcTextureMtx)(math::MTX34 *mtx, const TexSRT &transform) = CalcTextureMtx;
extern void (*const gSetIndTexMtx)(GXIndTexMtxID id, const Mtx23 mtx) = SetIndTexMtx;
