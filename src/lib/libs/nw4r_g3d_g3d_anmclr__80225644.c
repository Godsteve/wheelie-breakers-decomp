/* lib/libs/nw4r_g3d_g3d_anmclr__80225644.c: Release__Q34nw4r3g3d16AnmObjMatClrNodeFv. Belongs to lib/libs/nw4r_g3d_g3d_anmclr.c, kept apart because its declarations differ from its neighbours'. */
/* 80225644 size 0xB8 likely: type string AnmObjMatClrNode, vtable 802A3B78 slot order */
#include "wb/libs.h"

/* wb-flags: -lang=c++ -inline auto -ipa file -Cpp_exceptions off -fp_contract off -use_lmw_stmw off -DREVOLUTION -DNDEBUG -DNW4R_BIG_ENDIAN -DNW4R_PRODUCT -DRP_PRODUCT -DNW4R_VERSION=20070608 -DBUILD_VERSION=1 -DVERSION_RSPE01_01 -i . -i include/wb/nw4r_layout -i libs/ogws/include -i libs/ogws/include/MSL -i libs/ogws/include/MSL/internal -i libs/ogws/include/nw4r */
#include "wb/ogws_g3d.h"

namespace nw4r {
namespace g3d {

/* Helper from the same source file; the compiler builds it into the function below. */
inline void AnmObjMatClr::Release() {
    for (int i = 0; i < mNumBinding; i++) {
        mpBinding[i] = BINDING_UNDEFINED;
    }

    SetAnmFlag(FLAG_ANM_BOUND, false);
}

/* Cuts the connection to the model, first for the animations in the group and then for the group itself. */
void AnmObjMatClrNode::Release() {
    for (int i = 0; i < mChildrenArraySize; i++) {
        if (mpChildrenArray[i] != NULL) {
            mpChildrenArray[i]->Release();
        }
    }

    AnmObjMatClr::Release();
}

} // namespace g3d
} // namespace nw4r
