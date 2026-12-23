/* lib/libs/rvl_sdk_homebuttonmenulib_hbmbase_3__801CF4D8.c: onEvent__Q210homebutton22HomeButtonEventHandlerFUlUlPv. Belongs to lib/libs/rvl_sdk_homebuttonmenulib_hbmbase_3.c, kept apart because its declarations differ from its neighbours'. */
/* 801CF4D8 size 0xC0 likely: position in the library object order, behaviour and call structure */
#include "wb/libs.h"

/* wb-flags: -lang=c++ -ipa file -inline auto -fp_contract off -Cpp_exceptions off -use_lmw_stmw off -sdata 0 -sdata2 0 -DNDEBUG=1 -DTARGET_RVL -i src_hand -i libs/ipl/include/global -i libs/ipl/libs/NW4R/include -i libs/ipl/libs/RVL_SDK/include -i libs/ipl/libs/MSL/include */
/* Based on HBMBase.cpp of the CC0 project ogws (libs/ogws/src/homebuttonMiniLib). */
#include "wb/hbm_home_button.h"

namespace homebutton {

/* The window system reports here what a pointer did with a pane. "data" is the remote of that pointer. */
void HomeButtonEventHandler::onEvent(u32 id, u32 event, void *data) {
    gui::PaneManager *manager = static_cast<gui::PaneManager *>(mpManager);
    gui::PaneComponent *component = static_cast<gui::PaneComponent *>(manager->getComponent(id));
    nw4hbm::lyt::Pane *pane = component->getPane();
    HomeButton *menu = mpHomeButton;

    switch (event) {
    case gui::EVENT_POINTER_ENTERS:
        menu->startPointEvent(pane, data);
        break;

    case gui::EVENT_POINTER_LEAVES:
        menu->startLeftEvent(pane);
        break;

    case gui::EVENT_PRESS:
        /* only the A button counts */
        if (static_cast<HBController *>(data)->trig & WPAD_BUTTON_A) {
            menu->startTrigEvent(pane);
        }
        break;
    }
}

} // namespace homebutton
