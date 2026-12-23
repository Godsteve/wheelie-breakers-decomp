/* lib/libs/rvl_sdk_homebuttonmenulib_hbmguimanager__801C3D64.c: update__Q310homebutton3gui9ComponentFiffUlUlUlPv. Belongs to lib/libs/rvl_sdk_homebuttonmenulib_hbmguimanager.c, kept apart because its declarations differ from its neighbours'. */
/* 801C3D64 size 0x208 likely: vtable slot after getters; calls isVisible/contain/onPoint and event handler */
#include "wb/libs.h"

/* wb-flags: -lang=c++ -ipa file -inline auto -fp_contract off -Cpp_exceptions off -use_lmw_stmw off -sdata 0 -sdata2 0 -DNDEBUG=1 -DTARGET_RVL -i src_hand -i libs/ipl/include/global -i libs/ipl/libs/NW4R/include -i libs/ipl/libs/RVL_SDK/include -i libs/ipl/libs/MSL/include */
#include "wb/hbm_gui.h"

namespace homebutton {
namespace gui {

/* Compares one pointer with the area of this component and reports what changed: the pointer came in,
   moved inside, or went out again. Returns true while the pointer is inside. */
bool Component::update(int pointer, f32 x, f32 y, u32 pressed, u32 held, u32 released, void *data) {
    bool inside = false;

    if (isVisible()) {
        if (contain(x, y)) {
            if (isPointed(pointer)) {
                onMove(x, y);
                mpManager->onEvent(getID(), EVENT_POINTER_MOVES, data);
            } else {
                setPointed(pointer, true);
                onPoint();
                mpManager->onEvent(getID(), EVENT_POINTER_ENTERS, data);
            }
            inside = true;
        } else if (isPointed(pointer)) {
            setPointed(pointer, false);
            offPoint();
            mpManager->onEvent(getID(), EVENT_POINTER_LEAVES, data);
        }
    }
    return inside;
}

}
}
