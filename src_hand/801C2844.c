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
