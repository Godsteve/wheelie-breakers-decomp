/* game/engine/system_model__80025404.c: Model_SetZTest. Belongs to game/engine/system_model.c, kept apart because its declarations differ from its neighbours'. */
/* 80025404 size 0xD0 tested: per material Z mode (1,3,1) or (0,7,0) | live: 0: the bike dashboard is drawn over the rider (no depth test), 1: right again */
#include "wb/engine.h"

typedef struct CopiedMatAccess { u32 data[16]; } CopiedMatAccess;
typedef struct ScnMdl { u8 unk0[0xE8]; void *resMdl; } ScnMdl;
u32 GetResMatNumEntries__Q34nw4r3g3d6ResMdlCFv(void **resMdl);
void __ct__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFPQ34nw4r3g3d6ScnMdlUl(CopiedMatAccess *self, ScnMdl *model, u32 index);
void *GetResMatPix__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFb(CopiedMatAccess *self, s32 markDirty);
void GXSetZMode__Q34nw4r3g3d9ResMatPixFUc10_GXCompareUc(void **matPix, u8 enable, s32 func, u8 update);
void DCStore__Q34nw4r3g3d9ResMatPixFb(void **matPix, s32 sync);

/* Turns the depth test and depth writing on or off for all materials of the model. When it is off, the model is
 * drawn over everything already there. */
void Model_SetZTest(Model *self, s32 enable) {
    CopiedMatAccess access;
    void *matPix;
    void *resMdl = ((ScnMdl *)self->scnMdl)->resMdl;
    u32 count = GetResMatNumEntries__Q34nw4r3g3d6ResMdlCFv(&resMdl);
    u32 i;

    for (i = 0; i < count; i++) {
        __ct__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFPQ34nw4r3g3d6ScnMdlUl(&access, self->scnMdl, i);
        matPix = GetResMatPix__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFb(&access, 0);
        if (enable) {
            /* On: draw what is nearer or equally near (3), and write the depth. */
            GXSetZMode__Q34nw4r3g3d9ResMatPixFUc10_GXCompareUc(&matPix, 1, 3, 1);
        } else {
            /* Off: always draw (7), and write no depth. */
            GXSetZMode__Q34nw4r3g3d9ResMatPixFUc10_GXCompareUc(&matPix, 0, 7, 0);
        }
        DCStore__Q34nw4r3g3d9ResMatPixFb(&matPix, 0);
    }
}
