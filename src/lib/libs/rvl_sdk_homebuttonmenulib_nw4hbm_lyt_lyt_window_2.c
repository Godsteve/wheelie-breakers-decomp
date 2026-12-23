/* lib/libs/rvl_sdk_homebuttonmenulib_nw4hbm_lyt_lyt_window_2.c  0x801D9064-0x801D9640. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"


/* 801D9064 size 0x5DC likely: position in the library object order, behaviour and call structure */
#if 0 /* draft, nearly the same, see docs/PATTERNS.md */
/* wb-flags: -lang=c++ -ipa file -inline auto -fp_contract off -Cpp_exceptions off -use_lmw_stmw off -sdata 0 -sdata2 0 -DNDEBUG=1 -DTARGET_RVL -i libs/ipl/include/global -i libs/ipl/libs/NW4R/include -i libs/ipl/libs/RVL_SDK/include -i libs/ipl/libs/MSL/include */
#include "wb/hbm_lyt.h"

using namespace nw4hbm;
using namespace nw4hbm::lyt;

#include "wb/hbm_window.h"

/* Texture coordinates of the first strip. The same as GetLTTexCoord, but the values of the first
 * corner are read only once. */
static void GetFirstTexCoord(math::VEC2 *coords, const Size &size, const Size &textureSize, u8 flip) {
    TextureFlipInfo &info = GetTextureFlipInfo(flip);
    int ix = info.idx[FLIPINDEX_X];
    int iy = info.idx[FLIPINDEX_Y];
    const math::VEC2 texture(textureSize.width, textureSize.height);
    const u8 left = info.coords[VERTEXCOLOR_LT][ix];
    const u8 top = info.coords[VERTEXCOLOR_LT][iy];

    coords[VERTEXCOLOR_LT][ix] = coords[VERTEXCOLOR_LB][ix] = left;
    coords[VERTEXCOLOR_LT][iy] = coords[VERTEXCOLOR_RT][iy] = top;
    coords[VERTEXCOLOR_RB][ix] = coords[VERTEXCOLOR_RT][ix] =
        left + size.width / ((info.coords[VERTEXCOLOR_RT][ix] - left) * texture[ix]);
    coords[VERTEXCOLOR_RB][iy] = coords[VERTEXCOLOR_LB][iy] =
        top + size.height / ((info.coords[VERTEXCOLOR_LB][iy] - top) * texture[iy]);
}

/* Draws a frame that has only one texture, a picture of the upper left corner. It is
 * mirrored and turned for the other corners and repeated along the sides.
 * Not finished: two registers (r9 and r10) are swapped in the first of the four corners. */
void Window::DrawFrame(const math::VEC2 &corner, const Frame &frame, const WindowFrameSize &frameSize, u8 alpha) {
    /* Set up the material. The corner colours are only used if it needs them. */
    bool useColor = frame.pMaterial->SetupGX(IsModulateVertexColor(NULL, alpha), alpha);
    SetVertexFormat(useColor, 1);

    const Size textureSize = detail::GetTextureSize(frame.pMaterial, GX_TEXMAP0);
    const ut::Color colors[VERTEXCOLOR_MAX];      /* all white */
    detail::TexCoords texCoords[1];
    math::VEC2 position;
    Size size;

    /* One strip: position and size, texture coordinates, rectangle. */
#define GetLTTexCoord GetFirstTexCoord
#define DRAW_STRIP(name, flip)                                                      \
    {                                                                               \
        Get##name##FrameSize(&position, &size, corner, mSize, frameSize);           \
        Get##name##TexCoord(*texCoords, size, textureSize, flip);                   \
        DrawQuad(position, size, 1, texCoords, useColor ? colors : NULL, alpha);    \
    }

    /* LT left top, RT right top, RB right bottom, LB left bottom. The picture is flipped so that its corner points
     * outwards. */
    DRAW_STRIP(LT, TEXTUREFLIP_NONE);
    DRAW_STRIP(RT, TEXTUREFLIP_H);
    DRAW_STRIP(RB, TEXTUREFLIP_180);
    DRAW_STRIP(LB, TEXTUREFLIP_V);
#undef DRAW_STRIP
#undef GetLTTexCoord
}
#endif
