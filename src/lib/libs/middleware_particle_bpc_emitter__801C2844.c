/* lib/libs/middleware_particle_bpc_emitter__801C2844.c: BpcEmitter_Create. Belongs to lib/libs/middleware_particle_bpc_emitter.c, kept apart because its declarations differ from its neighbours'. */
/* 801C2844 size 0x80 likely: position in the library object order, behaviour and call structure */
#include "wb/libs.h"

#include "wb/lib_r4f.h"

typedef s32 (*BpcEmitterInit)(BpcGenerator *self, const BpcEmission *emission);

extern BpcGenerator *sBpcEmitterFreeList;
extern const BpcEmitterInit sBpcEmitterInitTable[2]; /* by emission type: cycles, burst */

/* Takes an emitter from the pool and prepares it for a node definition. The kind of emission chooses the start
 * function. Returns BPC_ERR_MEMORY when no emitter is free. */
s32 BpcEmitter_Create(const BpcNodeDef *def, BpcGenerator **out) {
    u32 type;
    BpcEmitterInit init;
    const BpcEmission *emission = &def->emission;

    if (sBpcEmitterFreeList == NULL) {
        return BPC_ERR_MEMORY;
    }
    *out = sBpcEmitterFreeList;
    type = emission->type;
    /* type 0 cycles, 1 burst */
    init = sBpcEmitterInitTable[type];
    sBpcEmitterFreeList = sBpcEmitterFreeList->next;
    (*out)->next = NULL;
    (*out)->def = def;
    (*out)->timer = 0;
    (*out)->type = type;
    (*out)->flags &= ~BPC_FINISHED;
    return init(*out, emission);
}
