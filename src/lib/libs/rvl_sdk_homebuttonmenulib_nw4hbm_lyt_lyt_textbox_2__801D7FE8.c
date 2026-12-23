/* lib/libs/rvl_sdk_homebuttonmenulib_nw4hbm_lyt_lyt_textbox_2__801D7FE8.c: AllocStringBuffer__Q36nw4hbm3lyt7TextBoxFUs. Belongs to lib/libs/rvl_sdk_homebuttonmenulib_nw4hbm_lyt_lyt_textbox_2.c, kept apart because its declarations differ from its neighbours'. */
/* 801D7FE8 size 0x7C likely: position in the library object order, behaviour and call structure */
#include "wb/libs.h"

/* wb-flags: -lang=c++ -ipa file -inline auto -fp_contract off -Cpp_exceptions off -use_lmw_stmw off -sdata 0 -sdata2 0 -DNDEBUG=1 -DTARGET_RVL -i libs/ipl/include/global -i libs/ipl/libs/NW4R/include -i libs/ipl/libs/RVL_SDK/include -i libs/ipl/libs/MSL/include */
#include "wb/hbm_lyt.h"

using namespace nw4hbm;
using namespace nw4hbm::lyt;

/* Makes room for a text of the given length. A buffer that is already large enough is kept. */
void TextBox::AllocStringBuffer(u16 length) {
    if (length == 0) {
        return;
    }

    u16 bytes = sizeof(wchar_t) * (length + 1);      /* one more for the end mark */
    if (bytes <= mTextBufBytes) {
        return;
    }

    FreeStringBuffer();

    mTextBuf = static_cast<wchar_t *>(Layout::AllocMemory(bytes));
    if (mTextBuf != NULL) {
        mTextBufBytes = bytes;
    }
}
