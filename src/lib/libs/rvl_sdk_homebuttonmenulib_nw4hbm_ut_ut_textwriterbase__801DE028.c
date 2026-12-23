/* lib/libs/rvl_sdk_homebuttonmenulib_nw4hbm_ut_ut_textwriterbase__801DE028.c: GetTagProcessor__Q36nw4hbm2ut17TextWriterBase<w>CFv. Belongs to lib/libs/rvl_sdk_homebuttonmenulib_nw4hbm_ut_ut_textwriterbase.c, kept apart because its declarations differ from its neighbours'. */
/* 801DE028 size 0x8 likely: position in the library object order, behaviour and call structure */
#include "wb/libs.h"

/* wb-flags: -lang=c++ -inline auto -ipa file -Cpp_exceptions off -fp_contract off -use_lmw_stmw off -sdata 0 -sdata2 0 */
namespace nw4hbm {
namespace ut {
class CharWriter {
public:
    /* 0x00 */ u8 unk00[0x4C];
};

template <typename T>
class TagProcessorBase;

/* Draws whole strings with a CharWriter. T is the type of one character. */
template <typename T>
class TextWriterBase : public CharWriter {
public:
    TagProcessorBase<T>& GetTagProcessor() const;

    /* 0x4C */ f32 mCharSpace; /* extra gap between two characters */
    /* 0x50 */ f32 mLineSpace; /* extra gap between two lines */
    /* 0x54 */ int mTabWidth;  /* distance of the tab stops in characters */
    /* 0x58 */ u32 mDrawFlag;
    /* 0x5C */ TagProcessorBase<T>* mTagProcessor;
};

/* Returns who handles the control codes in the text. */
template <>
/* Returns the object that handles control codes such as new line and tab. */
TagProcessorBase<wchar_t>& TextWriterBase<wchar_t>::GetTagProcessor() const {
    return *mTagProcessor;
}
} // namespace ut
} // namespace nw4hbm
