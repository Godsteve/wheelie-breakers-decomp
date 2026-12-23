/* Placing the pieces of a window frame, for the Home Button menu's layout library.
 *
 * The frame of a window is drawn as strips around the content. Each strip starts in one corner and runs
 * along one side:
 *
 *      LT ------> RT        LT: along the top       RT: down the right side
 *      ^           |        RB: along the bottom    LB: up the left side
 *      |           v
 *      LB <------ RB
 *
 * For every corner there is one function for position and size and one for the texture coordinates.
 * The texture is not stretched but repeated, beginning in the corner the strip is named after. */
#ifndef WB_HBM_WINDOW_H
#define WB_HBM_WINDOW_H

#include "wb/hbm_lyt.h"

/* These library functions are listed under their nw4r names; here they get their short names back. */
#define IsModulateVertexColor IsModulateVertexColor__Q34nw4r3lyt6detailFPQ34nw4r2ut5ColorUc
#define SetVertexFormat SetVertexFormat__Q34nw4r3lyt6detailFbUc
#define DrawQuad DrawQuad__Q34nw4r3lyt6detailFRCQ34nw4r4math4VEC2RCQ34nw4r3lyt4SizeUcPA4_CQ34nw4r4math4VEC2PCQ34nw4r2ut5ColorUc
extern "C" {
bool IsModulateVertexColor(nw4hbm::ut::Color *colors, u8 alpha);
void SetVertexFormat(bool useColor, u8 texCoordCount);
void DrawQuad(const nw4hbm::math::VEC2 &position, const nw4hbm::lyt::Size &size, u8 texCoordCount,
              const nw4hbm::lyt::detail::TexCoords *texCoords, const nw4hbm::ut::Color *colors, u8 alpha);
}

namespace {
using namespace nw4hbm;
using namespace nw4hbm::lyt;

/* how a texture is turned or mirrored */
struct TextureFlipInfo {
    /* 0x0 */ u8 coords[VERTEXCOLOR_MAX][FLIPINDEX_MAX];      /* u and v in each corner of the pane */
    /* 0x8 */ u8 idx[FLIPINDEX_MAX];                          /* which of u and v runs across, which down */
};

TextureFlipInfo &GetTextureFlipInfo(u8 flip) {
    /* corners in the order left top, right top, left bottom, right bottom */
    static TextureFlipInfo infos[] = {
        {{{0, 0}, {1, 0}, {0, 1}, {1, 1}}, {0, 1}},      /* as it is */
        {{{1, 0}, {0, 0}, {1, 1}, {0, 1}}, {0, 1}},      /* left and right exchanged */
        {{{0, 1}, {1, 1}, {0, 0}, {1, 0}}, {0, 1}},      /* top and bottom exchanged */
        {{{0, 1}, {0, 0}, {1, 1}, {1, 0}}, {1, 0}},      /* turned by 90 degrees */
        {{{1, 1}, {0, 1}, {1, 0}, {0, 0}}, {0, 1}},      /* turned by 180 degrees */
        {{{1, 0}, {1, 1}, {0, 0}, {0, 1}}, {1, 0}},      /* turned by 270 degrees */
    };
    return infos[flip];
}

/* Texture coordinates of a strip. 'corner' is where the texture begins, 'across' its neighbour to the
 * side and 'down' its neighbour above or below, 'opposite' the last one. The far coordinates are
 * the size of the strip counted in textures; the difference of the table values gives the direction. */
#define FRAME_TEX_COORDS(corner, across, down, opposite)                                              \
    TextureFlipInfo &info = GetTextureFlipInfo(flip);                                                 \
    int ix = info.idx[FLIPINDEX_X];                                                                   \
    int iy = info.idx[FLIPINDEX_Y];                                                                   \
    const math::VEC2 texture(textureSize.width, textureSize.height);                                  \
                                                                                                      \
    coords[corner][ix] = coords[down][ix] = info.coords[corner][ix];                                  \
    coords[corner][iy] = coords[across][iy] = info.coords[corner][iy];                                \
    coords[opposite][ix] = coords[across][ix] = info.coords[corner][ix] +                             \
        size.width / ((info.coords[across][ix] - info.coords[corner][ix]) * texture[ix]);             \
    coords[opposite][iy] = coords[down][iy] = info.coords[corner][iy] +                               \
        size.height / ((info.coords[down][iy] - info.coords[corner][iy]) * texture[iy]);

void GetLTTexCoord(math::VEC2 *coords, const Size &size, const Size &textureSize, u8 flip) {
    FRAME_TEX_COORDS(VERTEXCOLOR_LT, VERTEXCOLOR_RT, VERTEXCOLOR_LB, VERTEXCOLOR_RB)
}
void GetRTTexCoord(math::VEC2 *coords, const Size &size, const Size &textureSize, u8 flip) {
    FRAME_TEX_COORDS(VERTEXCOLOR_RT, VERTEXCOLOR_LT, VERTEXCOLOR_RB, VERTEXCOLOR_LB)
}
void GetLBTexCoord(math::VEC2 *coords, const Size &size, const Size &textureSize, u8 flip) {
    FRAME_TEX_COORDS(VERTEXCOLOR_LB, VERTEXCOLOR_RB, VERTEXCOLOR_LT, VERTEXCOLOR_RT)
}
void GetRBTexCoord(math::VEC2 *coords, const Size &size, const Size &textureSize, u8 flip) {
    FRAME_TEX_COORDS(VERTEXCOLOR_RB, VERTEXCOLOR_LB, VERTEXCOLOR_RT, VERTEXCOLOR_LT)
}

/* Position and size of a strip. Each one ends where the next one begins, so no corner is drawn twice. */
void GetLTFrameSize(math::VEC2 *position, Size *size, const math::VEC2 &corner, const Size &window, const WindowFrameSize &frame) {
    *position = corner;
    size->width = window.width - frame.r;
    size->height = frame.t;
}
void GetRTFrameSize(math::VEC2 *position, Size *size, const math::VEC2 &corner, const Size &window, const WindowFrameSize &frame) {
    *position = math::VEC2(corner.x + window.width - frame.r, corner.y);
    size->width = frame.r;
    size->height = window.height - frame.b;
}
void GetLBFrameSize(math::VEC2 *position, Size *size, const math::VEC2 &corner, const Size &window, const WindowFrameSize &frame) {
    *position = math::VEC2(corner.x, corner.y + frame.t);
    size->width = frame.l;
    size->height = window.height - frame.t;
}
void GetRBFrameSize(math::VEC2 *position, Size *size, const math::VEC2 &corner, const Size &window, const WindowFrameSize &frame) {
    *position = math::VEC2(corner.x + frame.l, corner.y + window.height - frame.b);
    size->width = window.width - frame.l;
    size->height = frame.b;
}
}

#endif
