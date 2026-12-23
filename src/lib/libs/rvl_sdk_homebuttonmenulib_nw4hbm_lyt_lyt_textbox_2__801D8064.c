/* lib/libs/rvl_sdk_homebuttonmenulib_nw4hbm_lyt_lyt_textbox_2__801D8064.c: FreeStringBuffer__Q36nw4hbm3lyt7TextBoxFv. Belongs to lib/libs/rvl_sdk_homebuttonmenulib_nw4hbm_lyt_lyt_textbox_2.c, kept apart because its declarations differ from its neighbours'. */
/* 801D8064 size 0x4C likely: position in the library object order, behaviour and call structure */
#include "wb/libs.h"

/* wb-flags: -lang=c++ -ipa file -inline auto -fp_contract off -Cpp_exceptions off -use_lmw_stmw off -sdata 0 -sdata2 0 -DNDEBUG=1 -DTARGET_RVL -i libs/ipl/include/global -i libs/ipl/libs/NW4R/include -i libs/ipl/libs/RVL_SDK/include -i libs/ipl/libs/MSL/include */
#include "wb/hbm_lyt.h"

using namespace nw4hbm;
using namespace nw4hbm::lyt;

/* Gives the text buffer back. */
void TextBox::FreeStringBuffer() {
    if (mTextBuf != NULL) {
        Layout::FreeMemory(mTextBuf);
        mTextBuf = NULL;
        mTextBufBytes = 0;
    }
}
