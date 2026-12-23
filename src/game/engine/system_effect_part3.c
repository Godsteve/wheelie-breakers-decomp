/* game/engine/system_effect_part3.c  0x80023B88-0x80023DA8. File name and borders are suggestions; see docs/regions/engine.md. */
#include "wb/engine.h"

M2C_UNK BpcEffect_Draw(s32, s32, s32, s32);
void EffectManager_AddDraw(EffectManager *self, s32 arg1);
void EffectManager_AddDraw2D(EffectManager *self, s32 arg1);
void EffectManager_Create(void);
void Effect_AddToDraw(Effect *self);
void Effect_AddToDraw2D(Effect *self);
void Effect_Draw(void *arg0, s32 arg1);
s32 Effect_IsFinished(void **arg0);
extern EffectManager *g_effectManager;
s32 operator_new(s32 arg0, s32 arg1);

/* 80023B88 size 0xC proven: queues in the 3D draw list */
void Effect_AddToDraw(Effect *self) {
    EffectManager_AddDraw(g_effectManager, (s32) self);
}

/* 80023B94 size 0xC tested: queues in the second draw list | live: off (each alone): the sparkle at the deck counter after RacerDuel_ReturnMonsterToDeck is missing, with them it shows */
void Effect_AddToDraw2D(Effect *self) {
    EffectManager_AddDraw2D(g_effectManager, (s32) self);
}

/* 80023BA0 size 0x10 tested: returns instance flag bit 0x4000 | live: 0 while the flame burns, 1 when it is gone (flag 4000) */
s32 Effect_IsFinished(void **arg0) {
    return ((u32) M2C_FIELD(*arg0, u32 *, 4) >> 0xEU) & 1;
}

/* 80023BB0 size 0x18 proven: draws the instance */
void Effect_Draw(void *arg0, s32 arg1) {
    BpcEffect_Draw(arg1, M2C_FIELD(arg0, s32 *, 0), M2C_FIELD(arg0, s32 *, 4), M2C_FIELD(arg0, s32 *, 8));
}

/* 80023BC8 size 0x38 proven: allocates singleton 803B1EE8 */
#define g_effectManager (*(s32 *)&g_effectManager)
void EffectManager_Create(void) {
    if ((s32) g_effectManager == 0) {
        g_effectManager = operator_new(0x9E8, 0);
    }
}
#undef g_effectManager

/* 80023C00 size 0x1A8 proven: work buffer of 0x4BD640 bytes and renderer */
#if 0 /* draft, nearly the same, see docs/PATTERNS.md */
typedef struct BpcDeviceDesc { s32 viewCount; } BpcDeviceDesc;
typedef struct BpcRenderer {
    u8 unk0[0x54];
    s32 vtxFormat; /* 0x54 */
    s32 unk58;
} BpcRenderer;
void *memset(void *dest, int value, u32 size);
void srand(u32 seed);
void *Memory_AllocAlignedMEM2(u32 size, s32 align);
void BpcDevice_Init(s32 flags, BpcDeviceDesc *desc, void *buffer, u32 size, void **device);
void BpcDevice_GetViewSlot(void *device, s32 view, void **renderer);
void BpcDef_InitPool(void *buffer, u32 size);
void BpcKeyBlock_InitPool(void *buffer, u32 size);
void BpcInstance_InitPool(void *buffer, u32 size);
void BpcTexture_InitPool(void *renderer, void *buffer, u32 size);
void GXSetVtxAttrFmt(s32 format, s32 attr, s32 count, s32 type, u8 frac);
/* sizes in bytes */
#define VIEW_SIZE 0x80
#define DEF_POOL_SIZE 0x1EC300
#define KEY_BLOCK_POOL_SIZE 0x23280
#define INSTANCE_POOL_SIZE 0x2A7B00
#define TEXTURE_POOL_SIZE 0x6540

/* Gets the memory of the particle library in one block, hands it out to the pools of the library and empties the
 * lists of the effect manager.
 * Not finished: the instruction that sets the alignment (li r4, 0x20) stands one place too early. */
void EffectManager_Init(EffectManager *self) {
    BpcDeviceDesc desc;
    u8 *buffer;
    u32 viewSize;
    u8 *pool;

    /* One view. 0x4BD5B0 + 0x10 is the size of the four pools together. */
    memset(&desc, 0, sizeof(desc));
    desc.viewCount = 1;
    self->workBuffer = buffer = Memory_AllocAlignedMEM2(desc.viewCount * VIEW_SIZE + 0x4BD5B0 + 0x10, 32);
    /* The start of the block belongs to the views. */
    viewSize = desc.viewCount * VIEW_SIZE;
    BpcDevice_Init(0, &desc, buffer, viewSize, &self->device);
    srand(0);
    BpcDevice_GetViewSlot(self->device, 0, &self->renderer);
    /* The pools follow one after the other: definitions, key blocks, running effects, textures. */
    pool = buffer + viewSize;
    BpcDef_InitPool(pool, DEF_POOL_SIZE);
    BpcKeyBlock_InitPool(pool + DEF_POOL_SIZE, KEY_BLOCK_POOL_SIZE);
    BpcInstance_InitPool(pool + DEF_POOL_SIZE + KEY_BLOCK_POOL_SIZE, INSTANCE_POOL_SIZE);
    BpcTexture_InitPool(self->renderer, pool + DEF_POOL_SIZE + KEY_BLOCK_POOL_SIZE + INSTANCE_POOL_SIZE, TEXTURE_POOL_SIZE);
    /* Vertex format 6 for the particles: position (9), normal (10) and texture coordinates (13) as floats, colour
     * (11) with 8 bits per channel. */
    GXSetVtxAttrFmt(6, 9, 1, 4, 0);
    GXSetVtxAttrFmt(6, 10, 1, 4, 0);
    GXSetVtxAttrFmt(6, 11, 1, 5, 0);
    GXSetVtxAttrFmt(6, 13, 1, 4, 0);
    ((BpcRenderer *)self->renderer)->vtxFormat = 6;
    ((BpcRenderer *)self->renderer)->unk58 = 0;
    /* No files loaded and nothing to draw yet, in the 3D list and in the 2D list. */
    memset(self->files, 0, sizeof(self->files));
    self->fileCount = 0;
    memset(self->drawList, 0, sizeof(self->drawList));
    self->drawCount = 0;
    memset(self->drawList2D, 0, sizeof(self->drawList2D));
    self->drawCount2D = 0;
}
#endif
