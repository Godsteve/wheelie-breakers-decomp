/* lib/libs/middleware_particle_bpc_loader__801BCD78.c: Bpc_Load. Belongs to lib/libs/middleware_particle_bpc_loader.c, kept apart because its declarations differ from its neighbours'. */
/* 801BCD78 size 0x234 likely: checks BMEA magic */
#include "wb/libs.h"

#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#define WB_BPC_LOADER
#include "wb/lib_r4f.h"

extern const u32 lbl_8029DAD8[15][2]; /* flag in the file, flag of the definition */

s32 BpcDef_CreateGroup(BpcNodeDef **out);
void BpcDef_AppendChild(BpcNodeDef *self, BpcNodeDef *child);
s32 BpcRootGroup_InitDefault(BpcNodeDef *self);
u32 Bpc_SwapS32(s32 value);
u32 Bpc_SwapU32(u32 value);

typedef struct BphResource {
    /* 0x0000 */ u8 unk0[0x8208];
    /* 0x8208 */ s32 rootCurveFormat;
    /* 0x820C */ s32 ticksPerUnit;
} BphResource;

u32 *Bpc_LoadRootCurveAlt(BpcTrackDef *def, u32 *data);
u32 *Bpc_LoadRootCurve(BpcTrackDef *def, s32 kind, u32 *data);
s32 Bpc_LoadEmitter(BpcNodeDef **out, BpcLoadState *state, BphResource *resource, u32 *data);

/* data: "BMEA", version, unused word, root group */
s32 Bpc_Load(u32 *data, u32 size, BphResource *resource, BpcNodeDef **out) {
    BpcLoadState state;
    BpcNodeDef *child;
    char *magic = (char *) data;
    u32 version;
    u32 flags;
    s32 i;
    s32 count;
    u32 fileFlags;
    BpcNodeDef *root;
    u32 blockSize;
    u32 *cursor;

    if (magic[0] != 'B' || magic[1] != 'M' || magic[2] != 'E' || magic[3] != 'A') {
        return 0;
    }
    version = data[1];
    data = SKIP(data, 0xC);
    if (resource->ticksPerUnit != 0) {
        lbl_803B1D90 = resource->ticksPerUnit;
    }
    if (BpcDef_CreateGroup(out) != BPC_OK) {
        return 0;
    }
    root = *out;
    flags = 0;
    if (!BpcRootGroup_InitDefault(root)) {
        return 0;
    }
    if (resource->rootCurveFormat == 1) {
        cursor = Bpc_LoadRootCurveAlt(&root->position, data);
        cursor = Bpc_LoadRootCurveAlt(&root->rotation, cursor);
    } else {
        cursor = Bpc_LoadRootCurve(&root->position, 0, data);
        cursor = Bpc_LoadRootCurve(&root->rotation, 1, cursor);
    }
    root->scale.value.x = 1.0f;
    root->scale.value.y = 1.0f;
    root->scale.value.z = 1.0f;
    root->scale.value.w = 1.0f;
    fileFlags = Bpc_SwapU32(cursor[0]);
    cursor = SKIP(cursor, 4);
    for (i = 0; i < 15; i++) {
        if (fileFlags & lbl_8029DAD8[i][0]) {
            flags |= lbl_8029DAD8[i][1];
        }
    }
    root->flags |= flags;
    count = Bpc_SwapS32(cursor[0]);
    cursor = SKIP(cursor, 4);
    state.version = version;
    child = NULL;
    for (i = 0; i < count; i++) {
        blockSize = Bpc_SwapS32(cursor[0]);
        if (!Bpc_LoadEmitter(&child, &state, resource, SKIP(cursor, 4))) {
            return 0;
        }
        BpcDef_AppendChild(root, child);
        cursor = SKIP(cursor, blockSize);
    }
    return 1;
}
