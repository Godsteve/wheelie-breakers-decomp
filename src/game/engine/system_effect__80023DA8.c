/* game/engine/system_effect__80023DA8.c: EffectManager_LoadFile. Belongs to game/engine/system_effect.c, kept apart because its declarations differ from its neighbours'. */
/* 80023DA8 size 0x1A0 proven: registers an effect file, 100 slots */
#include "wb/engine.h"

typedef struct BpcTextureView {
    u8 unk0[0x10];
    char name[0x20]; /* 0x10 */
    u8 unk30[0xC];
    s32 unk3C;
    s32 unk40;
    s32 unk44;
} BpcTextureView;
/* textures that belong to one effect file */
typedef struct EffectFile {
    void *def; /* 0x00, set by Bpc_Load */
    BpcTextureView **textures; /* 0x04 */
    s32 textureCount; /* 0x08 */
} EffectFile;
/* what Bph_Parse reads from the .bph text file */
typedef struct BphContext {
    char path[0x200]; /* 0x0000 */
    char textureNames[64][0x200]; /* 0x0200 */
    s32 textureCount; /* 0x8200 */
    s32 unk8204;
    s32 useAltRootCurve; /* 0x8208, Bpc_LoadRootCurveAlt */
    s32 unk820C;
} BphContext;
void *operator_new(u32 size, s32 heap);
void *operator_new_array(u32 size, s32 heap);
void TPLBind(void *tpl);
s32 Bph_Parse(const char *text, u32 size, BphContext *context);
s32 Bpc_Load(const void *data, u32 size, BphContext *context, EffectFile *file);
void BpcTexture_CreateFromTpl(void *renderer, BpcTextureView **texture, void *tpl, s32 index);
u32 strlen(const char *text);
char *strcpy(char *dest, const char *src);
/* registers an effect made of the files .bph (names), .bpc (curves) and .tpl; returns its slot or -1 */
s32 EffectManager_LoadFile(EffectManager *self, const char *bph, u32 bphSize, const void *bpc, u32 bpcSize, void *tpl) {
    BphContext context;
    BpcTextureView *texture;
    EffectFile *file = operator_new(sizeof(EffectFile), 1);
    s32 i;
    s32 slot;

    TPLBind(tpl);
    Bph_Parse(bph, bphSize, &context);
    file->textures = operator_new_array(context.textureCount * sizeof(BpcTextureView *), 1);
    file->textureCount = context.textureCount;
    for (i = 0; i < context.textureCount; i++) {
        BpcTexture_CreateFromTpl(self->renderer, &texture, tpl, i);
        texture->unk3C = 0;
        texture->unk44 = 0;
        if (strlen(context.textureNames[i]) < sizeof(texture->name)) {
            strcpy(texture->name, context.textureNames[i]);
        }
        file->textures[i] = texture;
    }
    context.useAltRootCurve = 1;
    if (!Bpc_Load(bpc, bpcSize, &context, file)) {
        return -1;
    }
    slot = -1;
    for (i = 0; i < 100; i++) {
        if (self->files[i] == NULL) {
            self->files[i] = file;
            self->fileCount++;
            slot = i;
            break;
        }
    }
    return slot;
}
