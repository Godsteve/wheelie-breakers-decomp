/* lib/libs/nw4r_g3d_g3d_scnobj.c  0x80238C7C-0x80238D38. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

void CalcViewMtx__Q34nw4r3g3d6ScnObjFPCQ34nw4r4math5MTX34(s32 arg0, s32 arg1);
void CalcWorldMtx__Q34nw4r3g3d6ScnObjFPCQ34nw4r4math5MTX34PUl(void *arg0, void *arg1, s32 *arg2);
M2C_UNK PSMTXConcat(void *, void *, void *);
M2C_UNK PSMTXCopy(void *, void *);
M2C_UNK Set__Q34nw4r4math4AABBFPCQ34nw4r4math4AABBPCQ34nw4r4math5MTX34(void *, void *, void *);

/* 80238C7C size 0xA8 exact match: RTTI type string ScnObj / ScnLeaf / ScnGroup, vtable slot */
void CalcWorldMtx__Q34nw4r3g3d6ScnObjFPCQ34nw4r4math5MTX34PUl(void *arg0, void *arg1, s32 *arg2) {
    s32 temp_r6;

    if (arg2 != NULL) {
        temp_r6 = *arg2;
        if (temp_r6 & 1) {
            *arg2 = temp_r6 & 0xFFFFFFFE;
            return;
        }
    }
    if (arg1 != NULL) {
        if (M2C_FIELD(arg0, s32 *, 0xCC) & 0x80000000) {
            PSMTXCopy(arg1, arg0 + 0x3C);
        } else {
            PSMTXConcat(arg1, arg0 + 0xC, arg0 + 0x3C);
        }
    } else {
        PSMTXCopy(arg0 + 0xC, arg0 + 0x3C);
    }
    if (M2C_FIELD(arg0, s32 *, 0xCC) & 0x10000000) {
        Set__Q34nw4r4math4AABBFPCQ34nw4r4math4AABBPCQ34nw4r4math5MTX34(arg0 + 0xB4, arg0 + 0x9C, arg0 + 0x3C);
    }
}

/* 80238D24 size 0x14 exact match: concat with +0x3C into +0x6C */
#define PSMTXConcat ((M2C_UNK (*)(s32, s32, s32))PSMTXConcat)
void CalcViewMtx__Q34nw4r3g3d6ScnObjFPCQ34nw4r4math5MTX34(s32 arg0, s32 arg1) {
    PSMTXConcat(arg1, arg0 + 0x3C, arg0 + 0x6C);
}
#undef PSMTXConcat
