/* lib/libs/sound_sdy_play_3_part5.c  0x801EC418-0x801EC60C. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

s32 Sdy_CheckCanPlay(s32 arg0, s32 arg1, s32 arg2);
s32 Sdy_CheckIdClass(u32 arg0);
u32 Sdy_GetIdNumber();
s32 Sdy_GetSoundIdClassPublic(void);
s8 Sdy_LimitVoicesA();
s8 Sdy_LimitVoicesC(u8);
s8 Sdy_LimitVoicesD(u8);
extern s32 Sdy_ListenerCount;
u8 Sdy_LookupPriority(s32, s32, s32);
u8 Sdy_LookupPriorityB();

/* 801EC418 size 0x8C likely: same ranges as 801EAFCC */
s32 Sdy_GetSoundIdClassPublic(void) {
    u32 temp_r3;

    temp_r3 = Sdy_GetIdNumber();
    if ((temp_r3 >= 0x4F8U) && (temp_r3 <= 0x500U)) {
        return 4;
    }
    if ((temp_r3 >= 0x3C5U) && (temp_r3 <= 0x4F7U)) {
        return 5;
    }
    if (temp_r3 <= 0x1DU) {
        return 1;
    }
    if (((temp_r3 >= 0x3A7U) && (temp_r3 <= 0x3C4U)) || ((temp_r3 >= 0x1EU) && (temp_r3 <= 0x3A6U))) {
        return 2;
    }
    return 0xFF;
}

/* 801EC4A4 size 0x30 guess: sdy play module, call structure */
s32 Sdy_CheckIdClass(u32 arg0) {
    if ((arg0 >= 0x3A7U) && (arg0 <= 0x500U)) {
        return 3;
    }
    if (arg0 <= 0x3A6U) {
        return 2;
    }
    return 0;
}

/* 801EC4D4 size 0x138 guess: sdy play module, call structure */
s32 Sdy_CheckCanPlay(s32 arg0, s32 arg1, s32 arg2) {
    s32 var_r4;
    s8 temp_r3;
    s8 temp_r3_2;
    u8 temp_r30;
    u8 temp_r3_3;

    temp_r30 = Sdy_LookupPriorityB();
    temp_r3_3 = Sdy_LookupPriority(arg0, arg1, arg2);
    if (temp_r3_3 != 7) {
        if (Sdy_LimitVoicesC(temp_r3_3) == 1) {
            if (temp_r3_3 == 6) {
                temp_r3_2 = Sdy_LimitVoicesA();
                switch ((s32) Sdy_ListenerCount) {  /* irregular */
                case 1:
                    var_r4 = 2;
                    break;
                case 2:
                    var_r4 = 2;
                    break;
                case 3:
                    var_r4 = 3;
                    break;
                case 4:
                    var_r4 = 4;
                    break;
                default:
                    var_r4 = 2;
                    break;
                }
                return (s32) ((temp_r3_2 - var_r4) | (var_r4 - temp_r3_2)) >> 0x1F;
            }
            if (Sdy_LimitVoicesA() > 0) {
                temp_r3 = Sdy_LimitVoicesD(temp_r30);
                return (s32) (-temp_r3 | temp_r3) >> 0x1F;
            }
            return 1;
        }
        return -1;
    }
    return 0;
}
