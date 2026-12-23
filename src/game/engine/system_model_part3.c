/* game/engine/system_model_part3.c  0x80025250-0x8002534C. File name and borders are suggestions; see docs/regions/engine.md. */
#include "wb/engine.h"


/* 80025250 size 0xFC proven: mixes material colour with a colour */
typedef struct ResHandle { void *data; } ResHandle;
typedef struct CopiedMatAccess { u8 data[0x40]; } CopiedMatAccess;
typedef struct ScnMdlView { u8 unk0[0xE8]; ResHandle resMdl; } ScnMdlView;
u32 GetResMatNumEntries__Q34nw4r3g3d6ResMdlCFv(ResHandle *resMdl);
void __ct__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFPQ34nw4r3g3d6ScnMdlUl(CopiedMatAccess *self, void *scnMdl, u32 material);
ResHandle GetResMatTevColor__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFb(CopiedMatAccess *self, s32 markDirty);
void GXGetTevKColor__Q34nw4r3g3d14ResMatTevColorCF14_GXTevKColorIDP8_GXColor(ResHandle *tevColor, s32 id, ColorRGBA *color);
void GXSetTevKColor__Q34nw4r3g3d14ResMatTevColorF14_GXTevKColorID8_GXColor(ResHandle *tevColor, s32 id, ColorRGBA color);
void DCStore__Q34nw4r3g3d14ResMatTevColorFb(ResHandle *tevColor, s32 sync);

/* Mixes a colour half and half into constant colour 0 of all materials of the model. Each call mixes it in
 * again. */
void Model_BlendColor(Model *self, s32 r, s32 g, s32 b) {
    CopiedMatAccess access;
    ResHandle tevColor;
    ColorRGBA color;
    ResHandle resMdl;
    u32 count;
    u32 i;

    resMdl = ((ScnMdlView *)self->scnMdl)->resMdl;
    count = GetResMatNumEntries__Q34nw4r3g3d6ResMdlCFv(&resMdl);
    for (i = 0; i < count; i++) {
        /* Work on this model's own copy of the material. */
        __ct__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFPQ34nw4r3g3d6ScnMdlUl(&access, self->scnMdl, i);
        tevColor = GetResMatTevColor__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFb(&access, 0);
        GXGetTevKColor__Q34nw4r3g3d14ResMatTevColorCF14_GXTevKColorIDP8_GXColor(&tevColor, 0, &color);
        /* Average of the old and the new colour. */
        color.r = (color.r + r) / 2;
        color.g = (color.g + g) / 2;
        color.b = (color.b + b) / 2;
        GXSetTevKColor__Q34nw4r3g3d14ResMatTevColorF14_GXTevKColorID8_GXColor(&tevColor, 0, color);
        DCStore__Q34nw4r3g3d14ResMatTevColorFb(&tevColor, 0);
    }
}
