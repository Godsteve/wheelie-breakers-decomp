/* lib/libs/rvl_sdk_homebuttonmenulib_hbmbase_3.c  0x801CAF8C-0x801CAFB0. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

void MotorCallback__10homebuttonFP7OSAlarmP9OSContext(void);
M2C_UNK OSGetAlarmUserData();
M2C_UNK stopMotor__Q210homebutton10ControllerFv();

/* 801CAF8C size 0x24 likely: alarm handler stopping motor */
void MotorCallback__10homebuttonFP7OSAlarmP9OSContext(void) {
    OSGetAlarmUserData();
    stopMotor__Q210homebutton10ControllerFv();
}
