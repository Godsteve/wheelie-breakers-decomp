/* game/race2/card_card_info.c  0x8007B520-0x8007B588. File name and borders are suggestions; see docs/regions/race2.md. */
#include "wb/race2.h"

void CardInfo_Create(void);
extern s32 gCardInfo;
s32 operator_new(s32 arg0, s32 arg1);

/* 8007B520 size 0x68 proven: allocates 0x28 singleton gCardInfo */
void CardInfo_Create(void) {
    s32 temp_r3;

    if ((s32) gCardInfo == 0) {
        temp_r3 = operator_new(0x28, 0);
        if (temp_r3 != 0) {
            M2C_FIELD(temp_r3, s32 *, 4) = 0;
            M2C_FIELD(temp_r3, s32 *, 8) = 0;
            M2C_FIELD(temp_r3, s32 *, 0xC) = 0;
            M2C_FIELD(temp_r3, s32 *, 0x10) = 0;
            M2C_FIELD(temp_r3, s32 *, 0x14) = 0;
            M2C_FIELD(temp_r3, s32 *, 0x18) = 0;
            M2C_FIELD(temp_r3, s32 *, 0x1C) = 0;
            M2C_FIELD(temp_r3, s32 *, 0x20) = 0;
            M2C_FIELD(temp_r3, s8 *, 0) = 0;
        }
        gCardInfo = temp_r3;
    }
}
