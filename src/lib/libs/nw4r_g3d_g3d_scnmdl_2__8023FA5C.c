/* lib/libs/nw4r_g3d_g3d_scnmdl_2__8023FA5C.c: CleanMatBuffer__Q34nw4r3g3d6ScnMdlFUlUl. Belongs to lib/libs/nw4r_g3d_g3d_scnmdl_2.c, kept apart because its declarations differ from its neighbours'. */
/* 8023FA5C size 0x34C likely: vtable 802A4238, per-material copied buffers */
#include "wb/libs.h"

/* wb-flags: -lang=c++ -inline auto -ipa file -Cpp_exceptions off -fp_contract off -use_lmw_stmw off -DREVOLUTION -DNDEBUG -DNW4R_BIG_ENDIAN -DNW4R_PRODUCT -DRP_PRODUCT -DNW4R_VERSION=20070608 -DBUILD_VERSION=1 -DVERSION_RSPE01_01 -i . -i include/wb/nw4r_game -i libs/ogws/include -i libs/ogws/include/MSL -i libs/ogws/include/MSL/internal -i libs/ogws/include/nw4r */
#include "wb/ogws_g3d.h"

/* Based on nw4r/g3d/g3d_scnmdl.cpp of doldecomp/ogws (CC0), changed to what this game does. */

namespace nw4r {
namespace g3d {

/* Puts the chosen parts of one material back to what the model file says. This is needed when an animation wrote
 * into the copy in the last frame: a value the animation does not touch any more would otherwise stay behind.
 * option holds the BUFFER_ bits of the parts. */
void ScnMdl::CleanMatBuffer(u32 idx, u32 option) {
    ResMat mat = GetResMdl().GetResMat(idx);

    if ((option & BUFFER_RESTEXOBJ) && mReplacement.texObjDataArray != NULL) {
        mat.GetResTexObj().CopyTo(&mReplacement.texObjDataArray[idx]).EndEdit();
    }

    if ((option & BUFFER_RESTLUTOBJ) && mReplacement.tlutObjDataArray != NULL) {
        mat.GetResTlutObj().CopyTo(&mReplacement.tlutObjDataArray[idx]).EndEdit();
    }

    if ((option & BUFFER_RESTEXSRT) && mReplacement.texSrtDataArray != NULL) {
        mat.GetResTexSrt().CopyTo(&mReplacement.texSrtDataArray[idx]).EndEdit();
    }

    if ((option & BUFFER_RESCHAN) && mReplacement.chanDataArray != NULL) {
        mat.GetResMatChan().CopyTo(&mReplacement.chanDataArray[idx]).EndEdit();
    }

    if ((option & BUFFER_RESGENMODE) && mReplacement.genModeDataArray != NULL) {
        mat.GetResGenMode().CopyTo(&mReplacement.genModeDataArray[idx]).EndEdit();
    }

    if ((option & BUFFER_RESMATMISC) && mReplacement.matMiscDataArray != NULL) {
        mat.GetResMatMisc().CopyTo(&mReplacement.matMiscDataArray[idx]).EndEdit();
    }

    if ((option & BUFFER_RESMATPIX) && mReplacement.pixDLArray != NULL) {
        mat.GetResMatPix().CopyTo(&mReplacement.pixDLArray[idx]).EndEdit();
    }

    if ((option & BUFFER_RESTEVCOLOR) &&
        mReplacement.tevColorDLArray != NULL) {

        mat.GetResMatTevColor()
            .CopyTo(&mReplacement.tevColorDLArray[idx])
            .EndEdit();
    }

    if ((option & BUFFER_RESMATINDMTXSCALE) &&
        mReplacement.indMtxAndScaleDLArray != NULL) {

        mat.GetResMatIndMtxAndScale()
            .CopyTo(&mReplacement.indMtxAndScaleDLArray[idx])
            .EndEdit();
    }

    if ((option & BUFFER_RESMATTEXCOORDGEN) &&
        mReplacement.texCoordGenDLArray != NULL) {

        mat.GetResMatTexCoordGen()
            .CopyTo(&mReplacement.texCoordGenDLArray[idx])
            .EndEdit();
    }

    if ((option & BUFFER_RESTEV) && mReplacement.tevDataArray != NULL) {
        mat.GetResTev().CopyTo(&mReplacement.tevDataArray[idx]).EndEdit();
    }

    mpMatBufferDirtyFlag[idx] = mpMatBufferDirtyFlag[idx] & ~option;
}

} // namespace g3d
} // namespace nw4r
