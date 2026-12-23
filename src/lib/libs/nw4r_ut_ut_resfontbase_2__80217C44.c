/* lib/libs/nw4r_ut_ut_resfontbase_2__80217C44.c: FindGlyphIndex__Q44nw4r2ut6detail11ResFontBaseCFPCQ34nw4r2ut11FontCodeMapUs. Belongs to lib/libs/nw4r_ut_ut_resfontbase_2.c, kept apart because its declarations differ from its neighbours'. */
/* 80217C44 size 0xD4 likely: vtable 802A370C, same slot order as the nw4hbm copy */
#include "wb/libs.h"

/* wb-flags: -lang=c++ -inline auto -ipa file -Cpp_exceptions off -fp_contract off -use_lmw_stmw off -DREVOLUTION -DNDEBUG -DNW4R_BIG_ENDIAN -DNW4R_PRODUCT -DRP_PRODUCT -DNW4R_VERSION=20070608 -DBUILD_VERSION=1 -DVERSION_RSPE01_01 -i . -i include/wb/nw4r_layout -i libs/ogws/include -i libs/ogws/include/MSL -i libs/ogws/include/MSL/internal -i libs/ogws/include/nw4r */
#include "wb/ogws_g3d.h"

namespace nw4r {
namespace ut {
namespace detail {

/* Looks up the place of a character in the font's glyph sheets with one table of the font. There are three
 * kinds of table: characters in a row without gaps, a plain list, and a sorted list of pairs.
 * GLYPH_INDEX_NOT_FOUND means that the font has no picture for the character. */
u16 ResFontBase::FindGlyphIndex(const FontCodeMap* pMap, u16 ch) const {
    u16 index = GLYPH_INDEX_NOT_FOUND;

    switch (pMap->mappingMethod) {
    case FONT_MAPMETHOD_DIRECT: {
        index = pMap->mapInfo[0] + (ch - pMap->ccodeBegin);
        break;
    }

    case FONT_MAPMETHOD_TABLE: {
        index = pMap->mapInfo[ch - pMap->ccodeBegin];
        break;
    }

    case FONT_MAPMETHOD_SCAN: {
        struct CMapScanEntry {
            u16 ccode; // at 0x0
            u16 index; // at 0x2
        };
        struct CMapInfoScan {
            u16 num;                 // at 0x0
            CMapScanEntry entries[]; // at 0x2
        };

        const CMapInfoScan* pInfo =
            reinterpret_cast<const CMapInfoScan*>(pMap->mapInfo);

        const CMapScanEntry* pStart = pInfo->entries;
        const CMapScanEntry* pEnd = &pInfo->entries[pInfo->num - 1];

        // Binary search; the pairs are sorted by character code.
        while (pStart <= pEnd) {
            const CMapScanEntry* pMiddle = pStart + (pEnd - pStart) / 2;

            if (pMiddle->ccode < ch) {
                pStart = pMiddle + 1;
            } else if (ch < pMiddle->ccode) {
                pEnd = pMiddle - 1;
            } else {
                return pMiddle->index;
            }
        }

        break;
    }
    }

    return index;
}

} // namespace detail
} // namespace ut
} // namespace nw4r
