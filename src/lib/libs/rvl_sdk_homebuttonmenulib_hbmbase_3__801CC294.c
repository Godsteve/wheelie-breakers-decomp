/* lib/libs/rvl_sdk_homebuttonmenulib_hbmbase_3__801CC294.c: updateTrigPane__Q210homebutton10HomeButtonFv. Belongs to lib/libs/rvl_sdk_homebuttonmenulib_hbmbase_3.c, kept apart because its declarations differ from its neighbours'. */
/* 801CC294 size 0x2C8 likely: position in the library object order, behaviour and call structure */
#include "wb/libs.h"

/* wb-flags: -lang=c++ -ipa file -inline auto -fp_contract off -Cpp_exceptions off -use_lmw_stmw off -sdata 0 -sdata2 0 -DNDEBUG=1 -DTARGET_RVL -i src_hand -i libs/ipl/include/global -i libs/ipl/libs/NW4R/include -i libs/ipl/libs/RVL_SDK/include -i libs/ipl/libs/MSL/include */
/* Based on HBMBase.cpp of the CC0 project ogws (libs/ogws/src/homebuttonMiniLib). */
#include "wb/hbm_home_button.h"

namespace homebutton {

/* Tells the window system which areas can be pressed in the open window. The settings
 * window as a whole (TOUCH_SETTINGS) stays in use for the main window as well as for the settings. */
void HomeButton::updateTrigPane() {
    int i;

    switch (mSequence) {
    case SEQUENCE_MAIN:
        for (i = 0; i < TOUCH_COUNT; i++) {
            if (i < TOUCH_VOLUME_DOWN || i == TOUCH_SETTINGS) {
                nw4hbm::lyt::Pane *pane = mpLayout->GetRootPane()->FindPaneByName(scFuncTouchPaneName[i], true);
                mpPaneManager->getPaneComponentByPane(pane)->setTriggerTarget(true);
            } else {
                nw4hbm::lyt::Pane *pane = mpLayout->GetRootPane()->FindPaneByName(scFuncTouchPaneName[i], true);
                mpPaneManager->getPaneComponentByPane(pane)->setTriggerTarget(false);
            }
        }
        break;

    case SEQUENCE_SETTINGS:
        for (i = 0; i < TOUCH_COUNT; i++) {
            if ((i > TOUCH_HOME_BAR && i < TOUCH_YES) || i == TOUCH_SETTINGS) {
                nw4hbm::lyt::Pane *pane = mpLayout->GetRootPane()->FindPaneByName(scFuncTouchPaneName[i], true);
                mpPaneManager->getPaneComponentByPane(pane)->setTriggerTarget(true);
            } else {
                nw4hbm::lyt::Pane *pane = mpLayout->GetRootPane()->FindPaneByName(scFuncTouchPaneName[i], true);
                mpPaneManager->getPaneComponentByPane(pane)->setTriggerTarget(false);
            }
        }
        break;

    case SEQUENCE_MESSAGE:
        /* only the buttons "yes" and "no" remain */
        for (i = 0; i < TOUCH_COUNT; i++) {
            if (i < TOUCH_YES || i == TOUCH_SETTINGS) {
                nw4hbm::lyt::Pane *pane = mpLayout->GetRootPane()->FindPaneByName(scFuncTouchPaneName[i], true);
                mpPaneManager->getPaneComponentByPane(pane)->setTriggerTarget(false);
            } else {
                nw4hbm::lyt::Pane *pane = mpLayout->GetRootPane()->FindPaneByName(scFuncTouchPaneName[i], true);
                mpPaneManager->getPaneComponentByPane(pane)->setTriggerTarget(true);
            }
        }
        break;
    }
}

} // namespace homebutton
