/* lib/libs/rvl_sdk_homebuttonmenulib_nw4hbm_lyt_lyt_common__801D0984.c: Reserve__Q46nw4hbm3lyt6detail11TexCoordAryFUc. Belongs to lib/libs/rvl_sdk_homebuttonmenulib_nw4hbm_lyt_lyt_common.c, kept apart because its declarations differ from its neighbours'. */
/* 801D0984 size 0x88 likely: position in the library object order, behaviour and call structure */
#include "wb/libs.h"

/* wb-flags: -lang=c++ -inline auto -ipa file -Cpp_exceptions off -fp_contract off -use_lmw_stmw off -sdata 0 -sdata2 0 -i libs/ipl/include/global -i libs/ipl/libs/Runtime/include -i libs/ipl/libs/MSL/include -i libs/ipl/libs/RVL_SDK/include -i libs/ipl/libs/NW4R/include */
/* Based on lyt_common.cpp of the CC0 project wii-ipl (libs/ipl/libs/NW4R/src/lyt). */
#include "wb/nw4hbm_lyt.h"

namespace nw4hbm {
namespace lyt {

/* Gives back the memory for the texture coordinates (801D0934). It is short enough to be built in below. */
inline void detail::TexCoordAry::Free() {
    if (mpData != NULL) {
        Layout::FreeMemory(mpData);
        mpData = NULL;
        mCap = 0;
        mNum = 0;
    }
}

/* Makes room for "num" sets of texture coordinates. The old contents are lost when more memory is needed. */
void detail::TexCoordAry::Reserve(u8 num) {
    if (mCap < num) {
        Free();

        mpData = static_cast<TexCoords*>(Layout::AllocMemory(num * sizeof(TexCoords)));

        if (mpData != NULL) {
            mCap = num;
        }
    }
}

} // namespace lyt
} // namespace nw4hbm
