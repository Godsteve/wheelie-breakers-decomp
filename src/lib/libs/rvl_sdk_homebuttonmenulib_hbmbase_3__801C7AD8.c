/* lib/libs/rvl_sdk_homebuttonmenulib_hbmbase_3__801C7AD8.c: create__Q210homebutton10HomeButtonFv. Belongs to lib/libs/rvl_sdk_homebuttonmenulib_hbmbase_3.c, kept apart because its declarations differ from its neighbours'. */
/* 801C7AD8 size 0x860 likely: position in the library object order, behaviour and call structure */
#include "wb/libs.h"

void * homebutton_Controller_ctor(void *arg0, s32 arg1, s32 arg2);
s32 strcmp(u8 *arg0, u8 *arg1);
/* wb-flags: -lang=c++ -ipa file -inline auto -fp_contract off -Cpp_exceptions off -use_lmw_stmw off -sdata 0 -sdata2 0 -DNDEBUG=1 -DTARGET_RVL -i src_hand -i libs/ipl/include/global -i libs/ipl/libs/NW4R/include -i libs/ipl/libs/RVL_SDK/include -i libs/ipl/libs/MSL/include */
/* Based on HBMBase.cpp of the CC0 project ogws (libs/ogws/src/homebuttonMiniLib). */
#define WB_HBM_GUI_CONSTRUCTORS

/* a colour, black; it is the first piece of data of the original file, in front of the tables of hbm_home_button.h */
extern const unsigned char scBlack[4] = {0, 0, 0, 255};

#include "wb/hbm_home_button.h"
#include "wb/hbm_home_data.h"

#define nw4r nw4hbm
#include <nw4r/lyt/arcResourceAccessor.h>
#undef nw4r

#include <new>

extern MEMAllocator *HBMBase_spAllocator;           /* gives the menu its memory */
void *HBMAllocMem(u32 size);

/* the table of the virtual functions of the event handler */
extern "C" u8 homebutton_HomeButtonEventHandler_vtable[];

extern "C" {
void *__ct__Q210homebutton18GroupAnmControllerFv(void *memory);
void *__ct__Q210homebutton9RemoteSpkFPv(void *memory, void *sounds);
homebutton::Controller *homebutton_Controller_ctor(void *memory, int chan, void *speaker);
void init__Q210homebutton15FrameControllerFifff(void *controller, int type, f32 maxFrame, f32 minFrame, f32 delta);

/* the symbol list keeps these under the names of the public library */
void *__ct__Q34nw4r3lyt19ArcResourceAccessorFv(void *memory);
bool Attach__Q34nw4r3lyt19ArcResourceAccessorFPvPCc(nw4hbm::lyt::ArcResourceAccessor *accessor, void *archive,
                                                    const char *directory);
nw4hbm::lyt::Group *FindGroupByName__Q34nw4r3lyt14GroupContainerFPCc(nw4hbm::lyt::GroupContainer *groups,
                                                                    const char *name);

void set_config__Q210homebutton10HomeButtonFv(homebutton::HomeButton *menu);
void set_text__Q210homebutton10HomeButtonFv(homebutton::HomeButton *menu);
}

namespace homebutton {

/* a FrameController that moves the panes of a group */
struct GroupAnimator : public GroupAnmController { /* size 0x28 */
    /* 0x1C */ int unk1C;
    /* 0x20 */ nw4hbm::lyt::Group *mpGroup;
    /* 0x24 */ nw4hbm::lyt::AnimTransform *mpAnimGroup;
};

#define ANIMATOR(controller) ((GroupAnimator *)(controller))
#define ANIMATION_ONCE 0

/* what "new" does with memory that is already there, one function for each class */
static inline nw4hbm::lyt::ArcResourceAccessor *NewResourceAccessor(void *memory) {
    if (memory != NULL) {
        memory = __ct__Q34nw4r3lyt19ArcResourceAccessorFv(memory);
    }
    return (nw4hbm::lyt::ArcResourceAccessor *)memory;
}
static inline GroupAnmController *NewGroupAnimator(void *memory) {
    if (memory != NULL) {
        memory = __ct__Q210homebutton18GroupAnmControllerFv(memory);
    }
    return (GroupAnmController *)memory;
}
static inline HomeButtonEventHandler *NewEventHandler(void *memory, HomeButton *menu) {
    HomeButtonEventHandler *handler = (HomeButtonEventHandler *)memory;

    if (handler != NULL) {
        *(void **)handler = homebutton_HomeButtonEventHandler_vtable;
        handler->mpHomeButton = menu;
    }
    return handler;
}
static inline void *NewSpeaker(void *memory, HomeButton *menu) {
    if (memory != NULL) {
        memory = __ct__Q210homebutton9RemoteSpkFPv(memory, menu->mpHBInfo->spkSeBuf);
    }
    return memory;
}
static inline Controller *NewController(void *memory, int chan, HomeButton *menu) {
    if (memory != NULL) {
        memory = homebutton_Controller_ctor(memory, chan, menu->mpRemoteSpk);
    }
    return (Controller *)memory;
}

/* Gives the three messages their text in the language of the console. A text ends at the next quotation mark. */
static inline void SetMessages(HomeButton *menu) {
    int i;
    int length;

    for (i = 0; i < 3; i++) {
        nw4hbm::lyt::Pane *pane = menu->mpLayout->GetRootPane()->FindPaneByName(scFuncTextPaneName[i], true);
        nw4hbm::lyt::TextBox *textBox = nw4hbm::ut::DynamicCast<nw4hbm::lyt::TextBox *>(pane);

        for (length = 0;; length++) {
            if (menu->mpText[menu->mpHBInfo->region][i][length] == L'"') {
                break;
            }
        }
        textBox->SetString(menu->mpText[menu->mpHBInfo->region][i], 0, length);
    }
}

} // namespace homebutton

