/* game/engine/system_pad_part6.c  0x8001BBCC-0x8001BD6C. File name and borders are suggestions; see docs/regions/engine.md. */
#include "wb/engine.h"

s32 Pad_ConvertToClassic(Pad *self, s32 buttons);
s32 Pad_GetGameDataState(s32 arg0, s32 arg1);

/* 8001BBCC size 0x34 likely: returns state 298[channel] | live: ran only where expected */
s32 Pad_GetGameDataState(s32 arg0, s32 arg1) {
    s32 temp_r0;
    void *temp_r3;

    temp_r3 = arg0 + (arg1 * 4);
    temp_r0 = M2C_FIELD(temp_r3, s32 *, 0x298);
    if (temp_r0 == 0) {
        return 2;
    }
    if (temp_r0 == 5) {
        return M2C_FIELD(temp_r3, s32 *, 0x288);
    }
    return 1;
}

/* 8001BC00 size 0xEC proven: 0x101 core, 0x102 acc, 0x103 nunchuk, 0x104 classic */
#if 0 /* exact on its own, but not inside this file yet */
s32 Pad_HasFeature(Pad *self, s32 arg1, s32 arg2) {
    Pad *temp_r3;
    s32 var_r4;
    u8 temp_r3_2;

    var_r4 = 0;
    temp_r3 = &self[arg1];
    if ((s32) temp_r3->deviceState == 0xFD) {
        return 0;
    }
    switch (arg2) {                                 /* irregular */
    case 0x101:
        if ((s8) (u8) temp_r3->wpadErr != -4) {
            var_r4 = 1;
        }
        break;
    case 0x102:
        if (((s8) (u8) temp_r3->wpadErr == 0) && ((temp_r3_2 = temp_r3->dataFormat, ((temp_r3_2 == 1) != 0)) || (temp_r3_2 == 2) || (temp_r3_2 == 4) || (temp_r3_2 == 5) || ((u8) (temp_r3_2 + 0xF9) <= 1U))) {
            var_r4 = 1;
        }
        break;
    case 0x103:
        if (((s8) (u8) temp_r3->wpadErr == 0) && ((u8) temp_r3->devType == 1)) {
            var_r4 = 1;
        }
        break;
    case 0x104:
        if (((s8) (u8) temp_r3->wpadErr == 0) && ((u8) temp_r3->devType == 2)) {
            var_r4 = 1;
        }
        break;
    }
    return var_r4;
}
#endif

/* 8001BCEC size 0x80 proven: maps core button bits to classic bits */
/* Translates remote and Nunchuk buttons to the matching Classic Controller buttons. The result uses the high 16
 * bits, as the other pad functions expect. */
s32 Pad_ConvertToClassic(Pad *self, s32 buttons) {
    s32 result = 0;

    /* The directional pad: up, down, left, right. */
    if (buttons & 8) {
        result |= 0x10000;
    }
    if (buttons & 4) {
        result |= 0x40000000;
    }
    if (buttons & 1) {
        result |= 0x20000;
    }
    if (buttons & 2) {
        result |= 0x80000000;
    }
    /* A stays A and B stays B. */
    if (buttons & 0x800) {
        result |= 0x100000;
    }
    if (buttons & 0x400) {
        result |= 0x400000;
    }
    /* Nunchuk C becomes Y and Nunchuk Z becomes X. */
    if (buttons & 0x4000) {
        result |= 0x200000;
    }
    if (buttons & 0x2000) {
        result |= 0x80000;
    }
    /* Plus and minus. */
    if (buttons & 0x10) {
        result |= 0x04000000;
    }
    if (buttons & 0x1000) {
        result |= 0x10000000;
    }
    return result;
}
