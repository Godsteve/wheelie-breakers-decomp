/* lib/libs/nw4r_g3d_g3d_anmshp_2__8022B6D4.c: Bind__Q34nw4r3g3d12AnmObjShpResFQ34nw4r3g3d6ResMdl. Belongs to lib/libs/nw4r_g3d_g3d_anmshp_2.c, kept apart because its declarations differ from its neighbours'. */
/* 8022B6D4 size 0x1B4 likely: type string AnmObjShpRes, vtable 802A3FA8 slot order */
#include "wb/libs.h"

/* wb-flags: -lang=c++ -inline auto -ipa file -Cpp_exceptions off -fp_contract off -use_lmw_stmw off -DREVOLUTION -DNDEBUG -DNW4R_BIG_ENDIAN -DNW4R_PRODUCT -DRP_PRODUCT -DNW4R_VERSION=20070608 -DBUILD_VERSION=1 -DVERSION_RSPE01_01 -i . -i include/wb/nw4r_game -i libs/ogws/include -i libs/ogws/include/MSL -i libs/ogws/include/MSL/internal -i libs/ogws/include/nw4r */
#include "wb/ogws_g3d.h"

/* Based on nw4r/g3d/g3d_anmshp.cpp of doldecomp/ogws (CC0), changed to what this game does. */

namespace nw4r {
namespace g3d {

/* Connects a shape animation with a model. Everything is found by name:
 *   - the vertex groups the animation changes, so that mpBinding says which entry moves which group
 *   - the vertex groups the animation takes its forms from (positions, normals and colours)
 * Returns false when the model has none of the animated groups. */
bool AnmObjShpRes::Bind(const ResMdl mdl) {
    bool success = false;
    u32 numAnim = mRes.GetShapeAnmNumEntries();

    for (u16 i = 0; i < numAnim; i++) {
        const ResAnmShpAnmData* anim = mRes.GetShapeAnm(i);

        /* The offset points at the characters; the length that belongs to a ResName stands 4 bytes before them. */
        ResName name(ut::AddOffsetToPtr(anim, anim->name - 4));

        ResVtxPos pos = mdl.GetResVtxPos(name);
        if (!pos.IsValid()) {
            continue;
        }

        mpBinding[pos.GetID()] = i;
        success = true;
    }

    int nameNum = mRes.GetNumVtxNames();
    const s32* nameOffsets = mRes.GetVtxNameArray();

    for (int i = 0; i < nameNum; i++) {
        ShpAnmVtxSet& vtxSet = mpVtxSetArray[i];
        s32 offset = nameOffsets[i];
        ResName name = NW4R_G3D_OFS_TO_RESNAME(nameOffsets, offset);

        vtxSet.resVtxPos = mdl.GetResVtxPos(name);
        vtxSet.resVtxNrm = mdl.GetResVtxNrm(name);
        vtxSet.resVtxClr = mdl.GetResVtxClr(name);
    }

    SetAnmFlag(FLAG_ANM_BOUND, true);
    return success;
}

} // namespace g3d
} // namespace nw4r
