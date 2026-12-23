/* lib/libs/rvl_sdk_homebuttonmenulib_hbmbase_2__801C7778.c: __dt__Q210homebutton10HomeButtonFv. Belongs to lib/libs/rvl_sdk_homebuttonmenulib_hbmbase_2.c, kept apart because its declarations differ from its neighbours'. */
/* 801C7778 size 0x258 likely: position in the library object order, behaviour and call structure */
#include "wb/libs.h"

/* wb-flags: -lang=c++ -ipa file -inline auto -fp_contract off -Cpp_exceptions off -use_lmw_stmw off -sdata 0 -sdata2 0 -DNDEBUG=1 -DTARGET_RVL -i src_hand -i libs/ipl/include/global -i libs/ipl/libs/NW4R/include -i libs/ipl/libs/RVL_SDK/include -i libs/ipl/libs/MSL/include */
/* Based on HBMBase.cpp of the CC0 project ogws (libs/ogws/src/homebuttonMiniLib). */
#include "wb/hbm_home_button.h"

#define nw4r nw4hbm
#include <nw4r/lyt/arcResourceAccessor.h>
#undef nw4r

using namespace homebutton;

/* the part of the speaker object that matters here: its virtual functions stand behind its data */
struct Speaker {
    /* 0x000 */ u8 data[0x1F0];
    virtual ~Speaker();
};

void HBMFreeMem(void *block);

extern "C" {
void __dt__Q210homebutton10ControllerFv(Controller *controller, short freeMemory);
void __dt__Q36nw4hbm2ut4RectFv(void *drawInfo, short freeMemory);       /* also used for DrawInfo */
void __dl__FPv(void *block);
}

/* The destructor: takes apart everything that create has made. The objects lie in memory of
   HBMAllocMem, so each is first destroyed and then given back.
   It has its symbol name because hbm_home_button.h does not declare it. */
extern "C" HomeButton *__dt__Q210homebutton10HomeButtonFv(HomeButton *menu, short freeMemory) {
    if (menu != NULL) {
        menu->mpResAccessor->~ArcResourceAccessor();
        HBMFreeMem(menu->mpResAccessor);
        menu->mpLayout->~Layout();
        HBMFreeMem(menu->mpLayout);

        if (!menu->mpHBInfo->cursor) {
            for (int i = 0; i < 4; i++) {
                menu->mpCursorLayout[i]->~Layout();
                HBMFreeMem(menu->mpCursorLayout[i]);
            }
        }

        for (int i = 0; i < menu->mAnmNum; i++) {
            menu->mpAnmController[i]->~GroupAnmController();
            HBMFreeMem(menu->mpAnmController[i]);
        }
        for (int i = 0; i < PAIR_COUNT; i++) {
            menu->mpPairGroupAnmController[i]->~GroupAnmController();
            HBMFreeMem(menu->mpPairGroupAnmController[i]);
        }
        for (int i = 0; i < GROUP_ANIMATOR_COUNT; i++) {
            menu->mpGroupAnmController[i]->~GroupAnmController();
            HBMFreeMem(menu->mpGroupAnmController[i]);
        }

        HBMFreeMem(menu->mpHomeButtonEventHandler);
        menu->mpPaneManager->~PaneManager();
        HBMFreeMem(menu->mpPaneManager);

        for (int i = 0; i < 4; i++) {
            __dt__Q210homebutton10ControllerFv(menu->mpController[i], -1);
            HBMFreeMem(menu->mpController[i]);
        }
        ((Speaker *)menu->mpRemoteSpk)->~Speaker();
        HBMFreeMem(menu->mpRemoteSpk);
        menu->mpRemoteSpk = NULL;

        HBMFreeMem(menu->mpLayoutName);
        HBMFreeMem(menu->mpAnmName);

        for (int i = 0; i < 4; i++) {
            OSCancelAlarm(&menu->mAlarm[i]);
            OSCancelAlarm(&menu->mSpeakerAlarm[i]);
        }
        OSCancelAlarm(&menu->mSimpleSyncAlarm);

        __dt__Q36nw4hbm2ut4RectFv(&menu->mDrawInfo, -1);
        if (freeMemory > 0) {
            __dl__FPv(menu);
        }
    }
    return menu;
}
