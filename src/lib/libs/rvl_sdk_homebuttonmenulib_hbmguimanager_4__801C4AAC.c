/* lib/libs/rvl_sdk_homebuttonmenulib_hbmguimanager_4__801C4AAC.c: walkInChildrenDel__Q310homebutton3gui11PaneManagerFRQ36nw4hbm2ut30LinkList<Q36nw4hbm3lyt4Pane,4>. Belongs to lib/libs/rvl_sdk_homebuttonmenulib_hbmguimanager_4.c, kept apart because its declarations differ from its neighbours'. */
/* 801C4AAC size 0x11C guess: position in the library object order, behaviour and call structure */
#include "wb/libs.h"

/* wb-flags: -lang=c++ -ipa file -inline auto -fp_contract off -Cpp_exceptions off -use_lmw_stmw off -sdata 0 -sdata2 0 -DNDEBUG=1 -DTARGET_RVL -i src_hand -i libs/ipl/include/global -i libs/ipl/libs/NW4R/include -i libs/ipl/libs/RVL_SDK/include -i libs/ipl/libs/MSL/include */
#include "wb/hbm_gui.h"

using namespace nw4hbm;

namespace homebutton {
namespace gui {

/* The opposite of walkInChildren: finds the component of each pane of the list and of all panes
   below it, takes it out of both lists and frees it. */
void PaneManager::walkInChildrenDel(PaneList &panes) {
    for (PaneList::Iterator it = panes.GetBeginIter(); it != panes.GetEndIter(); ++it) {
        PaneToComponent *entry = (PaneToComponent *)nw4r::ut::List_GetNext(&mPaneToComponent, NULL);

        while (entry != NULL) {
            if (entry->mpPane == &*it) {
                break;
            }
            entry = (PaneToComponent *)nw4r::ut::List_GetNext(&mPaneToComponent, entry);
        }
        delComponent(entry->mpComponent);
        nw4r::ut::List_Remove(&mPaneToComponent, entry);
        suIDCounter--;

        if (mpAllocator != NULL) {
            MEMFreeToAllocator(mpAllocator, entry->mpComponent);
            MEMFreeToAllocator(mpAllocator, entry);
        } else {
            delete entry->mpComponent;
            delete entry;
        }
        walkInChildrenDel(it->GetChildList());
    }
}

}
}
