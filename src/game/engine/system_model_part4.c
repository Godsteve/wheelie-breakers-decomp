/* game/engine/system_model_part4.c  0x800254D4-0x800254E8. File name and borders are suggestions; see docs/regions/engine.md. */
#include "wb/engine.h"

s32 Model_IsValid(Model *self);

/* 800254D4 size 0x14 proven: flag 0x10000000 not set */
/* Returns 0 when the model was not found by its name (flag 0x10000000). */
s32 Model_IsValid(Model *self) {
    return !(self->flags & 0x10000000);
}
