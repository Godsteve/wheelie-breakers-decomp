/* lib/libs/middleware_particle_bpc_instance__801BDE14.c: BpcGroup_Destroy. Belongs to lib/libs/middleware_particle_bpc_instance.c, kept apart because its declarations differ from its neighbours'. */
/* 801BDE14 size 0x9C likely: entry 0 of table 803B5E38 */
#include "wb/libs.h"

#pragma cplusplus on
extern "C" {
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4f.h"

extern void (*const sBpcDestroyTable[2])(BpcNode *node);
BpcGenerator *BpcEmitter_Unlink(BpcGenerator *list, BpcGenerator *self);
void BpcEmitter_Free(BpcGenerator *self);
void BpcInstance_Free(BpcNode *self);

static inline BpcGenerator *BpcGroup_GetGenerators(const BpcNode *self) {
    return self->u.group.generators;
}

/* Destroys a running group: first its emitters, then all children, then the group itself. */
void BpcGroup_Destroy(BpcNode *self) {
    BpcGenerator *generator = BpcGroup_GetGenerators(self);
    BpcNode *child;
    BpcNode *next;

    /* give all emitters back to their pool */
    while (generator != NULL) {
        self->u.group.generators = BpcEmitter_Unlink(self->u.group.generators, generator);
        BpcEmitter_Free(generator);
        generator = BpcGroup_GetGenerators(self);
    }
    /* each type of child has its own destroy function */
    child = self->child;
    while (child != NULL) {
        next = child->next;
        sBpcDestroyTable[child->type](child);
        child = next;
    }
    BpcInstance_Free(self);
}
}
#pragma cplusplus reset
