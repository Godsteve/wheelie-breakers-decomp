/* lib/libs/rvl_sdk_homebuttonmenulib_nw4hbm_lyt_lyt_layout__801D1C50.c: __dt__Q36nw4hbm3lyt6LayoutFv. Belongs to lib/libs/rvl_sdk_homebuttonmenulib_nw4hbm_lyt_lyt_layout.c, kept apart because its declarations differ from its neighbours'. */
/* 801D1C50 size 0x128 likely: position in the library object order, behaviour and call structure */
#include "wb/libs.h"

void MEMFreeToAllocator(void **arg0);
/* wb-flags: -lang=c++ -inline auto -ipa file -Cpp_exceptions off -fp_contract off -use_lmw_stmw off -sdata 0 -sdata2 0 -i libs/ipl/include/global -i libs/ipl/libs/Runtime/include -i libs/ipl/libs/MSL/include -i libs/ipl/libs/RVL_SDK/include -i libs/ipl/libs/NW4R/include */
/* Based on lyt_layout.cpp of the CC0 project wii-ipl (libs/ipl/libs/NW4R/src/lyt). */
/* The table of virtual functions has a name of its own in the symbol list. The library's class would ask for the
 * compiler's name, so its declaration is set aside and the class is declared here with the table as a plain member. */
#define Layout LibraryLayout
#include "wb/nw4hbm_lyt.h"
#undef Layout

extern "C" void* nw4hbm_lyt_Layout_vtable[];

namespace nw4hbm {
namespace lyt {

class Layout {
public:
    ~Layout();

    /* Gives a block back to the allocator that all layouts share. */
    static void FreeMemory(void* pMemory) { MEMFreeToAllocator(mspAllocator, pMemory); }
    static MEMAllocator* mspAllocator;

    /* 0x00 */ void** mpVirtualTable;
    /* 0x04 */ AnimTransformList mAnimTransList;
    /* 0x10 */ Pane* mpRootPane;
    /* 0x14 */ GroupContainer* mpGroupContainer;
    /* 0x18 */ Size mLayoutSize;
    /* 0x20 */ u8 mOriginType;
};

/* Destroys everything that belongs to the layout: groups, panes and animations.
 * The memory came from the allocator of the library, so destroying and freeing are separate steps. */
Layout::~Layout() {
    mpVirtualTable = nw4hbm_lyt_Layout_vtable;

    if (mpGroupContainer != NULL) {
        mpGroupContainer->~GroupContainer();
        FreeMemory(mpGroupContainer);
    }

    /* the root pane destroys its children itself */
    if (mpRootPane != NULL && !mpRootPane->IsUserAllocated()) {
        mpRootPane->~Pane();
        FreeMemory(mpRootPane);
    }

    /* the iterator moves on before the animation is taken out, because the animation holds the next pointer */
    for (AnimTransformList::Iterator it = mAnimTransList.GetBeginIter(); it != mAnimTransList.GetEndIter();) {
        AnimTransformList::Iterator current = it++;

        mAnimTransList.Erase(current);
        current->~AnimTransform();
        FreeMemory(&*current);
    }
}

} // namespace lyt
} // namespace nw4hbm
