/* lib/libs/rvl_sdk_homebuttonmenulib_hbmbase_2.c  0x801C7490-0x801C74B8. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

void HBMDeleteSound(void);
void HBMUpdateSound(void);
void ShutdownAxSound__10homebuttonFv(void);
s32 getInstance__Q210homebutton10HomeButtonFv(void);
void update_sound__Q210homebutton10HomeButtonFv(void *arg0);

/* 801C7490 size 0x4 likely: calls ShutdownAxSound__10homebuttonFv */
void HBMDeleteSound(void) {
    ShutdownAxSound__10homebuttonFv();
}

/* 801C7494 size 0x24 likely: position in the library object order, behaviour and call structure */
void HBMUpdateSound(void) {
    update_sound__Q210homebutton10HomeButtonFv(getInstance__Q210homebutton10HomeButtonFv());
}
