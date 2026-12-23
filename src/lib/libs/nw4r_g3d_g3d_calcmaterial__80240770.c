/* lib/libs/nw4r_g3d_g3d_calcmaterial__80240770.c: CalcMaterialDirectly__Q24nw4r3g3dFQ34nw4r3g3d6ResMdlPQ34nw4r3g3d12AnmObjTexPatPQ34nw4r3g3d12AnmObjTexSrtPQ34nw4r3g3d12AnmObjMatClr. Belongs to lib/libs/nw4r_g3d_g3d_calcmaterial.c, kept apart because its declarations differ from its neighbours'. */
/* 80240770 size 0x410 likely: applies clr, texpat and texsrt animation to resource data */
#include "wb/libs.h"

/* wb-flags: -lang=c++ -inline auto -ipa file -Cpp_exceptions off -fp_contract off -use_lmw_stmw off -DREVOLUTION -DNDEBUG -DNW4R_BIG_ENDIAN -DNW4R_PRODUCT -DRP_PRODUCT -DNW4R_VERSION=20070608 -DBUILD_VERSION=1 -DVERSION_RSPE01_01 -i . -i include/wb/nw4r_game -i libs/ogws/include -i libs/ogws/include/MSL -i libs/ogws/include/MSL/internal -i libs/ogws/include/nw4r */
#include "wb/ogws_g3d.h"

/* Based on nw4r/g3d/g3d_calcmaterial.cpp of doldecomp/ogws (CC0), changed to what this game does. */

namespace nw4r {
namespace g3d {

/* Applies the three material animations (texture change, texture movement, colours) to every material.
 *
 * "Directly" means that the results are written into the model file itself. That saves memory, but all models made
 * from this file then look the same; ScnMdl works on copies instead. EndEdit writes the changed data back to main
 * memory, where the graphics processor can see it. */
void CalcMaterialDirectly(ResMdl mdl, AnmObjTexPat* anmTexPat,
                          AnmObjTexSrt* anmTexSrt, AnmObjMatClr* anmMatClr) {

    u32 i;
    u32 numMatID = mdl.GetResMatNumEntries();

    for (i = 0; i < numMatID; i++) {
        ResMat mat = mdl.GetResMat(i);

        if (anmTexPat != NULL && anmTexPat->TestExistence(i)) {
            TexPatAnmResult work;
            const TexPatAnmResult* result;

            result = anmTexPat->GetResult(&work, i);

            ApplyTexPatAnmResult(mat.GetResTexObj(), mat.GetResTlutObj(),
                                 result);

            mat.GetResTexObj().EndEdit();
            mat.GetResTlutObj().EndEdit();
        }

        if (anmTexSrt != NULL && anmTexSrt->TestExistence(i)) {
            TexSrtAnmResult work;
            const TexSrtAnmResult* result;

            ResTexSrt srt = mat.GetResTexSrt();
            ResMatIndMtxAndScale ind = mat.GetResMatIndMtxAndScale();

            result = anmTexSrt->GetResult(&work, i);

            ApplyTexSrtAnmResult(srt, ind, result);

            ind.EndEdit();
            srt.EndEdit();
        }

        if (anmMatClr != NULL && anmMatClr->TestExistence(i)) {
            ClrAnmResult work;
            const ClrAnmResult* result;

            ResMatTevColor tevColor = mat.GetResMatTevColor();
            ResMatChan chan = mat.GetResMatChan();

            result = anmMatClr->GetResult(&work, i);

            ApplyClrAnmResult(chan, tevColor, result);

            chan.EndEdit();
            tevColor.EndEdit();
        }
    }
}

} // namespace g3d
} // namespace nw4r
