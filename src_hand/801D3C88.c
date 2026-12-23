/* wb-flags: -lang=c++ -ipa file -inline auto -fp_contract off -Cpp_exceptions off -use_lmw_stmw off -sdata 0 -sdata2 0 -DNDEBUG=1 -DTARGET_RVL -i libs/ipl/include/global -i libs/ipl/libs/NW4R/include -i libs/ipl/libs/RVL_SDK/include -i libs/ipl/libs/MSL/include */
#include "wb/hbm_lyt.h"

using namespace nw4hbm;
using namespace nw4hbm::lyt;

/* Detaches all animations and frees the memory with the drawing settings. */
Material::~Material() {
    UnbindAllAnimation();

    if (mpGXMem != NULL) {
        Layout::FreeMemory(mpGXMem);
        mpGXMem = NULL;
    }
}
