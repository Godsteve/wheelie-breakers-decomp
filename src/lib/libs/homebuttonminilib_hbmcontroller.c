/* lib/libs/homebuttonminilib_hbmcontroller.c  0x801C5C7C-0x801C5CAC. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

void WPADControlMotor(s32 arg0, s32 arg1);
void stopMotor__Q210homebutton10ControllerFv(void *arg0);

/* 801C5C7C size 0x30 exact match: position in the library object order, behaviour and call structure */
void stopMotor__Q210homebutton10ControllerFv(void *arg0) {
    s32 temp_r5;

    temp_r5 = M2C_FIELD(arg0, s32 *, 0);
    if ((temp_r5 < 4) && ((s32) M2C_FIELD(arg0, u8 *, 0x1C) != 0)) {
        M2C_FIELD(arg0, u8 *, 0x1C) = 0U;
        WPADControlMotor(temp_r5, 0);
    }
}
