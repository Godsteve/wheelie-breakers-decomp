/* lib/libs/rvl_sdk_homebuttonmenulib_hbmguimanager_5__801C4D10.c: contain__Q310homebutton3gui13PaneComponentFff. Belongs to lib/libs/rvl_sdk_homebuttonmenulib_hbmguimanager_5.c, kept apart because its declarations differ from its neighbours'. */
/* 801C4D10 size 0x12C likely: inverse matrix hit test */
#include "wb/libs.h"

/* wb-flags: -lang=c++ -ipa file -inline auto -fp_contract off -Cpp_exceptions off -use_lmw_stmw off -sdata 0 -sdata2 0 -DNDEBUG=1 -DTARGET_RVL -i src_hand -i libs/ipl/include/global -i libs/ipl/libs/NW4R/include -i libs/ipl/libs/RVL_SDK/include -i libs/ipl/libs/MSL/include */
#include "wb/hbm_gui.h"

using namespace nw4hbm;

namespace homebutton {
namespace gui {

/* Tests whether a point of the screen lies on the pane. The pane can be moved, turned and scaled,
   so the point is brought into the pane's own coordinates, where the pane is a simple rectangle. */
bool PaneComponent::contain(f32 x, f32 y) {
    if (mpManager == NULL) {
        return false;
    }
    const lyt::DrawInfo *drawInfo = ((PaneManager *)mpManager)->getDrawInfo();
    if (drawInfo == NULL) {
        return false;
    }

    math::MTX34 screenToPane;
    PSMTXInverse(mpPane->GetGlobalMtx(), screenToPane);

    math::VEC3 point;
    PSMTXMultVec(screenToPane, math::VEC3(x, y, 0.0f), point);

    ut::Rect area = mpPane->GetPaneRect(*drawInfo);
    /* the y axis points up here: bottom is the smaller value */
    if (area.left <= point.x && point.x <= area.right && area.bottom <= point.y && point.y <= area.top) {
        return true;
    }
    return false;
}

}
}
