/* lib/libs/rvl_sdk_homebuttonmenulib_nw4hbm_lyt_lyt_common__801D0A0C.c: SetSize__Q46nw4hbm3lyt6detail11TexCoordAryFUc. Belongs to lib/libs/rvl_sdk_homebuttonmenulib_nw4hbm_lyt_lyt_common.c, kept apart because its declarations differ from its neighbours'. */
/* 801D0A0C size 0xF8 likely: position in the library object order, behaviour and call structure */
#include "wb/libs.h"

/* wb-flags: -lang=c++ -inline auto -ipa file -Cpp_exceptions off -fp_contract off -use_lmw_stmw off -sdata 0 -sdata2 0 -i libs/ipl/include/global -i libs/ipl/libs/Runtime/include -i libs/ipl/libs/MSL/include -i libs/ipl/libs/RVL_SDK/include -i libs/ipl/libs/NW4R/include */
/* Based on lyt_common.cpp of the CC0 project wii-ipl (libs/ipl/libs/NW4R/src/lyt). */
#include "wb/nw4hbm_lyt.h"

namespace nw4hbm {
namespace lyt {

/* Sets the number of texture coordinate sets in use. New sets show the whole texture once. */
void detail::TexCoordAry::SetSize(u8 num) {
    if (mpData == NULL) {
        return;
    }

    if (num > mCap) {
        return;
    }

    /* left top, right top, left bottom, right bottom */
    static TexCoords wholeTexture = {math::VEC2(0.0f, 0.0f), math::VEC2(1.0f, 0.0f), math::VEC2(0.0f, 1.0f), math::VEC2(1.0f, 1.0f)};

    for (int set = mNum; set < num; set++) {
        for (int corner = 0; corner < VERTEXCOLOR_MAX; corner++) {
            mpData[set][corner] = wholeTexture[corner];
        }
    }

    mNum = num;
}

} // namespace lyt
} // namespace nw4hbm
