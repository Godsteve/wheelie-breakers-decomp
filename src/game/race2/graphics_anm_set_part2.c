/* game/race2/graphics_anm_set_part2.c  0x8007C414-0x8007C4C4. File name and borders are suggestions; see docs/regions/race2.md. */
#include "wb/race2.h"

void AnmSet_Attach(AnmSet *self, void *model);
void Model_SetAnim(void *model, void *anmObj);

/* 8007C414 size 0xB0 proven: attaches each kind to the model */
/* Connects all animations of the set with a model. */
void AnmSet_Attach(AnmSet *self, void *model) {
    if (self->anmObj[0] != NULL) {
        Model_SetAnim(model, self->anmObj[0]);
    }
    if (self->anmObj[1] != NULL) {
        Model_SetAnim(model, self->anmObj[1]);
    }
    if (self->anmObj[2] != NULL) {
        Model_SetAnim(model, self->anmObj[2]);
    }
    if (self->anmObj[3] != NULL) {
        Model_SetAnim(model, self->anmObj[3]);
    }
    if (self->anmObj[4] != NULL) {
        Model_SetAnim(model, self->anmObj[4]);
    }
    if (self->anmObj[5] != NULL) {
        Model_SetAnim(model, self->anmObj[5]);
    }
}
