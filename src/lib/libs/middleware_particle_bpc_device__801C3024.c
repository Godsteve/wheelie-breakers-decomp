/* lib/libs/middleware_particle_bpc_device__801C3024.c: BpcDevice_GetViewSlot. Belongs to lib/libs/middleware_particle_bpc_device.c, kept apart because its declarations differ from its neighbours'. */
/* 801C3024 size 0x90 likely: 0x80 byte slots */
#include "wb/libs.h"

#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4f.h"

void BpcMtx44_Identity(BpcMtx44 mtx);

/* Returns a view slot of the device through out and resets its matrix and vertex settings. The loop does not
 * stop at a given slot, so out is always the last one; with view 0 every slot also gets default values. Always
 * returns BPC_OK. */
s32 BpcDevice_GetViewSlot(BpcDevice *self, s32 view, BpcViewSlot **out) {
    BpcViewSlot *slot = NULL;
    u32 i;

    for (i = 0; i < self->slotCount; i++) {
        slot = &self->slots[i];
        if (view == 0) {
            slot->unk60 = 0;
            slot->unk61 = 0;
            slot->unk62 = 0;
            slot->unk63 = 1;
            slot->unk64 = 1;
        }
        *out = slot;
    }
    BpcMtx44_Identity(slot->viewMtx);
    slot->vertexFormat = 0;
    slot->matrixId = 0;
    return BPC_OK;
}
