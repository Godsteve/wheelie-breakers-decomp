#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
s32 rand(void);
#include "wb/lib_r4f.h"

BpcGenerator *BpcEmitter_Unlink(BpcGenerator *list, BpcGenerator *self);
void BpcEmitter_Free(BpcGenerator *self);

/* Gives all emitters of a group back to the pool, so that nothing new is created. */
void BpcGroup_FreeEmitters(BpcNode *self) {
    BpcGenerator *generator = self->u.group.generators;

    while (generator != NULL) {
        self->u.group.generators = BpcEmitter_Unlink(generator, generator);
        BpcEmitter_Free(generator);
        generator = self->u.group.generators;
    }
}
