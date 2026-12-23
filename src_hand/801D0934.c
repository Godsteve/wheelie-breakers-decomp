/* wb-flags: -lang=c++ -inline auto -ipa file -Cpp_exceptions off -fp_contract off -use_lmw_stmw off -sdata 0 -sdata2 0 -i libs/ipl/include/global -i libs/ipl/libs/Runtime/include -i libs/ipl/libs/MSL/include -i libs/ipl/libs/RVL_SDK/include -i libs/ipl/libs/NW4R/include */
/* Based on lyt_common.cpp of the CC0 project wii-ipl (libs/ipl/libs/NW4R/src/lyt). */
#include "wb/nw4hbm_lyt.h"

namespace nw4hbm {
namespace lyt {

/* Gives back the memory for the texture coordinates. Safe to call when there is none. */
void detail::TexCoordAry::Free() {
    if (mpData != NULL) {
        Layout::FreeMemory(mpData);
        mpData = NULL;
        mCap = 0;
        mNum = 0;
    }
}

} // namespace lyt
} // namespace nw4hbm
