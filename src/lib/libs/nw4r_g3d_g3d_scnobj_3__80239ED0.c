/* lib/libs/nw4r_g3d_g3d_scnobj_3__80239ED0.c: Insert__Q34nw4r3g3d8ScnGroupFUlPQ34nw4r3g3d6ScnObj. Belongs to lib/libs/nw4r_g3d_g3d_scnobj_3.c, kept apart because its declarations differ from its neighbours'. */
/* 80239ED0 size 0x18C likely: RTTI type string ScnObj / ScnLeaf / ScnGroup, vtable slot */
#include "wb/libs.h"

/* wb-flags: -lang=c++ -inline auto -ipa file -Cpp_exceptions off -fp_contract off -use_lmw_stmw off -DREVOLUTION -DNDEBUG -DNW4R_BIG_ENDIAN -DNW4R_PRODUCT -DRP_PRODUCT -DNW4R_VERSION=20070608 -DBUILD_VERSION=1 -DVERSION_RSPE01_01 -i . -i include/wb/nw4r_game -i libs/ogws/include -i libs/ogws/include/MSL -i libs/ogws/include/MSL/internal -i libs/ogws/include/nw4r */
#include "wb/ogws_g3d.h"

/* Based on nw4r/g3d/g3d_scnobj.cpp of doldecomp/ogws (CC0), changed to what this game does. */

namespace nw4r {
namespace g3d {

/* Puts an object into the group at a given place; the ones behind it move back by one.
   It fails when the place lies behind the end, the group is full, or the object already has a parent. */
bool ScnGroup::Insert(u32 idx, ScnObj* obj) {
    if (idx <= mNumScnObj && mNumScnObj < mSizeScnObj && obj != NULL && obj->GetParent() == NULL) {
        for (u32 i = mNumScnObj; i > idx; i--) {
            mpScnObjArray[i] = mpScnObjArray[i - 1];
        }

        mpScnObjArray[idx] = obj;
        obj->G3dProc(G3DPROC_ATTACH_PARENT, 0, this);

        mNumScnObj++;
        return true;
    }
    return false;
}

} // namespace g3d
} // namespace nw4r
