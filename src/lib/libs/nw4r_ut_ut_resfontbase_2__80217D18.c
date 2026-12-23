/* lib/libs/nw4r_ut_ut_resfontbase_2__80217D18.c: GetGlyphFromIndex__Q44nw4r2ut6detail11ResFontBaseCFPQ34nw4r2ut5GlyphUs. Belongs to lib/libs/nw4r_ut_ut_resfontbase_2.c, kept apart because its declarations differ from its neighbours'. */
/* 80217D18 size 0x108 likely: vtable 802A370C, same slot order as the nw4hbm copy */
#include "wb/libs.h"

/* wb-flags: -lang=c++ -inline auto -ipa file -Cpp_exceptions off -fp_contract off -use_lmw_stmw off -DREVOLUTION -DNDEBUG -DNW4R_BIG_ENDIAN -DNW4R_PRODUCT -DRP_PRODUCT -DNW4R_VERSION=20070608 -DBUILD_VERSION=1 -DVERSION_RSPE01_01 -i . -i include/wb/nw4r_layout -i libs/ogws/include -i libs/ogws/include/MSL -i libs/ogws/include/MSL/internal -i libs/ogws/include/nw4r */
#include "wb/ogws_g3d.h"

namespace nw4r {
namespace ut {
namespace detail {

/* Helper from the same source file; the compiler builds it into the function below. */
inline const CharWidths& ResFontBase::GetCharWidthsFromIndex(const FontWidth* pWidth,
                                                      u16 index) const {
    return pWidth->widthTable[index - pWidth->indexBegin];
}

/* Helper from the same source file; the compiler builds it into the function below. */
inline const CharWidths& ResFontBase::GetCharWidthsFromIndex(u16 index) const {
    for (const FontWidth* pIt = mFontInfo->pWidth; pIt != NULL;
         pIt = pIt->pNext) {

        if (pIt->indexBegin <= index && index <= pIt->indexEnd) {
            return GetCharWidthsFromIndex(pIt, index);
        }
    }

    return mFontInfo->defaultWidth;
}

/* Fills in where a glyph is found: its texture sheet, its position there in pixels, and its size. */
void ResFontBase::GetGlyphFromIndex(Glyph* pGlyph, u16 index) const {
    const FontTextureGlyph* pTexGlyph = mFontInfo->pGlyph;

    u32 cellsInASheet = pTexGlyph->sheetRow * pTexGlyph->sheetLine;

    u32 glyphCell = index % cellsInASheet;
    u32 glyphSheet = index / cellsInASheet;

    u32 unitX = glyphCell % pTexGlyph->sheetRow;
    u32 unitY = glyphCell / pTexGlyph->sheetRow;

    // Each cell has a border of one pixel on its left and upper side.
    u32 pixelX = unitX * (pTexGlyph->cellWidth + 1);
    u32 pixelY = unitY * (pTexGlyph->cellHeight + 1);

    pGlyph->pTexture =
        pTexGlyph->sheetImage + (glyphSheet * pTexGlyph->sheetSize);

    pGlyph->widths = GetCharWidthsFromIndex(index);
    pGlyph->height = pTexGlyph->cellHeight;

    pGlyph->texFormat = static_cast<GXTexFmt>(pTexGlyph->sheetFormat);

    pGlyph->texWidth = pTexGlyph->sheetWidth;
    pGlyph->texHeight = pTexGlyph->sheetHeight;

    pGlyph->cellX = pixelX + 1;
    pGlyph->cellY = pixelY + 1;
}

} // namespace detail
} // namespace ut
} // namespace nw4r
