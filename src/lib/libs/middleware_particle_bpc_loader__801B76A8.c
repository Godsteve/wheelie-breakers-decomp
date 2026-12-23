/* lib/libs/middleware_particle_bpc_loader__801B76A8.c: Bpc_SwapS32. Belongs to lib/libs/middleware_particle_bpc_loader.c, kept apart because its declarations differ from its neighbours'. */
/* 801B76A8 size 0x20 likely: little-endian to big-endian read */
#include "wb/libs.h"

#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4f.h"

/* start of every definition block */
typedef struct BpcHeader {
    /* 0x00 */ u32 type;
    /* 0x04 */ u32 flags;
    /* 0x08 */ u32 unk8;
} BpcHeader;

static inline s32 BpcHeader_Init(BpcHeader *self, u32 type) {
    if (self == NULL) {
        return 0;
    }
    self->type = type;
    self->flags = 0;
    self->unk8 = 0;
    return 1;
}

#define SWAP_BYTES(x) ((((x) & 0xFF) << 8) | (((x) >> 8) & 0xFF))
#define SWAP_HALF(x) ((((x) >> 8) & 0xFF) | (((x) << 8) & 0xFF00))

/* Changes the byte order of a signed 32-bit value, because effect files are little-endian and the Wii is
 * big-endian. The upper bits set by 0xFFFF0000 are shifted out and have no effect. */
u32 Bpc_SwapS32(s32 value) {
    s32 high = value >> 16;
    u32 low = SWAP_BYTES(value) | 0xFFFF0000;

    return SWAP_HALF(high) | (low << 16);
}
