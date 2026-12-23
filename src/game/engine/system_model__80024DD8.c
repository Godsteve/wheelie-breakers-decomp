/* game/engine/system_model__80024DD8.c: Model_SetOutlineIds. Belongs to game/engine/system_model.c, kept apart because its declarations differ from its neighbours'. */
/* 80024DD8 size 0xB4 tested: writes GX destination alpha (BP register 0x42) per material, step 4, returns the next id | live: Clear: outline of rider and bike vanishes, Set: returns; Set returns the next free id */
#include "wb/engine.h"

typedef struct CopiedMatAccess { u32 data[16]; } CopiedMatAccess;
typedef struct ScnMdl { u8 unk0[0xE8]; void *resMdl; } ScnMdl;
u32 GetResMatNumEntries__Q34nw4r3g3d6ResMdlCFv(void **resMdl);
void __ct__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFPQ34nw4r3g3d6ScnMdlUl(CopiedMatAccess *self, ScnMdl *model, u32 index);
void *GetResMatPix__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFb(CopiedMatAccess *self, s32 markDirty);
void GXSetDstAlpha__Q34nw4r3g3d9ResMatPixFUcUc(void **matPix, u8 enable, u8 alpha);
void DCStore__Q34nw4r3g3d9ResMatPixFb(void **matPix, s32 sync);

/* gives every material its own destination alpha, from which the outline pass tells the parts apart; returns the next free id */
s32 Model_SetOutlineIds(Model *self, s32 firstId) {
    CopiedMatAccess access;
    void *matPix;
    void *resMdl = ((ScnMdl *)self->scnMdl)->resMdl;
    s32 id = firstId;
    u32 count = GetResMatNumEntries__Q34nw4r3g3d6ResMdlCFv(&resMdl);
    u32 i;

    for (i = 0; i < count; i++) {
        __ct__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFPQ34nw4r3g3d6ScnMdlUl(&access, self->scnMdl, i);
        matPix = GetResMatPix__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFb(&access, 0);
        GXSetDstAlpha__Q34nw4r3g3d9ResMatPixFUcUc(&matPix, 1, id);
        DCStore__Q34nw4r3g3d9ResMatPixFb(&matPix, 0);
        id += 4;
    }
    return id;
}
