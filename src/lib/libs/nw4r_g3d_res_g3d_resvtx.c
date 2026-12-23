/* lib/libs/nw4r_g3d_res_g3d_resvtx.c  0x80220774-0x80220804. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

void DCStoreRange(s32 arg0, u32 arg1);
void DCStoreRangeNoSync(s32 arg0, u32 arg1);
void DCStore__Q34nw4r3g3d12ResVtxFurPosFb(s32 **arg0, s32 arg1);
void DCStore__Q34nw4r3g3d12ResVtxFurVecFb(s32 **arg0, s32 arg1);
void DCStore__Q34nw4r3g3d14ResVtxTexCoordFb(s32 **arg0, s32 arg1);
void DCStore__Q34nw4r3g3d9ResVtxClrFb(s32 **arg0, s32 arg1);
void DCStore__Q34nw4r3g3d9ResVtxNrmFb(s32 **arg0, s32 arg1);
void DCStore__Q34nw4r3g3d9ResVtxPosFb(s32 **arg0, s32 arg1);

/* 80220774 size 0x18 likely: order inside ResMdl_Init */
void DCStore__Q34nw4r3g3d9ResVtxPosFb(s32 **arg0, s32 arg1) {
    s32 *temp_r3;
    s32 temp_r4;

    temp_r3 = *arg0;
    temp_r4 = *temp_r3;
    if (arg1 != 0) {
        DCStoreRange((s32) temp_r3, (u32) temp_r4);
        return;
    }
    DCStoreRangeNoSync((s32) temp_r3, (u32) temp_r4);
}

/* 8022078C size 0x18 likely: order inside ResMdl_Init */
void DCStore__Q34nw4r3g3d9ResVtxNrmFb(s32 **arg0, s32 arg1) {
    s32 *temp_r3;
    s32 temp_r4;

    temp_r3 = *arg0;
    temp_r4 = *temp_r3;
    if (arg1 != 0) {
        DCStoreRange((s32) temp_r3, (u32) temp_r4);
        return;
    }
    DCStoreRangeNoSync((s32) temp_r3, (u32) temp_r4);
}

/* 802207A4 size 0x18 likely: order inside ResMdl_Init */
void DCStore__Q34nw4r3g3d9ResVtxClrFb(s32 **arg0, s32 arg1) {
    s32 *temp_r3;
    s32 temp_r4;

    temp_r3 = *arg0;
    temp_r4 = *temp_r3;
    if (arg1 != 0) {
        DCStoreRange((s32) temp_r3, (u32) temp_r4);
        return;
    }
    DCStoreRangeNoSync((s32) temp_r3, (u32) temp_r4);
}

/* 802207BC size 0x18 likely: order inside ResMdl_Init */
void DCStore__Q34nw4r3g3d14ResVtxTexCoordFb(s32 **arg0, s32 arg1) {
    s32 *temp_r3;
    s32 temp_r4;

    temp_r3 = *arg0;
    temp_r4 = *temp_r3;
    if (arg1 != 0) {
        DCStoreRange((s32) temp_r3, (u32) temp_r4);
        return;
    }
    DCStoreRangeNoSync((s32) temp_r3, (u32) temp_r4);
}

/* 802207D4 size 0x18 guess: order inside ResMdl_Init */
void DCStore__Q34nw4r3g3d12ResVtxFurVecFb(s32 **arg0, s32 arg1) {
    s32 *temp_r3;
    s32 temp_r4;

    temp_r3 = *arg0;
    temp_r4 = *temp_r3;
    if (arg1 != 0) {
        DCStoreRange((s32) temp_r3, (u32) temp_r4);
        return;
    }
    DCStoreRangeNoSync((s32) temp_r3, (u32) temp_r4);
}

/* 802207EC size 0x18 guess: order inside ResMdl_Init */
void DCStore__Q34nw4r3g3d12ResVtxFurPosFb(s32 **arg0, s32 arg1) {
    s32 *temp_r3;
    s32 temp_r4;

    temp_r3 = *arg0;
    temp_r4 = *temp_r3;
    if (arg1 != 0) {
        DCStoreRange((s32) temp_r3, (u32) temp_r4);
        return;
    }
    DCStoreRangeNoSync((s32) temp_r3, (u32) temp_r4);
}
