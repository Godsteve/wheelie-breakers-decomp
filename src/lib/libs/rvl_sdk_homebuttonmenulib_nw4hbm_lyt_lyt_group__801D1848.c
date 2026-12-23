/* lib/libs/rvl_sdk_homebuttonmenulib_nw4hbm_lyt_lyt_group__801D1848.c: __dt__Q36nw4hbm3lyt5GroupFv. Belongs to lib/libs/rvl_sdk_homebuttonmenulib_nw4hbm_lyt_lyt_group.c, kept apart because its declarations differ from its neighbours'. */
/* 801D1848 size 0xA8 likely: position in the library object order, behaviour and call structure */
#include "wb/libs.h"

/* wb-flags: -lang=c++ -inline auto -ipa file -Cpp_exceptions off -fp_contract off -use_lmw_stmw off -sdata 0 -sdata2 0 -i libs/ipl/include/global -i libs/ipl/libs/Runtime/include -i libs/ipl/libs/MSL/include -i libs/ipl/libs/RVL_SDK/include -i libs/ipl/libs/NW4R/include */
/* Based on lyt_group.cpp of the CC0 project wii-ipl (libs/ipl/libs/NW4R/src/lyt). */
#include "wb/nw4hbm_lyt.h"

namespace nw4hbm {
namespace lyt {

/* Frees the links to the panes. The panes themselves belong to the layout. */
Group::~Group() {
    /* the iterator moves on before the link is taken out, because the link holds the next pointer */
    for (PaneLinkList::Iterator it = mPaneLinkList.GetBeginIter(); it != mPaneLinkList.GetEndIter();) {
        PaneLinkList::Iterator current = it++;

        mPaneLinkList.Erase(current);
        Layout::FreeMemory(&*current);
    }
}

} // namespace lyt
} // namespace nw4hbm
