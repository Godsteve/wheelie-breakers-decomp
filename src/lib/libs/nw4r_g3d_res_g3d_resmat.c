/* lib/libs/nw4r_g3d_res_g3d_resmat.c  0x8021E8EC-0x8021E97C. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

void DCStoreRange(s32 arg0, u32 arg1);
void DCStoreRangeNoSync(s32 arg0, u32 arg1);
void DCStore__Q34nw4r3g3d14ResMatTevColorFb(s32 *arg0, s32 arg1);
void DCStore__Q34nw4r3g3d17ResMatTexCoordGenFb(s32 *arg0, s32 arg1);
void DCStore__Q34nw4r3g3d20ResMatIndMtxAndScaleFb(s32 *arg0, s32 arg1);
void DCStore__Q34nw4r3g3d9ResMatPixFb(s32 *arg0, s32 arg1);
void *GetParent__Q34nw4r3g3d6ResMatFv(void **arg0);

/* 8021E8EC size 0x20 exact match: self-relative offset at +4 */
void *GetParent__Q34nw4r3g3d6ResMatFv(void **arg0) {
    s32 temp_r0;
    void *temp_r3;

    temp_r3 = *arg0;
    temp_r0 = M2C_FIELD(temp_r3, s32 *, 4);
    if (temp_r0 != 0) {
        return temp_r3 + temp_r0;
    }
    return NULL;
}

/* 8021E90C size 0x1C exact match: 0x20 bytes */
void DCStore__Q34nw4r3g3d9ResMatPixFb(s32 *arg0, s32 arg1) {
    s32 temp_r3;

    temp_r3 = *arg0;
    if (arg1 != 0) {
        DCStoreRange(temp_r3, 0x20U);
        return;
    }
    DCStoreRangeNoSync(temp_r3, 0x20U);
}

/* 8021E928 size 0x1C exact match: 0x80 bytes */
void DCStore__Q34nw4r3g3d14ResMatTevColorFb(s32 *arg0, s32 arg1) {
    s32 temp_r3;

    temp_r3 = *arg0;
    if (arg1 != 0) {
        DCStoreRange(temp_r3, 0x80U);
        return;
    }
    DCStoreRangeNoSync(temp_r3, 0x80U);
}

/* 8021E944 size 0x1C exact match: 0x40 bytes */
void DCStore__Q34nw4r3g3d20ResMatIndMtxAndScaleFb(s32 *arg0, s32 arg1) {
    s32 temp_r3;

    temp_r3 = *arg0;
    if (arg1 != 0) {
        DCStoreRange(temp_r3, 0x40U);
        return;
    }
    DCStoreRangeNoSync(temp_r3, 0x40U);
}

/* 8021E960 size 0x1C exact match: 0xA0 bytes */
void DCStore__Q34nw4r3g3d17ResMatTexCoordGenFb(s32 *arg0, s32 arg1) {
    s32 temp_r3;

    temp_r3 = *arg0;
    if (arg1 != 0) {
        DCStoreRange(temp_r3, 0xA0U);
        return;
    }
    DCStoreRangeNoSync(temp_r3, 0xA0U);
}
