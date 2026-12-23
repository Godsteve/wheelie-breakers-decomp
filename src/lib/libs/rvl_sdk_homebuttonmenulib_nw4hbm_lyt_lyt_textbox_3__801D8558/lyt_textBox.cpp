/* lib/libs/rvl_sdk_homebuttonmenulib_nw4hbm_lyt_lyt_textbox_3__801D8558/lyt_textBox.cpp. Whole file, kept in src_hand/units/lyt_textBox_rect.cpp */
/* wb-unit: 801D8558 801D8558 */
/* wb-flags: -lang=c++ -ipa file -inline auto -fp_contract off -Cpp_exceptions off -use_lmw_stmw off -sdata 0 -sdata2 0 -DNDEBUG=1 -DTARGET_RVL -i libs/ipl/include/global -i libs/ipl/libs/NW4R/include -i libs/ipl/libs/RVL_SDK/include -i libs/ipl/libs/MSL/include */
/* wb-raw wb-name: lyt_textBox.cpp
    the functions are private to their file, and the compiler builds the name of the file into their names */
#include "wb/hbm_text_box.h"

/* The compiler leaves out private functions that nobody uses. In the original file GetTextDrawRect (801D8220) uses it. */
extern void (*const gCalcStringRectImpl)(ut::Rect *, ut::WideTextWriter *, const wchar_t *, int, f32) = CalcStringRectImpl<wchar_t>;
