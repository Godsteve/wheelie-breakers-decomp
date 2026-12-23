/* lib/libs/nw4r_g3d_g3d_anmclr__802256FC.c: G3dProc__Q34nw4r3g3d16AnmObjMatClrNodeFUlUlPv. Belongs to lib/libs/nw4r_g3d_g3d_anmclr.c, kept apart because its declarations differ from its neighbours'. */
/* 802256FC size 0x90 likely: type string AnmObjMatClrNode, vtable 802A3B78 slot order */
#include "wb/libs.h"

/* wb-flags: -lang=c++ -inline auto -ipa file -Cpp_exceptions off -fp_contract off -use_lmw_stmw off -DREVOLUTION -DNDEBUG -DNW4R_BIG_ENDIAN -DNW4R_PRODUCT -DRP_PRODUCT -DNW4R_VERSION=20070608 -DBUILD_VERSION=1 -DVERSION_RSPE01_01 -i . -i include/wb/nw4r_layout -i libs/ogws/include -i libs/ogws/include/MSL -i libs/ogws/include/MSL/internal -i libs/ogws/include/nw4r */
#include "wb/ogws_g3d.h"

namespace nw4r {
namespace g3d {

/* Handles the messages that scene objects send each other: a child that goes away is taken out of the
 * list, and the parent of this object is set or forgotten. */
void AnmObjMatClrNode::G3dProc(u32 task, u32 param, void* pInfo) {
#pragma unused(param)

    switch (task) {
    case G3DPROC_CHILD_DETACHED: {
        for (int i = 0; i < mChildrenArraySize; i++) {
            if (mpChildrenArray[i] == pInfo) {
                Detach(i);
                return;
            }
        }

        break;
    }

    case G3DPROC_DETACH_PARENT: {
        SetParent(NULL);
        break;
    }

    case G3DPROC_ATTACH_PARENT: {
        SetParent(static_cast<G3dObj*>(pInfo));
        break;
    }
    }
}

} // namespace g3d
} // namespace nw4r
