/* lib/libs/rvl_sdk_homebuttonmenulib_nw4hbm_ut_ut_textwriterbase.c  0x801DDEB8-0x801DDF1C. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

s32 nw4hbm_ut_TextWriterBase_c_GetTabWidth(void *arg0);

/* 801DDEB8 size 0x8 likely: position in the library object order, behaviour and call structure */
s32 nw4hbm_ut_TextWriterBase_c_GetTabWidth(void *arg0) {
    return M2C_FIELD(arg0, s32 *, 0x54);
}

/* 801DDEC0 size 0x5C likely: position in the library object order, behaviour and call structure */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#define WB_R4H_HBM
#include "wb/lib_r4h.h"

using namespace homebutton;

namespace nw4hbm {
namespace ut {
template <typename T>
class TagProcessorBase { /* only a vtable pointer */
public:
    /* 0x0 */ void *vtable;
};
class CharWriter { /* size 0x4C */
public:
    CharWriter();
    /* 0x00 */ u8 unk00[0x4C];
};
template <typename T>
class TextWriterBase : public CharWriter { /* size 0x60 */
public:
    static TagProcessorBase<T> mDefaultTagProcessor[];          /* one object */

    /* 0x4C */ f32 mWidthLimit;
    /* 0x50 */ f32 mCharSpace;
    /* 0x54 */ s32 mTabWidth;
    /* 0x58 */ u32 mDrawFlag;
    /* 0x5C */ TagProcessorBase<T> *mTagProcessor;
};
} // namespace ut
} // namespace nw4hbm
extern "C" {
void __ct__Q36nw4hbm2ut10CharWriterFv(nw4hbm::ut::CharWriter *self);
extern const f32 lbl_80262B18[];                /* 0.0f */
}

/* Constructor of the text writer for wide strings. Start values: no extra space between characters (+0x4C, here
 * called mWidthLimit) and between lines (+0x50, here called mCharSpace), tabs of 4 characters, no drawing flags,
 * and the default tag processor. */
extern "C" nw4hbm::ut::TextWriterBase<wchar_t> *nw4hbm_ut_TextWriterBase_w_ctor(nw4hbm::ut::TextWriterBase<wchar_t> *self) {
    __ct__Q36nw4hbm2ut10CharWriterFv(self);
    self->mWidthLimit = lbl_80262B18[0];
    self->mCharSpace = lbl_80262B18[0];
    self->mTabWidth = 4;
    self->mDrawFlag = 0;
    self->mTagProcessor = nw4hbm::ut::TextWriterBase<wchar_t>::mDefaultTagProcessor;
    return self;
}

#pragma cplusplus reset
#pragma pop
