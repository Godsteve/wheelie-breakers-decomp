/* game/engine/system_model__80025198.c: Model_SetColor. Belongs to game/engine/system_model.c, kept apart because its declarations differ from its neighbours'. */
/* 80025198 size 0xB8 proven: sets material colour */
#include "wb/engine.h"

typedef struct CopiedMatAccess { u32 data[16]; } CopiedMatAccess;
typedef struct ScnMdl { u8 unk0[0xE8]; void *resMdl; } ScnMdl;
typedef struct ColorValue { u8 r, g, b, a; } ColorValue;
u32 GetResMatNumEntries__Q34nw4r3g3d6ResMdlCFv(void **resMdl);
void __ct__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFPQ34nw4r3g3d6ScnMdlUl(CopiedMatAccess *self, ScnMdl *model, u32 index);
void *GetResMatTevColor__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFb(CopiedMatAccess *self, s32 markDirty);
void GXSetTevKColor__Q34nw4r3g3d14ResMatTevColorF14_GXTevKColorID8_GXColor(void **matTevColor, s32 id, ColorValue color);
void DCStore__Q34nw4r3g3d14ResMatTevColorFb(void **matTevColor, s32 sync);

/* Sets one fixed colour (TEV constant colour 0) in all materials of the model. Its alpha value is not set here. */
void Model_SetColor(Model *self, s32 red, s32 green, s32 blue) {
    CopiedMatAccess access;
    void *matTevColor;
    ColorValue color;
    void *resMdl = ((ScnMdl *)self->scnMdl)->resMdl;
    u32 count = GetResMatNumEntries__Q34nw4r3g3d6ResMdlCFv(&resMdl);
    u32 i;

    for (i = 0; i < count; i++) {
        /* Work on this model's own copy of the material. */
        __ct__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFPQ34nw4r3g3d6ScnMdlUl(&access, self->scnMdl, i);
        matTevColor = GetResMatTevColor__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFb(&access, 0);
        color.r = red;
        color.g = green;
        color.b = blue;
        GXSetTevKColor__Q34nw4r3g3d14ResMatTevColorF14_GXTevKColorID8_GXColor(&matTevColor, 0, color);
        DCStore__Q34nw4r3g3d14ResMatTevColorFb(&matTevColor, 0);
    }
}
