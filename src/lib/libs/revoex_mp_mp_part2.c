/* lib/libs/revoex_mp_mp_part2.c  0x801F19FC-0x801F1A80. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

s32 MPiAllocateFromQueue(s32 arg0, s32 *arg1, s32 arg2);
s32 OSReceiveMessage(void *arg0, s32 *arg1, s32 arg2);

/* 801F19FC size 0x84 likely: local wireless multi-play layer over WD, call structure */
s32 MPiAllocateFromQueue(s32 arg0, s32 *arg1, s32 arg2) {
    s32 sp8;

    if (arg2 == 1) {
        OSReceiveMessage((void *) arg0, &sp8, 1);
        goto block_4;
    }
    if (OSReceiveMessage((void *) arg0, &sp8, 0) == 0) {
        *arg1 = 0;
        return -0xED;
    }
block_4:
    *arg1 = sp8;
    if (sp8 == 0) {
        return -0x100;
    }
    return 0;
}
