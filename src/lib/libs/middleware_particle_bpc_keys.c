/* lib/libs/middleware_particle_bpc_keys.c  0x801C2E2C-0x801C3024. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

s32 BpcCurve_AllocKeys(void *arg0, s32 arg1);
void BpcCurve_FreeKeys(BpcCurve *self);
s32 BpcKeyBlock_Alloc(void *);
void BpcKeyBlock_Free(void *arg0);

/* 801C2E2C size 0x160 likely: 0x20 byte records */
#pragma push
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4f.h"

extern BpcKey *sBpcKeyBlockFreeList;
void *memset(void *dst, int value, u32 size);

/* Splits a block of memory into the pool of key blocks and links them into the list of free ones. Returns
 * BPC_ERR_BUSY when the pool exists already. */
s32 BpcKeyBlock_InitPool(BpcKey *pool, u32 size) {
    u32 count = size / sizeof(BpcKey);
    u32 i;

    if (sBpcKeyBlockFreeList != NULL) {
        return BPC_ERR_BUSY;
    }
    memset(pool, 0, count * sizeof(BpcKey));
    sBpcKeyBlockFreeList = pool;
    for (i = 1; i < count; i++) {
        sBpcKeyBlockFreeList[i - 1].next = &sBpcKeyBlockFreeList[i];
    }
    sBpcKeyBlockFreeList[i - 1].next = NULL;
    return BPC_OK;
}
#pragma pop

/* 801C2F8C size 0x78 likely: position in the library object order, behaviour and call structure */
s32 BpcCurve_AllocKeys(void *arg0, s32 arg1) {
    s32 temp_r3;

    if (arg1 == 0) {
        M2C_FIELD(arg0, s32 *, 0x5C) = arg1;
        M2C_FIELD(arg0, s32 *, 0x60) = 0;
        return 0;
    }
    temp_r3 = BpcKeyBlock_Alloc(arg0 + 0x60);
    if (temp_r3 != 0) {
        M2C_FIELD(arg0, s32 *, 0x60) = 0;
        M2C_FIELD(arg0, s32 *, 0x5C) = 0;
        return temp_r3;
    }
    M2C_FIELD(arg0, s32 *, 0x5C) = arg1;
    return 0;
}

/* 801C3004 size 0x20 likely: position in the library object order, behaviour and call structure */
void BpcCurve_FreeKeys(BpcCurve *self) {
    if ((s32) M2C_FIELD(self, s32 *, 0x5C) != 0) {
        M2C_FIELD(self, s32 *, 0x5C) = 0;
        BpcKeyBlock_Free(M2C_FIELD(self, void **, 0x60));
    }
}
