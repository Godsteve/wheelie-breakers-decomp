/* lib/libs/rvl_sdk_homebuttonmenulib_hbmguimanager_2__801C41E0.c: delComponent__Q310homebutton3gui7ManagerFPQ310homebutton3gui9Component. Belongs to lib/libs/rvl_sdk_homebuttonmenulib_hbmguimanager_2.c, kept apart because its declarations differ from its neighbours'. */
/* 801C41E0 size 0xA0 likely: position in the library object order, behaviour and call structure */
#include "wb/libs.h"

/* wb-flags: -lang=c++ -ipa file -inline auto -fp_contract off -Cpp_exceptions off -use_lmw_stmw off -sdata 0 -sdata2 0 -DNDEBUG=1 -DTARGET_RVL -i src_hand -i libs/ipl/include/global -i libs/ipl/libs/NW4R/include -i libs/ipl/libs/RVL_SDK/include -i libs/ipl/libs/MSL/include */
#include "wb/hbm_gui.h"

namespace homebutton {
namespace gui {

/* Takes a component out of the manager. Only the list entry is freed; the component itself
   belongs to the caller. */
void Manager::delComponent(Component *component) {
    IDToComponent *entry = (IDToComponent *)nw4r::ut::List_GetNext(&mIDToComponent, NULL);

    while (entry != NULL) {
        if (entry->mpComponent == component) {
            break;
        }
        entry = (IDToComponent *)nw4r::ut::List_GetNext(&mIDToComponent, entry);
    }
    nw4r::ut::List_Remove(&mIDToComponent, entry);
    if (mpAllocator != NULL) {
        MEMFreeToAllocator(mpAllocator, entry);
    } else {
        delete entry;
    }
}

}
}
