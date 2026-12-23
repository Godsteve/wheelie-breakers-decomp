/* game/engine/system_model__80024E8C.c: Model_ClearOutlineIds. Belongs to game/engine/system_model.c, kept apart because its declarations differ from its neighbours'. */
/* 80024E8C size 0xA0 tested: writes destination alpha 0xFF for each material | live: Clear: outline of rider and bike vanishes, Set: returns; Set returns the next free id */
#include "wb/engine.h"

typedef struct CopiedMatAccess { u32 data[16]; } CopiedMatAccess;
typedef struct ScnMdl { u8 unk0[0xE8]; void *resMdl; } ScnMdl;
u32 GetResMatNumEntries__Q34nw4r3g3d6ResMdlCFv(void **resMdl);
void __ct__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFPQ34nw4r3g3d6ScnMdlUl(CopiedMatAccess *self, ScnMdl *model, u32 index);
void *GetResMatPix__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFb(CopiedMatAccess *self, s32 markDirty);
void GXSetDstAlpha__Q34nw4r3g3d9ResMatPixFUcUc(void **matPix, u8 enable, u8 alpha);
void DCStore__Q34nw4r3g3d9ResMatPixFb(void **matPix, s32 sync);

/* Removes the black outline from the model: every material writes the alpha value 255 again, so the outline
 * filter finds no id in the picture. */
void Model_ClearOutlineIds(Model *self) {
    CopiedMatAccess access;
    void *matPix;
    void *resMdl = ((ScnMdl *)self->scnMdl)->resMdl;
    u32 count = GetResMatNumEntries__Q34nw4r3g3d6ResMdlCFv(&resMdl);
    u32 i;

    for (i = 0; i < count; i++) {
        /* CopiedMatAccess gives this model its own copy of the material, so other models with the same resource do not change. */
        __ct__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFPQ34nw4r3g3d6ScnMdlUl(&access, self->scnMdl, i);
        matPix = GetResMatPix__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFb(&access, 0);
        GXSetDstAlpha__Q34nw4r3g3d9ResMatPixFUcUc(&matPix, 1, 0xFF);
        DCStore__Q34nw4r3g3d9ResMatPixFb(&matPix, 0);
    }
}
