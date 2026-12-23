/* lib/libs/rvl_sdk_homebuttonmenulib_hbmbase_3__801C8338.c: set_config__Q210homebutton10HomeButtonFv. Belongs to lib/libs/rvl_sdk_homebuttonmenulib_hbmbase_3.c, kept apart because its declarations differ from its neighbours'. */
/* 801C8338 size 0x158 likely: parses comma separated config */
#include "wb/libs.h"

/* wb-flags: -lang=c++ -ipa file -inline auto -fp_contract off -Cpp_exceptions off -use_lmw_stmw off -sdata 0 -sdata2 0 -DNDEBUG=1 -DTARGET_RVL -i src_hand -i libs/ipl/include/global -i libs/ipl/libs/NW4R/include -i libs/ipl/libs/RVL_SDK/include -i libs/ipl/libs/MSL/include */
/* Based on HBMBase.cpp of the CC0 project ogws (libs/ogws/src/homebuttonMiniLib). */
#include "wb/hbm_home_button.h"

#include <cstring>

using namespace homebutton;

void *HBMAllocMem(u32 size);

/* Returns the length of the entry that text starts with; a comma or the end of the text ends it. */
static u32 GetEntryLength(const char *text) {
    int length = 0;

    while (*text != '\0') {
        if (*text == ',') {
            break;
        }
        length++;
        text++;
    }
    return length;
}

/* Reads the settings of the menu, a text of the form "layout,animations,1,0,...": the names of two files, then
   a number for each button that tells whether the menu asks "are you sure" (1) or acts at once (0).
   It has its symbol name because hbm_home_button.h does not declare it. */
extern "C" void set_config__Q210homebutton10HomeButtonFv(HomeButton *menu) {
    int i;
    int button;
    char *text = (char *)menu->mpHBInfo->configBuf;
    char *end = (char *)menu->mpHBInfo->configBuf + menu->mpHBInfo->configBufSize;

    int length = GetEntryLength(text);
    menu->mpLayoutName = (char *)HBMAllocMem(length + 1);
    strncpy(menu->mpLayoutName, text, length);
    menu->mpLayoutName[length] = '\0';
    text += length + 1;

    length = GetEntryLength(text);
    menu->mpAnmName = (char *)HBMAllocMem(length + 1);
    strncpy(menu->mpAnmName, text, length);
    menu->mpAnmName[length] = '\0';
    text += length;

    i = 0;
    button = 0;
    for (; text[i] != '\0' && &text[i] < end; i++) {
        if (text[i] == ',') {
            if (text[i + 1] == '1') {
                menu->mDialogFlag[button] = 1;
            } else {
                menu->mDialogFlag[button] = 0;
            }
            button++;
        }
    }
    menu->mButtonNum = button;
    menu->mAnmNum = button * 3;                     /* each has the animations "in", "push" and "out" */
}
