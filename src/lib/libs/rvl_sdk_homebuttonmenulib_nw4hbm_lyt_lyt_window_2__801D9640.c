/* lib/libs/rvl_sdk_homebuttonmenulib_nw4hbm_lyt_lyt_window_2__801D9640.c: DrawFrame4__Q36nw4hbm3lyt6WindowFRCQ36nw4hbm4math4VEC2PCQ46nw4hbm3lyt6Window5FrameRCQ36nw4hbm3lyt15WindowFrameSizeUc. Belongs to lib/libs/rvl_sdk_homebuttonmenulib_nw4hbm_lyt_lyt_window_2.c, kept apart because its declarations differ from its neighbours'. */
/* 801D9640 size 0x6C8 likely: position in the library object order, behaviour and call structure */
#include "wb/libs.h"

/* wb-flags: -lang=c++ -ipa file -inline auto -fp_contract off -Cpp_exceptions off -use_lmw_stmw off -sdata 0 -sdata2 0 -DNDEBUG=1 -DTARGET_RVL -i libs/ipl/include/global -i libs/ipl/libs/NW4R/include -i libs/ipl/libs/RVL_SDK/include -i libs/ipl/libs/MSL/include */
#include "wb/hbm_lyt.h"

using namespace nw4hbm;
using namespace nw4hbm::lyt;

#include "wb/hbm_window.h"

/* Draws a frame of four corner textures. Each one is repeated along the side that starts in its corner. */
void Window::DrawFrame4(const math::VEC2 &corner, const Frame *frames, const WindowFrameSize &frameSize, u8 alpha) {
    const ut::Color colors[VERTEXCOLOR_MAX];      /* all white */
    detail::TexCoords texCoords[1];
    math::VEC2 position;
    Size size;
    bool modulateColor = IsModulateVertexColor(NULL, alpha);

#define DRAW_STRIP(name, part)                                                                                 \
    {                                                                                                          \
        bool useColor = frames[part].pMaterial->SetupGX(modulateColor, alpha);                                 \
        Get##name##FrameSize(&position, &size, corner, mSize, frameSize);                                      \
        Get##name##TexCoord(*texCoords, size, detail::GetTextureSize(frames[part].pMaterial, GX_TEXMAP0),      \
                            frames[part].textureFlip);                                                         \
        SetVertexFormat(useColor, 1);                                                                          \
        DrawQuad(position, size, 1, texCoords, useColor ? colors : NULL, alpha);                               \
    }

    DRAW_STRIP(LT, WINDOWFRAME_LT);
    DRAW_STRIP(RT, WINDOWFRAME_RT);
    DRAW_STRIP(RB, WINDOWFRAME_RB);
    DRAW_STRIP(LB, WINDOWFRAME_LB);
#undef DRAW_STRIP
}
