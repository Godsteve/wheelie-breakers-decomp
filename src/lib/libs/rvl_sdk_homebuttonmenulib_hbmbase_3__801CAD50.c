/* lib/libs/rvl_sdk_homebuttonmenulib_hbmbase_3__801CAD50.c: draw__Q210homebutton10HomeButtonFv. Belongs to lib/libs/rvl_sdk_homebuttonmenulib_hbmbase_3.c, kept apart because its declarations differ from its neighbours'. */
/* 801CAD50 size 0x158 likely: position in the library object order, behaviour and call structure */
#include "wb/libs.h"

/* wb-flags: -lang=c++ -ipa file -inline auto -fp_contract off -Cpp_exceptions off -use_lmw_stmw off -sdata 0 -sdata2 0 -DNDEBUG=1 -DTARGET_RVL -i src_hand -i libs/ipl/include/global -i libs/ipl/libs/NW4R/include -i libs/ipl/libs/RVL_SDK/include -i libs/ipl/libs/MSL/include */
/* Based on HBMBase.cpp of the CC0 project ogws (libs/ogws/src/homebuttonMiniLib). */
#include "wb/hbm_home_button.h"

namespace homebutton {

/* Fills a rectangle with one colour. */
static inline void drawPlate(f32 left, f32 top, f32 right, f32 bottom, GXColor colour) {
    GXSetTevColor(GX_TEVREG0, colour);

    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition2f32(left, top);
    GXPosition2f32(left, bottom);
    GXPosition2f32(right, bottom);
    GXPosition2f32(right, top);
    GXEnd();
}

/* Covers the screen, the more the further the fade has gone. The area is larger than any screen. */
inline void BlackFader::draw() {
    u8 alpha = frame_ * 255 / maxFrame_;

    initgx();

    /* all four parts of the colour at once, as one word; without a chosen colour it is black */
    u32 colour;
    if (flag) {
        GXColor chosen = {red_, green_, blue_, alpha};
        colour = *(u32 *)&chosen;
    } else {
        GXColor black = {0, 0, 0, 0};
        black.a = alpha;
        colour = *(u32 *)&black;
    }
    drawPlate(-1000.0f, -1000.0f, 1000.0f, 1000.0f, *(GXColor *)&colour);
}

/* Draws the menu, the pointers on top of it and the fade over everything. */
void HomeButton::draw() {
    initgx();

    mpLayout->Draw(mDrawInfo);

    /* backwards, so that the pointer of the first player lies on top */
    if (!mpHBInfo->cursor) {
        for (int i = 3; i >= 0; i--) {
            mpCursorLayout[i]->Draw(mDrawInfo);
        }
    }

    mFader.draw();
}

} // namespace homebutton
