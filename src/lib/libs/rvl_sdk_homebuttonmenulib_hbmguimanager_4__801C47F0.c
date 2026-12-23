/* lib/libs/rvl_sdk_homebuttonmenulib_hbmguimanager_4__801C47F0.c: walkInChildren__Q310homebutton3gui11PaneManagerFRQ36nw4hbm2ut30LinkList<Q36nw4hbm3lyt4Pane,4>. Belongs to lib/libs/rvl_sdk_homebuttonmenulib_hbmguimanager_4.c, kept apart because its declarations differ from its neighbours'. */
/* 801C47F0 size 0x290 likely: creates PaneComponent per pane */
#include "wb/libs.h"

void * MEMAllocFromAllocator(s32 (***arg0)(s32));
/* wb-flags: -lang=c++ -ipa file -inline auto -fp_contract off -Cpp_exceptions off -use_lmw_stmw off -sdata 0 -sdata2 0 -DNDEBUG=1 -DTARGET_RVL -i src_hand -i libs/ipl/include/global -i libs/ipl/libs/NW4R/include -i libs/ipl/libs/RVL_SDK/include -i libs/ipl/libs/MSL/include */
#include "wb/hbm_gui.h"

#include <new>

using namespace nw4hbm;

namespace homebutton {
namespace gui {

extern "C" const void *homebutton_gui_Component_vtable[];
extern "C" const void *homebutton_gui_PaneComponent_vtable[];

/* What the constructors of Component and PaneComponent do, written out because the symbol list has
   its own names for the two tables of virtual functions. init() already runs while the object
   still counts as a plain Component. */
static inline PaneComponent *Construct(PaneComponent *self, u32 id) {
    *(const void ***)self = homebutton_gui_Component_vtable;
    self->mbDragging = false;
    self->muDraggingButton = 0;
    self->muID = id;
    self->mbTriggerTarget = false;
    self->mpManager = NULL;
    self->init();
    *(const void ***)self = homebutton_gui_PaneComponent_vtable;
    self->mpPane = NULL;
    return self;
}

/* Gives each pane of the list, and all panes below it, a component. Pictures and windows are the
   visible parts of a button, so only they can be pressed. */
void PaneManager::walkInChildren(PaneList &panes) {
    for (PaneList::Iterator it = panes.GetBeginIter(); it != panes.GetEndIter(); ++it) {
        PaneComponent *component = NULL;
        PaneToComponent *entry = NULL;

        if (mpAllocator != NULL) {
            void *componentMemory = MEMAllocFromAllocator(mpAllocator, sizeof(PaneComponent));
            void *entryMemory = MEMAllocFromAllocator(mpAllocator, sizeof(PaneToComponent));

            component = (PaneComponent *)componentMemory;
            if (component != NULL) {
                component = Construct(component, suIDCounter);
            }
            entry = new (entryMemory) PaneToComponent(&*it, component);
        } else {
            component = (PaneComponent *)operator new(sizeof(PaneComponent));
            if (component != NULL) {
                component = Construct(component, suIDCounter);
            }
            entry = new PaneToComponent(&*it, component);
        }
        nw4r::ut::List_Append(&mPaneToComponent, entry);
        suIDCounter++;

        component->setPane(&*it);
        if (ut::DynamicCast<lyt::Picture *>(&*it) != NULL) {
            component->setTriggerTarget(true);
        }
        if (ut::DynamicCast<lyt::Window *>(&*it) != NULL) {
            component->setTriggerTarget(true);
        }
        addComponent(component);
        walkInChildren(it->GetChildList());
    }
}

}
}
