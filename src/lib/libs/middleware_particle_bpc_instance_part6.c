/* lib/libs/middleware_particle_bpc_instance_part6.c  0x801BF814-0x801BF8A8. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

s32 BpcInstance_Alloc(void **arg0);
void BpcInstance_Free(BpcInstance *self);
void BpcNode_UnlinkChild(void *arg0);
extern void *sBpcInstanceFreeList;
extern s32 sBpcInstanceUsedCount;

/* 801BF814 size 0x44 likely: position in the library object order, behaviour and call structure */
s32 BpcInstance_Alloc(void **arg0) {
    if ((void *) sBpcInstanceFreeList == NULL) {
        return 9;
    }
    *arg0 = sBpcInstanceFreeList;
    sBpcInstanceFreeList = M2C_FIELD(sBpcInstanceFreeList, void **, 0x6E0);
    M2C_FIELD(*arg0, s32 *, 0x6E0) = 0;
    sBpcInstanceUsedCount += 1;
    return 0;
}

/* 801BF858 size 0x50 likely: position in the library object order, behaviour and call structure */
#define sBpcInstanceFreeList (*(BpcInstance * *)&sBpcInstanceFreeList)
void BpcInstance_Free(BpcInstance *self) {
    if ((BpcInstance *) self->parent != NULL) {
        BpcNode_UnlinkChild(self);
    }
    self->next_free = sBpcInstanceFreeList;
    sBpcInstanceFreeList = self;
    sBpcInstanceUsedCount -= 1;
}
#undef sBpcInstanceFreeList
