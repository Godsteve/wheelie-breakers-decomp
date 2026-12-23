/* lib/libs/middleware_particle_bpc_def_part2.c  0x801C218C-0x801C2218. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

s32 BpcDef_Alloc(void **arg0);
void BpcDef_Free(void *arg0);
M2C_UNK BpcNode_UnlinkChild();
M2C_UNK memset(void *, M2C_UNK, M2C_UNK);
extern void *sBpcDefFreeList;

/* 801C218C size 0x38 likely: position in the library object order, behaviour and call structure */
s32 BpcDef_Alloc(void **arg0) {
    if ((void *) sBpcDefFreeList == NULL) {
        return 9;
    }
    *arg0 = sBpcDefFreeList;
    sBpcDefFreeList = M2C_FIELD(sBpcDefFreeList, void **, 0x7C0);
    M2C_FIELD(*arg0, s32 *, 0x7C0) = 0;
    return 0;
}

/* 801C21C4 size 0x54 likely: position in the library object order, behaviour and call structure */
void BpcDef_Free(void *arg0) {
    if ((s32) M2C_FIELD(arg0, s32 *, 0x10) != 0) {
        BpcNode_UnlinkChild();
    }
    memset(arg0, 0, 0x7E0);
    M2C_FIELD(arg0, void **, 0x7C0) = (void *) sBpcDefFreeList;
    sBpcDefFreeList = arg0;
}