using namespace homebutton;

/* Builds the menu from its files: the layouts, all animations, the window system and the objects for the
   remotes. It has its symbol name because hbm_home_button.h does not declare it. */
extern "C" void create__Q210homebutton10HomeButtonFv(HomeButton *menu) {
    int i;
    char fileName[64];
    void *memory;

    menu->mInitFlag = false;
    menu->mForceSttInitProcFlag = false;
    menu->mForceSttFadeInProcFlag = false;

    set_config__Q210homebutton10HomeButtonFv(menu);
    set_text__Q210homebutton10HomeButtonFv(menu);

    /* the archive with the files */
    memory = HBMAllocMem(sizeof(nw4hbm::lyt::ArcResourceAccessor));
    if (memory != NULL) {
        menu->mpResAccessor = NewResourceAccessor(memory);
    }
    Attach__Q34nw4r3lyt19ArcResourceAccessorFPvPCc(menu->mpResAccessor, menu->mpHBInfo->layoutBuf, "arc");

    /* the pointers, unless the game draws its own */
    if (!menu->mpHBInfo->cursor) {
        for (i = 0; i < 4; i++) {
            memory = HBMAllocMem(sizeof(nw4hbm::lyt::Layout));
            if (memory != NULL) {
                menu->mpCursorLayout[i] = new (memory) nw4hbm::lyt::Layout();
            }
            void *file = menu->mpResAccessor->GetResource(0, scCursorLytName[i], NULL);
            menu->mpCursorLayout[i]->Build(file, menu->mpResAccessor);
        }
    }

    memory = HBMAllocMem(sizeof(nw4hbm::lyt::Layout));
    if (memory != NULL) {
        menu->mpLayout = new (memory) nw4hbm::lyt::Layout();
    }
    {
        void *file = menu->mpResAccessor->GetResource(0, menu->mpLayoutName, NULL);
        menu->mpLayout->Build(file, menu->mpResAccessor);
    }

    /* the pane "back_01" is made 1.2 times larger, probably so that no border shows on any television */
    nw4hbm::lyt::Pane *root = menu->mpLayout->GetRootPane();
    for (nw4hbm::lyt::PaneList::Iterator it = root->GetChildList().GetBeginIter(); it != root->GetChildList().GetEndIter(); ++it) {
        if (strcmp(it->GetName(), "back_01") == 0) {
            it->SetScale(nw4hbm::math::VEC2(1.2f, 1.2f));
            break;
        }
    }

    /* Each animation has a file and a pane group. The panes of the group are tied to the animation, and a
       controller counts its frames. */
    for (i = 0; i < menu->mAnmNum; i++) {
        strcpy(fileName, menu->mpAnmName);
        strcat(fileName, scAnimName[scAnmTable[i].anm]);
        void *file = menu->mpResAccessor->GetResource(0, fileName, NULL);

        void *memory = HBMAllocMem(sizeof(GroupAnimator));
        if (memory != NULL) {
            menu->mpAnmController[i] = NewGroupAnimator(memory);
        }
        ANIMATOR(menu->mpAnmController[i])->mpAnimGroup = menu->mpLayout->CreateAnimTransform(file, menu->mpResAccessor);
        ANIMATOR(menu->mpAnmController[i])->mpGroup =
            FindGroupByName__Q34nw4r3lyt14GroupContainerFPCc(menu->mpLayout->GetGroupContainer(), scGrName[scAnmTable[i].pane]);

        nw4hbm::lyt::PaneLinkList &panes = ANIMATOR(menu->mpAnmController[i])->mpGroup->GetPaneList();
        for (nw4hbm::lyt::PaneLinkList::Iterator it = panes.GetBeginIter(); it != panes.GetEndIter(); ++it) {
            it->mTarget->BindAnimation(ANIMATOR(menu->mpAnmController[i])->mpAnimGroup, false);
        }

        init__Q210homebutton15FrameControllerFifff(menu->mpAnmController[i], ANIMATION_ONCE,
                                                   ANIMATOR(menu->mpAnmController[i])->mpAnimGroup->GetFrameSize(), 0.0f,
                                                   menu->mpHBInfo->frameDelta);
    }
    for (i = 0; i < GROUP_ANIMATOR_COUNT; i++) {
        strcpy(fileName, menu->mpAnmName);
        strcat(fileName, scGroupAnimName[scGroupAnmTable[i].anm]);
        void *file = menu->mpResAccessor->GetResource(0, fileName, NULL);

        void *memory = HBMAllocMem(sizeof(GroupAnimator));
        if (memory != NULL) {
            menu->mpGroupAnmController[i] = NewGroupAnimator(memory);
        }
        ANIMATOR(menu->mpGroupAnmController[i])->mpAnimGroup = menu->mpLayout->CreateAnimTransform(file, menu->mpResAccessor);
        ANIMATOR(menu->mpGroupAnmController[i])->mpGroup =
            FindGroupByName__Q34nw4r3lyt14GroupContainerFPCc(menu->mpLayout->GetGroupContainer(), scGroupName[scGroupAnmTable[i].pane]);

        nw4hbm::lyt::PaneLinkList &panes = ANIMATOR(menu->mpGroupAnmController[i])->mpGroup->GetPaneList();
        for (nw4hbm::lyt::PaneLinkList::Iterator it = panes.GetBeginIter(); it != panes.GetEndIter(); ++it) {
            it->mTarget->BindAnimation(ANIMATOR(menu->mpGroupAnmController[i])->mpAnimGroup, false);
        }

        init__Q210homebutton15FrameControllerFifff(menu->mpGroupAnmController[i], ANIMATION_ONCE,
                                                   ANIMATOR(menu->mpGroupAnmController[i])->mpAnimGroup->GetFrameSize(), 0.0f,
                                                   menu->mpHBInfo->frameDelta);
    }
    for (i = 0; i < PAIR_COUNT; i++) {
        strcpy(fileName, menu->mpAnmName);
        strcat(fileName, scPairGroupAnimName[i]);
        void *file = menu->mpResAccessor->GetResource(0, fileName, NULL);

        void *memory = HBMAllocMem(sizeof(GroupAnimator));
        if (memory != NULL) {
            menu->mpPairGroupAnmController[i] = NewGroupAnimator(memory);
        }
        ANIMATOR(menu->mpPairGroupAnmController[i])->mpAnimGroup = menu->mpLayout->CreateAnimTransform(file, menu->mpResAccessor);
        ANIMATOR(menu->mpPairGroupAnmController[i])->mpGroup =
            FindGroupByName__Q34nw4r3lyt14GroupContainerFPCc(menu->mpLayout->GetGroupContainer(), scPairGroupName[i]);

        nw4hbm::lyt::PaneLinkList &panes = ANIMATOR(menu->mpPairGroupAnmController[i])->mpGroup->GetPaneList();
        for (nw4hbm::lyt::PaneLinkList::Iterator it = panes.GetBeginIter(); it != panes.GetEndIter(); ++it) {
            it->mTarget->BindAnimation(ANIMATOR(menu->mpPairGroupAnmController[i])->mpAnimGroup, false);
        }

        init__Q210homebutton15FrameControllerFifff(menu->mpPairGroupAnmController[i], ANIMATION_ONCE,
                                                   ANIMATOR(menu->mpPairGroupAnmController[i])->mpAnimGroup->GetFrameSize(), 0.0f,
                                                   menu->mpHBInfo->frameDelta);
    }

    /* the window system */
    memory = HBMAllocMem(sizeof(HomeButtonEventHandler));
    if (memory != NULL) {
        menu->mpHomeButtonEventHandler = NewEventHandler(memory, menu);
    }
    memory = HBMAllocMem(sizeof(gui::PaneManager) + 4);
    if (memory != NULL) {
        menu->mpPaneManager = 
            new (memory) gui::PaneManager(menu->mpHomeButtonEventHandler, NULL, HBMBase_spAllocator);
    }
    menu->mpPaneManager->createLayoutScene(*menu->mpLayout);

    /* the remotes */
    memory = HBMAllocMem(0x1F8);
    if (memory != NULL) {
        menu->mpRemoteSpk = NewSpeaker(memory, menu);
    }
    for (i = 0; i < 4; i++) {
        memory = HBMAllocMem(0x48);
        if (memory != NULL) {
            menu->mpController[i] = NewController(memory, i, menu);
        }
    }

    /* on a wide screen the panes are made narrower, or they would be stretched */
    menu->mpPaneManager->setDrawInfo(&menu->mDrawInfo);
    nw4hbm::math::VEC2 scale(1.0f / menu->mpHBInfo->adjust.x, 1.0f);
    menu->mDrawInfo.SetLocationAdjustScale(scale);
    menu->mDrawInfo.SetLocationAdjust(menu->mAdjustFlag);

    nw4hbm::math::MTX34 view;
    nw4hbm::math::MTX34Identity(&view);
    menu->mDrawInfo.SetViewMtx(view);

    SetMessages(menu);
}
