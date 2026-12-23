/* lib/libs/nw4r_g3d_g3d_anmclr__802258C0.c: GetResult__Q34nw4r3g3d20AnmObjMatClrOverrideFPQ34nw4r3g3d12ClrAnmResultUl. Belongs to lib/libs/nw4r_g3d_g3d_anmclr.c, kept apart because its declarations differ from its neighbours'. */
/* 802258C0 size 0xB0 likely: type string AnmObjMatClrOverride, vtable 802A3B30 slot order */
#include "wb/libs.h"

/* wb-flags: -lang=c++ -inline auto -ipa file -Cpp_exceptions off -fp_contract off -use_lmw_stmw off -DREVOLUTION -DNDEBUG -DNW4R_BIG_ENDIAN -DNW4R_PRODUCT -DRP_PRODUCT -DNW4R_VERSION=20070608 -DBUILD_VERSION=1 -DVERSION_RSPE01_01 -i . -i include/wb/nw4r_layout -i libs/ogws/include -i libs/ogws/include/MSL -i libs/ogws/include/MSL/internal -i libs/ogws/include/nw4r */
#include "wb/ogws_g3d.h"

namespace nw4r {
namespace g3d {

/* Helper from the same source file; the compiler builds it into the function below. */
inline bool AnmObjMatClr::TestExistence(u32 idx) const {
    return !(mpBinding[idx] & (BINDING_UNDEFINED | BINDING_INVALID));
}

/* Returns the colours of a material. The animations of the group override each other: the last one that has
 * colours for this material wins, so the search runs backwards. */
const ClrAnmResult* AnmObjMatClrOverride::GetResult(ClrAnmResult* pResult,
                                                    u32 idx) {
    for (int i = mChildrenArraySize - 1; i >= 0; i--) {
        AnmObjMatClrRes* pChild = mpChildrenArray[i];

        if (pChild == NULL || !pChild->TestExistence(idx)) {
            continue;
        }

        const ClrAnmResult* pChildResult = pChild->GetResult(pResult, idx);

        if (pChildResult->bRgbaExist != 0) {
            return pChildResult;
        }
    }

    // No animation has anything to say about this material.
    pResult->bRgbaExist = 0;
    return pResult;
}

} // namespace g3d
} // namespace nw4r
