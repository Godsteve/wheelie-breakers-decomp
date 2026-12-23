/* lib/libs/middleware_particle_bpc_loader__801BBF10.c: Bpc_LoadGroup. Belongs to lib/libs/middleware_particle_bpc_loader.c, kept apart because its declarations differ from its neighbours'. */
/* 801BBF10 size 0xF4 likely: group and children */
#include "wb/libs.h"

#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#define WB_BPC_LOADER
#include "wb/lib_r4f.h"

s32 BpcDef_CreateGroup(BpcNodeDef **out);
void BpcDef_AppendChild(BpcNodeDef *self, BpcNodeDef *child);
struct BphResource;
u32 *Bpc_LoadGroupBody(BpcNodeDef *def, BpcLoadState *state, struct BphResource *resource, u32 *data);
s32 Bpc_LoadEmitter(BpcNodeDef **out, BpcLoadState *state, struct BphResource *resource, u32 *data);

/* Reads a group and all emitters in it. Each entry of the list is an offset to an emitter, whose node becomes a
 * child of the group. Returns 1 for success, 0 for an error. */
s32 Bpc_LoadGroup(BpcNodeDef **out, BpcLoadState *state, struct BphResource *resource, u32 *data) {
    BpcNodeDef *child = NULL;
    s32 count;
    s32 i;

    data = SKIP(data, 4);
    if (BpcDef_CreateGroup(out) != BPC_OK) {
        return 0;
    }
    /* transform and gravity of the group itself */
    data = Bpc_LoadGroupBody(*out, state, resource, data);
    count = Bpc_ReadS32(data);
    data = SKIP(data, 4);
    for (i = 0; i < count; i++) {
        /* the offset counts from behind its own word */
        u32 offset = Bpc_ReadU32(&data[0]);
        u32 *emitter = SKIP((u32) data + (u64) offset, 4);

        data = SKIP(data, 4);
        if (!Bpc_LoadEmitter(&child, state, resource, emitter)) {
            return 0;
        }
        BpcDef_AppendChild(*out, child);
    }
    return 1;
}
