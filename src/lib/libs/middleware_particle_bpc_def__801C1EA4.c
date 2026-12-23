/* lib/libs/middleware_particle_bpc_def__801C1EA4.c: BpcDef_CreateParticle. Belongs to lib/libs/middleware_particle_bpc_def.c, kept apart because its declarations differ from its neighbours'. */
/* 801C1EA4 size 0x54 likely: position in the library object order, behaviour and call structure */
#include "wb/libs.h"

#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4f.h"

s32 BpcDef_Alloc(BpcNodeDef **out);

/* Takes a free definition from the pool and makes it a particle that uses texture 0. Returns BPC_OK or the
 * error of the pool; out is only set after success. */
s32 BpcDef_CreateParticle(BpcNodeDef **out) {
    BpcNodeDef *def;
    s32 result = BpcDef_Alloc(&def);

    if (result == BPC_OK) {
        *out = def;
        (*out)->type = BPC_NODE_PARTICLE;
        def->texture = 0;
    }
    return result;
}
