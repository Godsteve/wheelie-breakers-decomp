/* wb-flags: -lang=c++ -ipa file -inline auto -fp_contract off -Cpp_exceptions off -use_lmw_stmw off -sdata 0 -sdata2 0 -DNDEBUG=1 -DTARGET_RVL -i src_hand -i libs/ipl/include/global -i libs/ipl/libs/NW4R/include -i libs/ipl/libs/RVL_SDK/include -i libs/ipl/libs/MSL/include */
#include "wb/hbm_gui.h"

namespace homebutton {
namespace gui {

/* Makes a component for every pane of the first layout; their numbers start at 0. */
void PaneManager::createLayoutScene(const nw4hbm::lyt::Layout &layout) {
    suIDCounter = 0;
    walkInChildren(layout.GetRootPane()->GetChildList());
}

}
}
