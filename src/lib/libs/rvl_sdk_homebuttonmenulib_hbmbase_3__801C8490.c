/* lib/libs/rvl_sdk_homebuttonmenulib_hbmbase_3__801C8490.c: set_text__Q210homebutton10HomeButtonFv. Belongs to lib/libs/rvl_sdk_homebuttonmenulib_hbmbase_3.c, kept apart because its declarations differ from its neighbours'. */
/* 801C8490 size 0x84 likely: parses quoted UTF-16 messages */
#include "wb/libs.h"

/* wb-flags: -lang=c++ -ipa file -inline auto -fp_contract off -Cpp_exceptions off -use_lmw_stmw off -sdata 0 -sdata2 0 -DNDEBUG=1 -DTARGET_RVL -i src_hand -i libs/ipl/include/global -i libs/ipl/libs/NW4R/include -i libs/ipl/libs/RVL_SDK/include -i libs/ipl/libs/MSL/include */
/* Based on HBMBase.cpp of the CC0 project ogws (libs/ogws/src/homebuttonMiniLib). */
#include "wb/hbm_home_button.h"

using namespace homebutton;

#define LANGUAGE_COUNT 10

/* Finds the texts of the menu. The file is a table: one line for each text, and in it the text in ten
   languages, each in quotation marks. Only the places are noted; the texts stay where they are.
   It has its symbol name because hbm_home_button.h does not declare it. */
extern "C" void set_text__Q210homebutton10HomeButtonFv(HomeButton *menu) {
    int i = 0;
    int language = 0;
    int line = 0;
    int insideText = 0;
    wchar_t *text = (wchar_t *)menu->mpHBInfo->msgBuf;

    for (; text[i] != L'\0'; i++) {
        if (text[i] == L'"') {
            if (!insideText) {
                insideText = 1;
                menu->mpText[language][line] = &text[i + 1];
                language++;
                if (language == LANGUAGE_COUNT) {
                    language = 0;
                    line++;
                }
            } else {
                insideText = 0;
            }
        }
    }
}
