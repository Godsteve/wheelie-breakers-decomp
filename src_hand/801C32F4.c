#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4f.h"

extern BpcDevice sBpcDevice;
void *memset(void *dst, int value, u32 size);

/* Sets up the particle device with slotCount view slots in the given work memory. Returns BPC_ERR_BUSY when it
 * is set up already or the count is 0, and BPC_ERR_SMALL when the memory is too small. */
s32 BpcDevice_Init(s32 unused, const u32 *slotCount, void *work, u32 size, BpcDevice **out) {
    BpcDevice *device = &sBpcDevice;

    if (device->slots != NULL) {
        return BPC_ERR_BUSY;
    }
    if (size < *slotCount * sizeof(BpcViewSlot)) {
        return BPC_ERR_SMALL;
    }
    /* the whole memory gets 0xFF first, the used part 0 later */
    memset(work, 0xFF, size);
    if (*slotCount != 0) {
        device->slots = (BpcViewSlot *) work;
        device->slotCount = *slotCount;
        memset(work, 0, *slotCount * sizeof(BpcViewSlot));
    } else {
        return BPC_ERR_BUSY;
    }
    *out = device;
    return BPC_OK;
}
