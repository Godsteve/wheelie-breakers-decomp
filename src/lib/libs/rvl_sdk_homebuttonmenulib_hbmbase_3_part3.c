/* lib/libs/rvl_sdk_homebuttonmenulib_hbmbase_3_part3.c  0x801CF790-0x801CF7E0. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

M2C_UNK AxSoundMain__10homebuttonFv();
M2C_UNK updateSound__Q210homebutton10ControllerFv(s32);
void update_sound__Q210homebutton10HomeButtonFv(void *arg0);

/* 801CF790 size 0x50 likely: position in the library object order, behaviour and call structure */
void update_sound__Q210homebutton10HomeButtonFv(void *arg0) {
    s32 var_r31;
    void *var_r30;

    var_r30 = arg0;
    AxSoundMain__10homebuttonFv();
    var_r31 = 0;
    do {
        updateSound__Q210homebutton10ControllerFv(M2C_FIELD(var_r30, s32 *, 0x2AC));
        var_r31 += 1;
        var_r30 += 4;
    } while (var_r31 < 4);
}
