/* lib/libs/middleware_particle_bpc_instance_part3.c  0x801BE0B4-0x801BE16C. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"


/* 801BE0B4 size 0x5C likely: position in the library object order, behaviour and call structure */
#pragma push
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
#pragma pop

/* 801BE110 size 0x5C likely: position in the library object order, behaviour and call structure */
#pragma push
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
s32 rand(void);
#include "wb/lib_r4f.h"

extern void (*const sBpcDestroyTable[2])(BpcNode *node);

/* Destroys all children of a group with the destroy function of their type. */
void BpcGroup_DestroyChildren(BpcNode *self) {
    BpcNode *child = self->child;
    BpcNode *next;

    while (child != NULL) {
        next = child->next;
        sBpcDestroyTable[child->type](child);
        child = next;
    }
}
#pragma pop
