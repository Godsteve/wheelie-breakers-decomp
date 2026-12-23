/* lib/libs/middleware_particle_bpc_loader__801BCA84.c: Bpc_LoadEmitter. Belongs to lib/libs/middleware_particle_bpc_loader.c, kept apart because its declarations differ from its neighbours'. */
/* 801BCA84 size 0x2F4 likely: position in the library object order, behaviour and call structure */
#include "wb/libs.h"

#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#define WB_BPC_LOADER
#include "wb/lib_r4f.h"
struct BphResource;
u32 *Bpc_LoadPatternTable(BpcLoadState *state, u32 *data);
s32 Bpc_LoadNode(BpcNodeDef **out, BpcLoadState *state, struct BphResource *resource, u32 *data);
u32 *Bpc_LoadBurstEmission(BpcEmission *self, u32 *data);

static inline u32 *Bpc_LoadCycleEmission(BpcEmission *self, u32 *data) {
    f32 delayRange;
    s32 mode;
    s32 hasDelay;
    s32 delay;
    s32 created;
    f32 period;
    s32 cycles;

    self->type = 0;
    created = Bpc_ReadS32(&data[1]);
    Bpc_StoreF32(&period, *(f32 *) &data[2]);
    cycles = Bpc_ReadS32(&data[0]);
    self->cycles = cycles;
    self->count = created;
    self->period = (s32) period * lbl_803B1D90;
    data = SKIP(data, 8);
    delay = (s32) Bpc_ReadF32(*(f32 *) &data[1]);
    data = SKIP(data, 8);
    delayRange = Bpc_ReadF32(*(f32 *) &data[0]);
    mode = Bpc_ReadS32(&data[1]);
    hasDelay = Bpc_ReadS32(&data[2]);
    data = SKIP(data, 0xC);
    self->delay = delay * lbl_803B1D90;
    self->delayRange = (s32) delayRange * lbl_803B1D90;
    if (mode) {
        self->mode = 1;
    } else {
        self->mode = 0;
    }
    if (hasDelay) {
        self->hasDelay = 1;
    } else {
        self->hasDelay = 0;
    }
    return data;
}

/* Reads one emitter: the pattern table, the node that it creates and the rule when to create it. The finished
 * node definition is returned through out. Returns 1 for success, 0 for an error. */
s32 Bpc_LoadEmitter(BpcNodeDef **out, BpcLoadState *state, struct BphResource *resource, u32 *data) {
    BpcNodeDef *node = NULL;
    BpcEmission *emission;
    u32 size;
    s32 kind;
    u32 *next;

    /* step over a header of 0x80 bytes */
    data = SKIP((u32) data + (u64) 0x80, 0);
    state->patternCount = Bpc_ReadS32(data);
    data = Bpc_LoadPatternTable(state, SKIP(data, 4));
    if (data == NULL) {
        return 0;
    }
    /* the node lies behind the emission data */
    size = Bpc_ReadS32(data);
    data = SKIP(data, 4);
    if (!Bpc_LoadNode(&node, state, resource, (u32 *) (size + (u32) data))) {
        return 0;
    }
    /* 1 = in cycles, 2 = in bursts at key times */
    kind = Bpc_ReadS32(data);
    data = SKIP(data, 4);
    emission = &node->emission;
    switch (kind) {
    case 1:
        next = Bpc_LoadCycleEmission(emission, data);
        break;
    case 2:
        next = Bpc_LoadBurstEmission(emission, data);
        break;
    default:
        next = NULL;
        break;
    }
    if (next == NULL) {
        return 0;
    }
    *out = node;
    return 1;
}
