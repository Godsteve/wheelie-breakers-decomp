/* lib/libs/rvl_sdk_homebuttonmenulib_hbmcontroller_3_part3.c  0x801C5C04-0x801C5C7C. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

void WPADControlMotor(s32 arg0, s32 arg1);
void getController__Q210homebutton10ControllerFv(void);
s32 isPlayReady__Q210homebutton10ControllerCFv(void *arg0);
s32 isPlayReady__Q210homebutton9RemoteSpkCFl(s32 arg0, s32 arg1);
s32 isPlaying__Q210homebutton9RemoteSpkCFl(s32 arg0, s32 arg1);
void startMotor__Q210homebutton10ControllerFv(void *arg0);

/* 801C5C04 size 0x10 likely: position in the library object order, behaviour and call structure */
s32 isPlayReady__Q210homebutton10ControllerCFv(void *arg0) {
    return isPlayReady__Q210homebutton9RemoteSpkCFl(M2C_FIELD(arg0, s32 *, 0x20), M2C_FIELD(arg0, s32 *, 0));
}

/* 801C5C14 size 0x4 none:  */
void getController__Q210homebutton10ControllerFv(void) {

}

/* 801C5C18 size 0x64 likely: position in the library object order, behaviour and call structure */
void startMotor__Q210homebutton10ControllerFv(void *arg0) {
    s32 temp_r4;

    temp_r4 = M2C_FIELD(arg0, s32 *, 0);
    if ((temp_r4 < 4) && ((s32) M2C_FIELD(arg0, u8 *, 0x44) != 0) && (isPlaying__Q210homebutton9RemoteSpkCFl(M2C_FIELD(arg0, s32 *, 0x20), temp_r4) == 0)) {
        M2C_FIELD(arg0, s8 *, 0x1C) = 1;
        WPADControlMotor(M2C_FIELD(arg0, s32 *, 0), 1);
    }
}
