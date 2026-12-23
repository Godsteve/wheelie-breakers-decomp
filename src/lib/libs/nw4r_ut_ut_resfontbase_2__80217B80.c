/* lib/libs/nw4r_ut_ut_resfontbase_2__80217B80.c: HasGlyph__Q44nw4r2ut6detail11ResFontBaseCFUs. Belongs to lib/libs/nw4r_ut_ut_resfontbase_2.c, kept apart because its declarations differ from its neighbours'. */
/* 80217B80 size 0xB8 likely: vtable 802A370C, same slot order as the nw4hbm copy */
#include "wb/libs.h"

/* wb-flags: -lang=c++ -inline auto -ipa file -Cpp_exceptions off -fp_contract off -use_lmw_stmw off -DREVOLUTION -DNDEBUG -DNW4R_BIG_ENDIAN -DNW4R_PRODUCT -DRP_PRODUCT -DNW4R_VERSION=20070608 -DBUILD_VERSION=1 -DVERSION_RSPE01_01 -i . -i include/wb/nw4r_layout -i libs/ogws/include -i libs/ogws/include/MSL -i libs/ogws/include/MSL/internal -i libs/ogws/include/nw4r */
#include "wb/ogws_g3d.h"

namespace nw4r {
namespace ut {
namespace detail {

/* Finds the place of a character in the glyph sheets. The tables of the font are searched one after the
 * other; the result is remembered for the next call with the same character. */
inline u16 ResFontBase::FindGlyphIndex(u16 ch) const {
    if (ch == mLastCharCode) {
        return mLastGlyphIndex;
    }

    mLastCharCode = ch;

    for (const FontCodeMap* pMap = mFontInfo->pMap; pMap != NULL; pMap = pMap->pNext) {
        if (pMap->ccodeBegin <= ch && ch <= pMap->ccodeEnd) {
            mLastGlyphIndex = FindGlyphIndex(pMap, ch);
            return mLastGlyphIndex;
        }
    }

    mLastGlyphIndex = GLYPH_INDEX_NOT_FOUND;
    return mLastGlyphIndex;
}

/* Tells whether the font has a picture of its own for a character, not just the replacement picture. */
bool ResFontBase::HasGlyph(u16 ch) const {
    return FindGlyphIndex(ch) != GLYPH_INDEX_NOT_FOUND;
}

} // namespace detail
} // namespace ut
} // namespace nw4r
