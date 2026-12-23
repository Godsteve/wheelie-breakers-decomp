/* lib/libs/rvl_sdk_homebuttonmenulib_hbmcontroller_3_part2.c  0x801C595C-0x801C59CC. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

void initSound__Q210homebutton10ControllerFv(void *arg0);
s32 isPlayingId__Q210homebutton9RemoteSpkCFli(s32 arg0, s32 arg1, s32 arg2);
s32 isPlayingSoundId__Q210homebutton10ControllerCFi(void *arg0, s32 arg1);
s32 isPlaying__Q210homebutton9RemoteSpkCFl(s32 arg0, s32 arg1);

/* 801C595C size 0x60 likely: position in the library object order, behaviour and call structure */
s32 isPlayingSoundId__Q210homebutton10ControllerCFi(void *arg0, s32 arg1) {
    if (isPlaying__Q210homebutton9RemoteSpkCFl(M2C_FIELD(arg0, s32 *, 0x20), M2C_FIELD(arg0, s32 *, 0)) == 0) {
        return 0;
    }
    return isPlayingId__Q210homebutton9RemoteSpkCFli(M2C_FIELD(arg0, s32 *, 0x20), M2C_FIELD(arg0, s32 *, 0), arg1);
}

/* 801C59BC size 0x10 likely: position in the library object order, behaviour and call structure */
void initSound__Q210homebutton10ControllerFv(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0x42) = 0;
    M2C_FIELD(arg0, s8 *, 0x43) = 0;
}
