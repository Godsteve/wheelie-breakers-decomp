/* wb-flags: -lang=c++ -ipa file -inline auto -fp_contract off -Cpp_exceptions off -use_lmw_stmw off -sdata 0 -sdata2 0 -DNDEBUG=1 -DTARGET_RVL -i libs/ipl/include/global -i libs/ipl/libs/NW4R/include -i libs/ipl/libs/RVL_SDK/include -i libs/ipl/libs/MSL/include */
#include "wb/hbm_lyt.h"

using namespace nw4hbm;
using namespace nw4hbm::lyt;

/* Removes and frees all child panes, then detaches the animations and frees the material.
 * Objects that the user of the library allocated himself are only taken out of the list. */
Pane::~Pane() {
    PaneList::Iterator next = mChildList.GetBeginIter();
    while (next != mChildList.GetEndIter()) {
        /* step on first: the child is about to disappear */
        PaneList::Iterator child = next++;
        mChildList.Erase(child);

        if (!child->IsUserAllocated()) {
            child->~Pane();
            Layout::FreeMemory(&*child);
        }
    }

    UnbindAnimationSelf(NULL);

    if (mpMaterial != NULL && !mpMaterial->IsUserAllocated()) {
        mpMaterial->~Material();
        Layout::FreeMemory(mpMaterial);
    }
}
