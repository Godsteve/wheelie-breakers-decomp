/* game/race1/race_stage_hit.c  0x800680E0-0x800681AC. File name and borders are suggestions; see docs/regions/race1.md. */
#include "wb/race1.h"

void *HitNode_dtor(HitNode *self, s32 mode);
StageHit *StageHit_ctor(StageHit *self);
void *StageHit_dtor(StageHit *self, s32 mode);
void __destroy_new_array(void *block, void *dtor);
void __dl__FPv(s32 arg0);
void operator_delete_array(s32 arg0);
s32 operator_new_array(s32 arg0, s32 arg1);

/* 800680E0 size 0x44 likely: clears nodes, allocates a 0x1F40 byte buffer | live: ran only where expected */
StageHit *StageHit_ctor(StageHit *self) {
    self->file = NULL;
    self->buffer = operator_new_array(0x1F40, 1);
    return self;
}

/* 80068124 size 0x88 likely: deletes node array and buffer | live: ran only where expected */
/* Destructor of the course collision data. Frees the box nodes and the buffer; with mode above 0 the object
 * itself too. */
void *StageHit_dtor(StageHit *self, s32 mode) {
    if (self != NULL) {
        if (self->nodes != NULL) {
            __destroy_new_array(self->nodes, HitNode_dtor);
            self->nodes = NULL;
        }
        if (self->buffer != NULL) {
            operator_delete_array(self->buffer);
            self->buffer = NULL;
        }
        if (mode > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}
