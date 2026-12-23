/* wb-flags: -lang=c++ -ipa file -inline auto -fp_contract off -Cpp_exceptions off -use_lmw_stmw off -sdata 0 -sdata2 0 -DNDEBUG=1 -DTARGET_RVL -i src_hand -i libs/ipl/include/global -i libs/ipl/libs/NW4R/include -i libs/ipl/libs/RVL_SDK/include -i libs/ipl/libs/MSL/include */
#include "wb/hbm_gui.h"

namespace homebutton {
namespace gui {

/* Hands the state of one pointer to all components. Areas may overlap; the last one in the list
   that contains the pointer and can be pressed gets the buttons, because it is drawn on top.
   Returns true if the pointer is inside any component. */
bool Manager::update(int pointer, f32 x, f32 y, u32 pressed, u32 held, u32 released, void *data) {
    bool inside = false;
    Component *target = NULL;

    for (u32 i = 0; i < mIDToComponent.count; i++) {
        IDToComponent *entry = (IDToComponent *)nw4r::ut::List_GetNth(&mIDToComponent, i);

        if (entry->mpComponent->update(pointer, x, y, pressed, held, released, data)) {
            if (entry->mpComponent->isTriggerTarger()) {
                target = entry->mpComponent;
            }
            inside = true;
        }
    }

    if (target != NULL) {
        /* the position is passed on without ever being filled in; no component of the menu looks at it */
        if (pressed != 0) {
            Vec position;
            target->onTrig(pressed, position);
            onEvent(target->getID(), EVENT_PRESS, data);
        }
        if (released != 0) {
            Vec position;
            target->onTrig(released, position);
            onEvent(target->getID(), EVENT_RELEASE, data);
        }
    }
    return inside;
}

}
}
