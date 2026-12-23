/* lib/libs/nw4r_g3d_g3d_scnmdl__8023DBEC.c: __ct__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFPQ34nw4r3g3d6ScnMdlUl. Belongs to lib/libs/nw4r_g3d_g3d_scnmdl.c, kept apart because its declarations differ from its neighbours'. */
/* 8023DBEC size 0x280 likely: vtable 802A4238, per-material copied buffers */
#include "wb/libs.h"

/* wb-flags: -lang=c++ -inline auto -ipa file -Cpp_exceptions off -fp_contract off -use_lmw_stmw off -DREVOLUTION -DNDEBUG -DNW4R_BIG_ENDIAN -DNW4R_PRODUCT -DRP_PRODUCT -DNW4R_VERSION=20070608 -DBUILD_VERSION=1 -DVERSION_RSPE01_01 -i . -i include/wb/nw4r_game -i libs/ogws/include -i libs/ogws/include/MSL -i libs/ogws/include/MSL/internal -i libs/ogws/include/nw4r */
#include "wb/ogws_g3d.h"

/* Based on nw4r/g3d/g3d_scnmdl.cpp of doldecomp/ogws (CC0), changed to what this game does. */

namespace nw4r {
namespace g3d {

/* Gives access to the model's own copy of one material, so that the game can change it without touching the
 * other models of the same file. Parts that were not copied stay empty. */
ScnMdl::CopiedMatAccess::CopiedMatAccess(ScnMdl* scnMdl, u32 id)
    : mTexObj(NULL),
      mTlutObj(NULL),
      mTexSrt(NULL),
      mChan(NULL),
      mGenMode(NULL),
      mMatMisc(NULL),
      mPix(NULL),
      mTevColor(NULL),
      mIndMtxAndScale(NULL),
      mTexCoordGen(NULL),
      mTev(NULL) {

    if (scnMdl != NULL && scnMdl->GetResMdl().GetResMat(id).IsValid()) {
        mpScnMdl = scnMdl;
        mMatID = id;

        /* Only the parts this model has its own copy of can be handed out. */
        DrawResMdlReplacement& replacement = scnMdl->mReplacement;

        if (replacement.texObjDataArray != NULL) {
            mTexObj = ResTexObj(&replacement.texObjDataArray[id]);
        } else {
            mTexObj = ResTexObj(NULL);
        }

        if (replacement.tlutObjDataArray != NULL) {
            mTlutObj = ResTlutObj(&replacement.tlutObjDataArray[id]);
        } else {
            mTlutObj = ResTlutObj(NULL);
        }

        if (replacement.texSrtDataArray != NULL) {
            mTexSrt = ResTexSrt(&replacement.texSrtDataArray[id]);
        } else {
            mTexSrt = ResTexSrt(NULL);
        }

        if (replacement.chanDataArray != NULL) {
            mChan = ResMatChan(&replacement.chanDataArray[id]);
        } else {
            mChan = ResMatChan(NULL);
        }

        if (replacement.genModeDataArray != NULL) {
            mGenMode = ResGenMode(&replacement.genModeDataArray[id]);
        } else {
            mGenMode = ResGenMode(NULL);
        }

        if (replacement.matMiscDataArray != NULL) {
            mMatMisc = ResMatMisc(&replacement.matMiscDataArray[id]);
        } else {
            mMatMisc = ResMatMisc(NULL);
        }

        if (replacement.pixDLArray != NULL) {
            mPix = ResMatPix(&replacement.pixDLArray[id]);
        } else {
            mPix = ResMatPix(NULL);
        }

        if (replacement.tevColorDLArray != NULL) {
            mTevColor = ResMatTevColor(&replacement.tevColorDLArray[id]);
        } else {
            mTevColor = ResMatTevColor(NULL);
        }

        if (replacement.indMtxAndScaleDLArray != NULL) {
            mIndMtxAndScale =
                ResMatIndMtxAndScale(&replacement.indMtxAndScaleDLArray[id]);
        } else {
            mIndMtxAndScale = ResMatIndMtxAndScale(NULL);
        }

        if (replacement.texCoordGenDLArray != NULL) {
            mTexCoordGen =
                ResMatTexCoordGen(&replacement.texCoordGenDLArray[id]);
        } else {
            mTexCoordGen = ResMatTexCoordGen(NULL);
        }

        if (replacement.tevDataArray != NULL) {
            mTev = ResTev(&replacement.tevDataArray[id]);
        } else {
            mTev = ResTev(NULL);
        }

    } else {
        mpScnMdl = NULL;
        mMatID = id;

        mTexObj = ResTexObj(NULL);
        mTlutObj = ResTlutObj(NULL);
        mTexSrt = ResTexSrt(NULL);
        mChan = ResMatChan(NULL);
        mGenMode = ResGenMode(NULL);
        mMatMisc = ResMatMisc(NULL);
        mPix = ResMatPix(NULL);
        mTevColor = ResMatTevColor(NULL);
        mIndMtxAndScale = ResMatIndMtxAndScale(NULL);
        mTexCoordGen = ResMatTexCoordGen(NULL);
        mTev = ResTev(NULL);
    }
}

} // namespace g3d
} // namespace nw4r
