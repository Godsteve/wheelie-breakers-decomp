/* lib/libs/rvl_sdk_homebuttonmenulib_nw4hbm_lyt_lyt_window_2__801D9D08.c: DrawFrame8__Q36nw4hbm3lyt6WindowFRCQ36nw4hbm4math4VEC2PCQ46nw4hbm3lyt6Window5FrameRCQ36nw4hbm3lyt15WindowFrameSizeUc. Belongs to lib/libs/rvl_sdk_homebuttonmenulib_nw4hbm_lyt_lyt_window_2.c, kept apart because its declarations differ from its neighbours'. */
/* 801D9D08 size 0xD30 likely: position in the library object order, behaviour and call structure */
#include "wb/libs.h"

/* wb-flags: -lang=c++ -ipa file -inline auto -fp_contract off -Cpp_exceptions off -use_lmw_stmw off -sdata 0 -sdata2 0 -DNDEBUG=1 -DTARGET_RVL -i libs/ipl/include/global -i libs/ipl/libs/NW4R/include -i libs/ipl/libs/RVL_SDK/include -i libs/ipl/libs/MSL/include */
#include "wb/hbm_lyt.h"

using namespace nw4hbm;
using namespace nw4hbm::lyt;

#include "wb/hbm_window.h"

/* Draws a frame of eight textures: four corners in their own size and four sides that are repeated
 * between them. The pieces are drawn clockwise, beginning in the upper left corner. */
void Window::DrawFrame8(const math::VEC2 &corner, const Frame *frames, const WindowFrameSize &frameSize, u8 alpha) {
    const ut::Color colors[VERTEXCOLOR_MAX];      /* all white */
    detail::TexCoords texCoords[1];
    Size size;
    bool modulateColor = IsModulateVertexColor(NULL, alpha);

    /* 'start' is the corner of the piece where its texture begins */
#define DRAW_PIECE(start, part, pieceSize, position)                                                           \
    {                                                                                                          \
        bool useColor = frames[part].pMaterial->SetupGX(modulateColor, alpha);                                 \
        size = pieceSize;                                                                                      \
        Get##start##TexCoord(*texCoords, size, detail::GetTextureSize(frames[part].pMaterial, GX_TEXMAP0),     \
                             frames[part].textureFlip);                                                        \
        SetVertexFormat(useColor, 1);                                                                          \
        DrawQuad(position, size, 1, texCoords, useColor ? colors : NULL, alpha);                               \
    }

    /* left top corner, top side, right top corner */
    DRAW_PIECE(LT, WINDOWFRAME_LT, Size(frameSize.l, frameSize.t), corner);
    DRAW_PIECE(LT, WINDOWFRAME_T, Size(mSize.width - frameSize.l - frameSize.r, frameSize.t),
               math::VEC2(corner.x + frameSize.l, corner.y));
    DRAW_PIECE(RT, WINDOWFRAME_RT, Size(frameSize.r, frameSize.t),
               math::VEC2(corner.x + mSize.width - frameSize.r, corner.y));

    /* right side, right bottom corner */
    DRAW_PIECE(RT, WINDOWFRAME_R, Size(frameSize.r, mSize.height - frameSize.t - frameSize.b),
               math::VEC2(corner.x + mSize.width - frameSize.r, corner.y + frameSize.t));
    DRAW_PIECE(RB, WINDOWFRAME_RB, Size(frameSize.r, frameSize.b),
               math::VEC2(corner.x + mSize.width - frameSize.r, corner.y + mSize.height - frameSize.b));

    /* bottom side, left bottom corner, left side */
    DRAW_PIECE(RB, WINDOWFRAME_B, Size(mSize.width - frameSize.l - frameSize.r, frameSize.b),
               math::VEC2(corner.x + frameSize.l, corner.y + mSize.height - frameSize.b));
    DRAW_PIECE(LB, WINDOWFRAME_LB, Size(frameSize.l, frameSize.b),
               math::VEC2(corner.x, corner.y + mSize.height - frameSize.b));
    DRAW_PIECE(LB, WINDOWFRAME_L, Size(frameSize.l, mSize.height - frameSize.t - frameSize.b),
               math::VEC2(corner.x, corner.y + frameSize.t));
#undef DRAW_PIECE
}
