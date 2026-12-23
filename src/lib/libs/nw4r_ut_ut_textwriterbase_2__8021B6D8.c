/* lib/libs/nw4r_ut_ut_textwriterbase_2__8021B6D8.c: GetLineHeight__Q34nw4r2ut17TextWriterBase<w>CFv. Belongs to lib/libs/nw4r_ut_ut_textwriterbase_2.c, kept apart because its declarations differ from its neighbours'. */
/* 8021B6D8 size 0x7C likely: same body, called by the wchar tag processor */
#include "wb/libs.h"

/* wb-flags: -lang=c++ -inline auto -ipa file -Cpp_exceptions off -fp_contract off -use_lmw_stmw off -DREVOLUTION -DNDEBUG -DNW4R_BIG_ENDIAN -DNW4R_PRODUCT -DRP_PRODUCT -DNW4R_VERSION=20070608 -DBUILD_VERSION=1 -DVERSION_RSPE01_01 -i . -i include/wb/nw4r_layout -i libs/ogws/include -i libs/ogws/include/MSL -i libs/ogws/include/MSL/internal -i libs/ogws/include/nw4r */
#include "wb/ogws_g3d.h"

namespace nw4r {
namespace ut {

/* Height of one line of text: the font's line distance at the current scale plus the extra space set by the
 * user. */
template <typename T> f32 TextWriterBase<T>::GetLineHeight() const {
    const Font* pFont = GetFont();
    int lf = pFont != NULL ? pFont->GetLineFeed() : 0;
    return mLineSpace + GetScaleV() * lf;
}

// This program uses the version for wide characters.
template f32 TextWriterBase<wchar_t>::GetLineHeight() const;

} // namespace ut
} // namespace nw4r
