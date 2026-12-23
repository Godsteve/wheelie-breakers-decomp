/* lib/libs/rvl_sdk_homebuttonmenulib_hbmguimanager_4__801C4A94.c: delLayoutScene__Q310homebutton3gui11PaneManagerFRCQ36nw4hbm3lyt6Layout. Belongs to lib/libs/rvl_sdk_homebuttonmenulib_hbmguimanager_4.c, kept apart because its declarations differ from its neighbours'. */
/* 801C4A94 size 0x18 guess: position in the library object order, behaviour and call structure */
#include "wb/libs.h"

/* wb-flags: -lang=c++ -ipa file -inline auto -fp_contract off -Cpp_exceptions off -use_lmw_stmw off -sdata 0 -sdata2 0 -DNDEBUG=1 -DTARGET_RVL -i src_hand -i libs/ipl/include/global -i libs/ipl/libs/NW4R/include -i libs/ipl/libs/RVL_SDK/include -i libs/ipl/libs/MSL/include */
#include "wb/hbm_gui.h"

namespace homebutton {
namespace gui {

/* Removes the components of a layout that was added before. */
void PaneManager::delLayoutScene(const nw4hbm::lyt::Layout &layout) {
    walkInChildrenDel(layout.GetRootPane()->GetChildList());
}

}
}
