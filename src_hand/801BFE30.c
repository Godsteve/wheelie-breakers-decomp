#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
s32 rand(void);
#include "wb/lib_r4f.h"

extern s32 (*const lbl_802625E4[3])(BpcTrack *self, const BpcTrackDef *def);

/* Starts a one-number track from its definition. The start function is chosen by type: constant, movement or
 * keys. */
s32 BpcAlphaCurve_Init(BpcTrack *self, const BpcTrackDef *def) {
    self->type = def->type;
    self->flags &= ~BPC_FINISHED;
    self->def = def;
    self->age = 0;
    return lbl_802625E4[self->type](self, def);
}
