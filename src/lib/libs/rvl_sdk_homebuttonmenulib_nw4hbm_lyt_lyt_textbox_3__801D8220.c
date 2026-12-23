/* lib/libs/rvl_sdk_homebuttonmenulib_nw4hbm_lyt_lyt_textbox_3__801D8220.c: GetTextDrawRect__Q36nw4hbm3lyt7TextBoxCFPQ36nw4hbm2ut17TextWriterBase<w>. Belongs to lib/libs/rvl_sdk_homebuttonmenulib_nw4hbm_lyt_lyt_textbox_3.c, kept apart because its declarations differ from its neighbours'. */
/* 801D8220 size 0x338 likely: position in the library object order, behaviour and call structure */
#include "wb/libs.h"

/* wb-flags: -lang=c++ -ipa file -inline auto -fp_contract off -Cpp_exceptions off -use_lmw_stmw off -sdata 0 -sdata2 0 -DNDEBUG=1 -DTARGET_RVL -i src_hand -i libs/ipl/include/global -i libs/ipl/libs/NW4R/include -i libs/ipl/libs/RVL_SDK/include -i libs/ipl/libs/MSL/include */
#include "wb/hbm_lyt.h"
/* All functions of the original file share one table of constants. The destructor stands in front of
 * this function and puts its numbers there first, so it has to be in this file as well. */
#include "801D73B4.c"

using namespace nw4hbm;
using namespace nw4hbm::lyt;

#include "wb/hbm_text_box.h"

/* Returns the rectangle the text covers inside the text box. The writer already knows font, size and spacing. */
const ut::Rect TextBox::GetTextDrawRect(ut::WideTextWriter *writer) const {
    ut::Rect rect;

    writer->SetCursor(0.0f, 0.0f);
    CalcStringRect(&rect, writer, mTextBuf, mTextLen, mSize.width);

    /* move it from the origin to its place, depending on the alignment of the text */
    math::VEC2 corner = Pane::GetVtxPos();
    rect.MoveTo(corner.x + (mSize.width - rect.GetWidth()) * GetTextMagH(),
                corner.y + (mSize.height - rect.GetHeight()) * GetTextMagV());
    return rect;
}
