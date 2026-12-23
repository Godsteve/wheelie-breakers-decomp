/* wb-flags: -lang=c++ -inline auto -ipa file -Cpp_exceptions off -fp_contract off -use_lmw_stmw off -sdata 0 -sdata2 0 -i libs/ipl/include/global -i libs/ipl/libs/Runtime/include -i libs/ipl/libs/MSL/include -i libs/ipl/libs/RVL_SDK/include -i libs/ipl/libs/NW4R/include */
/* Based on lyt_group.cpp of the CC0 project wii-ipl (libs/ipl/libs/NW4R/src/lyt). */
#include "wb/nw4hbm_lyt.h"

namespace nw4hbm {
namespace lyt {

/* Destroys the groups the library created. Groups made by the user are only taken out of the list. */
GroupContainer::~GroupContainer() {
    /* the iterator moves on before the group is taken out, because the group holds the next pointer */
    for (GroupList::Iterator it = mGroupList.GetBeginIter(); it != mGroupList.GetEndIter();) {
        GroupList::Iterator current = it++;

        mGroupList.Erase(current);

        if (!current->IsUserAllocated()) {
            current->~Group();
            Layout::FreeMemory(&*current);
        }
    }
}

} // namespace lyt
} // namespace nw4hbm
