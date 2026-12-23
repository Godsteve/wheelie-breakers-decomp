/* lib/libs/nw4r_g3d_g3d_scnmdl__8023E9F4.c: ScnMdl_G3DPROC_CALC_MAT__Q34nw4r3g3d6ScnMdlFUlPv. Belongs to lib/libs/nw4r_g3d_g3d_scnmdl.c, kept apart because its declarations differ from its neighbours'. */
/* 8023E9F4 size 0x770 likely: applies clr, texpat and texsrt results */
#include "wb/libs.h"

/* wb-flags: -lang=c++ -inline auto -ipa file -Cpp_exceptions off -fp_contract off -use_lmw_stmw off -DREVOLUTION -DNDEBUG -DNW4R_BIG_ENDIAN -DNW4R_PRODUCT -DRP_PRODUCT -DNW4R_VERSION=20070608 -DBUILD_VERSION=1 -DVERSION_RSPE01_01 -i . -i include/wb/nw4r_game -i libs/ogws/include -i libs/ogws/include/MSL -i libs/ogws/include/MSL/internal -i libs/ogws/include/nw4r */
#include "wb/ogws_g3d.h"

/* Based on nw4r/g3d/g3d_scnmdl.cpp of doldecomp/ogws (CC0), changed to what this game does. */

namespace nw4r {
namespace g3d {

/* Applies the material animations to this model for the new frame. The callbacks before and after let the game
 * change the result. */
void ScnMdl::ScnMdl_G3DPROC_CALC_MAT(u32 param, void* info) {
    CheckCallback_CALC_MAT(CALLBACK_TIMING_A, param, info);

    ResMdl mdl = GetResMdl();
    u32 matNum = mdl.GetResMatNumEntries();

    for (u32 i = 0; i < matNum; i++) {
        ResMat mat = mdl.GetResMat(i);

        /* Whatever was changed in the last frame first goes back to its original state. */
        if (IsMatBufferDirty(i, BUFFER_RESTEXOBJ)) {
            CleanMatBuffer(i, BUFFER_RESTEXOBJ);
        }

        if (IsMatBufferDirty(i, BUFFER_RESTLUTOBJ)) {
            CleanMatBuffer(i, BUFFER_RESTLUTOBJ);
        }

        if (IsMatBufferDirty(i, BUFFER_RESMATINDMTXSCALE)) {
            CleanMatBuffer(i, BUFFER_RESMATINDMTXSCALE);
        }

        if (IsMatBufferDirty(i, BUFFER_RESTEXSRT)) {
            CleanMatBuffer(i, BUFFER_RESTEXSRT);
        }

        if (IsMatBufferDirty(i, BUFFER_RESCHAN)) {
            CleanMatBuffer(i, BUFFER_RESCHAN);
        }

        if (IsMatBufferDirty(i, BUFFER_RESTEVCOLOR)) {
            CleanMatBuffer(i, BUFFER_RESTEVCOLOR);
        }

        if (IsMatBufferDirty(i, BUFFER_RESGENMODE)) {
            CleanMatBuffer(i, BUFFER_RESGENMODE);
        }

        if (IsMatBufferDirty(i, BUFFER_RESMATMISC)) {
            CleanMatBuffer(i, BUFFER_RESMATMISC);
        }

        if (IsMatBufferDirty(i, BUFFER_RESMATPIX)) {
            CleanMatBuffer(i, BUFFER_RESMATPIX);
        }

        if (IsMatBufferDirty(i, BUFFER_RESMATTEXCOORDGEN)) {
            CleanMatBuffer(i, BUFFER_RESMATTEXCOORDGEN);
        }

        if (IsMatBufferDirty(i, BUFFER_RESTEV)) {
            CleanMatBuffer(i, BUFFER_RESTEV);
        }

        /* Texture change. The result goes into the model's own copy if there is one, else into the model file. */
        if (GetAnmObjTexPat() != NULL && GetAnmObjTexPat()->TestExistence(i)) {
            TexPatAnmResult work;

            const TexPatAnmResult* result =
                GetAnmObjTexPat()->GetResult(&work, i);

            ResTexObj texObj = mReplacement.texObjDataArray != NULL
                                   ? ResTexObj(&mReplacement.texObjDataArray[i])
                                   : mat.GetResTexObj();

            ResTlutObj tlutObj =
                mReplacement.tlutObjDataArray != NULL
                    ? ResTlutObj(&mReplacement.tlutObjDataArray[i])
                    : mat.GetResTlutObj();

            ApplyTexPatAnmResult(texObj, tlutObj, result);

            texObj.EndEdit();
            tlutObj.EndEdit();

            MatBufferDirty(i, BUFFER_RESTEXOBJ | BUFFER_RESTLUTOBJ);
        }

        /* Texture movement. */
        if (GetAnmObjTexSrt() != NULL && GetAnmObjTexSrt()->TestExistence(i)) {
            TexSrtAnmResult work;

            const TexSrtAnmResult* result =
                GetAnmObjTexSrt()->GetResult(&work, i);

            ResTexSrt srt = mReplacement.texSrtDataArray != NULL
                                ? ResTexSrt(&mReplacement.texSrtDataArray[i])
                                : mat.GetResTexSrt();

            ResMatIndMtxAndScale ind =
                mReplacement.indMtxAndScaleDLArray != NULL
                    ? ResMatIndMtxAndScale(
                          &mReplacement.indMtxAndScaleDLArray[i])
                    : mat.GetResMatIndMtxAndScale();

            ApplyTexSrtAnmResult(srt, ind, result);

            ind.EndEdit();
            srt.EndEdit();

            MatBufferDirty(i, BUFFER_RESTEXSRT | BUFFER_RESMATINDMTXSCALE);
        }

        /* Colours. */
        if (GetAnmObjMatClr() != NULL && GetAnmObjMatClr()->TestExistence(i)) {
            ClrAnmResult work;

            ResMatTevColor tevColor =
                mReplacement.tevColorDLArray != NULL
                    ? ResMatTevColor(&mReplacement.tevColorDLArray[i])
                    : mat.GetResMatTevColor();

            ResMatChan chan = mReplacement.chanDataArray != NULL
                                  ? ResMatChan(&mReplacement.chanDataArray[i])
                                  : mat.GetResMatChan();

            const ClrAnmResult* result =
                GetAnmObjMatClr()->GetResult(&work, i);

            ApplyClrAnmResult(chan, tevColor, result);

            chan.EndEdit();
            tevColor.EndEdit();

            MatBufferDirty(i, BUFFER_RESTEVCOLOR | BUFFER_RESCHAN);
        }
    }

    CheckCallback_CALC_MAT(CALLBACK_TIMING_C, param, info);
}

} // namespace g3d
} // namespace nw4r
