/* game/engine/system_model__8002534C.c: Model_ResetMaterials. Belongs to game/engine/system_model.c, kept apart because its declarations differ from its neighbours'. */
/* 8002534C size 0xB8 likely: restores material copies | live: ran only where expected */
#include "wb/engine.h"

typedef struct CopiedMatAccess { u32 data[15]; } CopiedMatAccess;
typedef struct ScnMdl { u8 unk0[0xE8]; void *resMdl; } ScnMdl;
u32 GetResMatNumEntries__Q34nw4r3g3d6ResMdlCFv(void **resMdl);
void __ct__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFPQ34nw4r3g3d6ScnMdlUl(CopiedMatAccess *self, ScnMdl *model, u32 index);
void *GetResMatChan__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFb(CopiedMatAccess *self, s32 markDirty);
void *GetResMatPix__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFb(CopiedMatAccess *self, s32 markDirty);
void *GetResMatTevColor__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFb(CopiedMatAccess *self, s32 markDirty);
void DCStore__Q34nw4r3g3d9ResMatPixFb(void **matPix, s32 sync);
void DCStore__Q34nw4r3g3d14ResMatTevColorFb(void **matTevColor, s32 sync);

/* Brings the materials of the model back to the values of the file. This undoes a changed alpha value or
 * colour. */
void Model_ResetMaterials(Model *self) {
    CopiedMatAccess access;
    void *matPix;
    void *matTevColor;
    void *resMdl = ((ScnMdl *)self->scnMdl)->resMdl;
    u32 count = GetResMatNumEntries__Q34nw4r3g3d6ResMdlCFv(&resMdl);
    u32 i;

    for (i = 0; i < count; i++) {
        __ct__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFPQ34nw4r3g3d6ScnMdlUl(&access, self->scnMdl, i);
        /* The last parameter 1 marks the copy as changed; the library then puts the original data back when it calculates the materials. */
        GetResMatChan__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFb(&access, 1);
        matPix = GetResMatPix__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFb(&access, 1);
        matTevColor = GetResMatTevColor__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFb(&access, 1);
        DCStore__Q34nw4r3g3d9ResMatPixFb(&matPix, 0);
        DCStore__Q34nw4r3g3d14ResMatTevColorFb(&matTevColor, 0);
    }
}
