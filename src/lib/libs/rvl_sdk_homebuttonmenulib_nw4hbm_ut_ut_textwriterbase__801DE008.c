/* lib/libs/rvl_sdk_homebuttonmenulib_nw4hbm_ut_ut_textwriterbase__801DE008.c: SetCharSpace__Q36nw4hbm2ut17TextWriterBase<w>Ff. Belongs to lib/libs/rvl_sdk_homebuttonmenulib_nw4hbm_ut_ut_textwriterbase.c, kept apart because its declarations differ from its neighbours'. */
/* 801DE008 size 0x8 likely: position in the library object order, behaviour and call structure */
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
    void SetCharSpace(f32 charSpace);

    /* 0x4C */ f32 mCharSpace; /* extra gap between two characters */
    /* 0x50 */ f32 mLineSpace; /* extra gap between two lines */
    /* 0x54 */ int mTabWidth;  /* distance of the tab stops in characters */
    /* 0x58 */ u32 mDrawFlag;
    /* 0x5C */ TagProcessorBase<T>* mTagProcessor;
};

/* Sets the extra gap between two characters. */
template <>
/* Sets the extra space between characters. */
void TextWriterBase<wchar_t>::SetCharSpace(f32 charSpace) {
    mCharSpace = charSpace;
}
} // namespace ut
} // namespace nw4hbm
