/* wb-flags: -lang=c++ -ipa file -inline auto -fp_contract off -Cpp_exceptions off -use_lmw_stmw off -sdata 0 -sdata2 0 -DNDEBUG=1 -DTARGET_RVL -i src_hand -i libs/ipl/include/global -i libs/ipl/libs/NW4R/include -i libs/ipl/libs/RVL_SDK/include -i libs/ipl/libs/MSL/include */
#include "wb/hbm_gui.h"

namespace homebutton {
namespace gui {

/* Adds the panes of another layout; the numbers of the components go on where they stopped. */
void PaneManager::addLayoutScene(const nw4hbm::lyt::Layout &layout) {
    walkInChildren(layout.GetRootPane()->GetChildList());
}

}
}
