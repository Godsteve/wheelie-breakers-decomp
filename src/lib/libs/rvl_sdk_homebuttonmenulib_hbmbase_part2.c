/* lib/libs/rvl_sdk_homebuttonmenulib_hbmbase_part2.c  0x801C739C-0x801C743C. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

void HBMDraw(void);
s32 HBMGetSelectBtnNum(void);
void HBMSetAdjustFlag(s32 arg0);
void HBMStartBlackOut(void);
void draw__Q210homebutton10HomeButtonFv(void *arg0);
s32 getInstance__Q210homebutton10HomeButtonFv(void);
s32 getSelectBtnNum__Q210homebutton10HomeButtonFv(void *arg0);
void setAdjustFlag__Q210homebutton10HomeButtonFi(void *arg0, s32 arg1);
void startBlackOut__Q210homebutton10HomeButtonFv(void *arg0);

/* 801C739C size 0x24 likely: position in the library object order, behaviour and call structure */
void HBMDraw(void) {
    draw__Q210homebutton10HomeButtonFv(getInstance__Q210homebutton10HomeButtonFv());
}

/* 801C73C0 size 0x24 likely: position in the library object order, behaviour and call structure */
s32 HBMGetSelectBtnNum(void) {
    return getSelectBtnNum__Q210homebutton10HomeButtonFv(getInstance__Q210homebutton10HomeButtonFv());
}

/* 801C73E4 size 0x34 likely: position in the library object order, behaviour and call structure */
void HBMSetAdjustFlag(s32 arg0) {
    setAdjustFlag__Q210homebutton10HomeButtonFi(getInstance__Q210homebutton10HomeButtonFv(), arg0);
}

/* 801C7418 size 0x24 likely: position in the library object order, behaviour and call structure */
void HBMStartBlackOut(void) {
    startBlackOut__Q210homebutton10HomeButtonFv(getInstance__Q210homebutton10HomeButtonFv());
}
