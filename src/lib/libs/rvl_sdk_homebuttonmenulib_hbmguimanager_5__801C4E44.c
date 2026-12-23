/* lib/libs/rvl_sdk_homebuttonmenulib_hbmguimanager_5__801C4E44.c: draw__Q310homebutton3gui13PaneComponentFv. Belongs to lib/libs/rvl_sdk_homebuttonmenulib_hbmguimanager_5.c, kept apart because its declarations differ from its neighbours'. */
/* 801C4E44 size 0x1A0 likely: outlines pane rectangle */
#include "wb/libs.h"

/* wb-flags: -lang=c++ -ipa file -inline auto -fp_contract off -Cpp_exceptions off -use_lmw_stmw off -sdata 0 -sdata2 0 -DNDEBUG=1 -DTARGET_RVL -i src_hand -i libs/ipl/include/global -i libs/ipl/libs/NW4R/include -i libs/ipl/libs/RVL_SDK/include -i libs/ipl/libs/MSL/include */
#include "wb/hbm_gui.h"

/* contain() stands in front of draw() in the library file. The constants of a file are stored in the order
   in which they are first used, so its 0.0f has to come first here as well. */
#include "801C4D10.c"
using namespace nw4hbm;

namespace homebutton {
namespace gui {

void drawLine_(f32 x0, f32 y0, f32 x1, f32 y1, f32 z, u8 width, GXColor &color);

/* Test aid: draws the outline of the pane, red normally and blue while the first pointer is on it. */
void PaneComponent::draw() {
    const lyt::DrawInfo *drawInfo = ((PaneManager *)mpManager)->getDrawInfo();
    if (drawInfo == NULL) {
        return;
    }

    lyt::Size size = mpPane->GetSize();
    const math::MTX34 &position = mpPane->GetGlobalMtx();
    f32 x = position._03;
    f32 y = position._13;
    GXColor color = {255, 0, 0, 255};

    if (mabPointed[0]) {
        color.r = 0;
        color.b = 255;
    }
    drawLine_(x - size.width / 2.0f, y - size.height / 2.0f, x + size.width / 2.0f, y - size.height / 2.0f, 0.0f, 8, color);
    drawLine_(x + size.width / 2.0f, y - size.height / 2.0f, x + size.width / 2.0f, y + size.height / 2.0f, 0.0f, 8, color);
    drawLine_(x + size.width / 2.0f, y + size.height / 2.0f, x - size.width / 2.0f, y + size.height / 2.0f, 0.0f, 8, color);
    drawLine_(x - size.width / 2.0f, y + size.height / 2.0f, x - size.width / 2.0f, y - size.height / 2.0f, 0.0f, 8, color);
}

}
}
