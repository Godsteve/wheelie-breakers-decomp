/* lib/libs/rvl_sdk_homebuttonmenulib_nw4hbm_lyt_lyt_bounding__801D079C.c: DrawSelf__Q36nw4hbm3lyt8BoundingFRCQ36nw4hbm3lyt8DrawInfo. Belongs to lib/libs/rvl_sdk_homebuttonmenulib_nw4hbm_lyt_lyt_bounding.c, kept apart because its declarations differ from its neighbours'. */
/* 801D079C size 0x70 likely: position in the library object order, behaviour and call structure */
#include "wb/libs.h"

/* wb-flags: -lang=c++ -inline auto -ipa file -Cpp_exceptions off -fp_contract off -use_lmw_stmw off -sdata 0 -sdata2 0 -i libs/ipl/include/global -i libs/ipl/libs/Runtime/include -i libs/ipl/libs/MSL/include -i libs/ipl/libs/RVL_SDK/include -i libs/ipl/libs/NW4R/include */
/* Based on lyt_bounding.cpp of the CC0 project wii-ipl (libs/ipl/libs/NW4R/src/lyt). */
#include "wb/nw4hbm_lyt.h"

namespace nw4hbm {
namespace lyt {

/* listed under the name of the public library, whose version of this function is the same */
extern "C" void DrawLine__Q34nw4r3lyt6detailFRCQ34nw4r4math4VEC2RCQ34nw4r3lyt4SizeQ34nw4r2ut5Color(
    const math::VEC2& pos, const Size& size, ut::Color color);

/* A bounding pane only marks an area and is normally invisible. For debugging its outline can be shown. */
void Bounding::DrawSelf(const DrawInfo& drawInfo) {
    if (drawInfo.IsDebugDrawMode()) {
        LoadMtx(drawInfo);

        ut::Color green(0x00FF00FF);
        DrawLine__Q34nw4r3lyt6detailFRCQ34nw4r4math4VEC2RCQ34nw4r3lyt4SizeQ34nw4r2ut5Color(GetVtxPos(), mSize, green);
    }
}

} // namespace lyt
} // namespace nw4hbm
