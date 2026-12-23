/* lib/libs/middleware_particle_bpc_loader__801BBBB8.c: Bpc_LoadNode. Belongs to lib/libs/middleware_particle_bpc_loader.c, kept apart because its declarations differ from its neighbours'. */
/* 801BBBB8 size 0x358 likely: type 0 group, 1 particle */
#include "wb/libs.h"

#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#define WB_BPC_LOADER
#include "wb/lib_r4f.h"

extern const u32 lbl_8029DAD8[15][2]; /* flag in the file, flag of the definition */
struct BphResource;
s32 BpcDef_CreateParticle(BpcNodeDef **out);
s32 BpcNode_InitDefault(BpcNodeDef *self);
s32 Bpc_LoadParticle(BpcNodeDef **out, BpcLoadState *state, struct BphResource *resource, u32 *data);
s32 Bpc_LoadGroup(BpcNodeDef **out, BpcLoadState *state, struct BphResource *resource, u32 *data);

static inline s32 Bpc_LoadTexturedParticle(BpcNodeDef **out, BpcLoadState *state, struct BphResource *resource, u32 *data) {
    if (!Bpc_LoadParticle(out, state, resource, data)) {
        return 0;
    }
    if (state->patternCount != 0) {
        (*out)->texture = state->textures[0];
    } else {
        (*out)->texture = 0;
    }
    return 1;
}

/* Reads one node of the effect file, a particle or a group with children. The node is created and returned
 * through out. Returns 1 for success, 0 for an error. */
s32 Bpc_LoadNode(BpcNodeDef **out, BpcLoadState *state, struct BphResource *resource, u32 *data) {
    u32 *body;
    s32 life;
    s32 lifeRange;
    u32 fileFlags;
    s32 type;
    u32 priority;
    s32 i;
    u32 flags = 0;
    BpcNodeDef *node;

    /* life time with its random part, flags and node type */
    life = Bpc_ReadS32(&data[0]);
    lifeRange = Bpc_ReadS32(&data[1]);
    fileFlags = Bpc_ReadU32(&data[2]);
    type = Bpc_ReadS32(&data[3]);
    if (out == NULL) {
        return 0;
    }
    /* since version 2 the fifth word is the drawing order */
    if (state->version > 1) {
        priority = Bpc_SwapUnsigned(data[4]);
        body = SKIP(data, 0x14);
    } else {
        priority = 0;
        body = SKIP(data, 0x14);
    }
    switch (type) {
    case BPC_NODE_PARTICLE:
        if (BpcDef_CreateParticle(out) != BPC_OK) {
            return 0;
        }
        if (!BpcNode_InitDefault(*out)) {
            return 0;
        }
        /* translate the flags of the file to the flags of the engine */
        for (i = 0; i < 15; i++) {
            if (fileFlags & lbl_8029DAD8[i][0]) {
                flags |= lbl_8029DAD8[i][1];
            }
        }
        (*out)->flags |= flags;
        if (!Bpc_LoadTexturedParticle(out, state, resource, SKIP(body, 4))) {
            return 0;
        }
        node = *out;
        /* this file flag is translated by hand and only for particles */
        if (fileFlags & 0x20) {
            node->flags |= 0x80;
        }
        node->priority = priority;
        break;
    case BPC_NODE_GROUP:
        if (!Bpc_LoadGroup(out, state, resource, body)) {
            return 0;
        }
        for (i = 0; i < 15; i++) {
            if (fileFlags & lbl_8029DAD8[i][0]) {
                flags |= lbl_8029DAD8[i][1];
            }
        }
        (*out)->flags |= flags;
        break;
    }
    node = *out;
    /* without transparency: source factor 1, destination factor 0, so the picture just replaces what is behind it */
    if (!(node->flags & BPC_DEF_ALPHA) && type == BPC_NODE_PARTICLE) {
        node->blendSource = 1;
        node->blendDest = 0;
    }
    /* from time units of the file to ticks (200 each, unless Bpc_Load has set another number) */
    node->life = life * lbl_803B1D90;
    node->lifeRange = lifeRange * lbl_803B1D90;
    return 1;
}
