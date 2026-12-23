/* lib/libs/nw4r_g3d_res_g3d_resanmtexpat_2__80221498.c: Bind__Q34nw4r3g3d12ResAnmTexPatFQ34nw4r3g3d7ResFile. Belongs to lib/libs/nw4r_g3d_res_g3d_resanmtexpat_2.c, kept apart because its declarations differ from its neighbours'. */
/* 80221498 size 0x170 likely: called by AnmObjTexPatRes / ResFile_Bind */
#include "wb/libs.h"

/* wb-flags: -lang=c++ -inline auto -ipa file -Cpp_exceptions off -fp_contract off -use_lmw_stmw off -DREVOLUTION -DNDEBUG -DNW4R_BIG_ENDIAN -DNW4R_PRODUCT -DRP_PRODUCT -DNW4R_VERSION=20070608 -DBUILD_VERSION=1 -DVERSION_RSPE01_01 -i . -i include/wb/nw4r_layout -i libs/ogws/include -i libs/ogws/include/MSL -i libs/ogws/include/MSL/internal -i libs/ogws/include/nw4r */
#include "wb/ogws_g3d.h"

namespace nw4r {
namespace g3d {

/* The names lie behind each other, reached through a table of offsets that count from the table's start. */
inline ResName GetResNameFromOffsetArray(s32* pStringArray, int idx) {
    s32 offset = pStringArray[idx];
    return NW4R_G3D_OFS_TO_RESNAME(pStringArray, offset);
}

/* Looks up the textures and palettes that a texture pattern animation switches between, by the names stored
 * in it, and keeps them in the animation's own tables. Returns true when all of them are known. */
bool ResAnmTexPat::Bind(const ResFile file) {
    const ResAnmTexPatInfoData& rInfoData = ref().info;
    int numTexture = rInfoData.numTexture;
    int numPalette = rInfoData.numPalette;

    s32* pTexNameArray = ofs_to_ptr<s32>(ref().toTexNameArray);
    s32* pPlttNameArray = ofs_to_ptr<s32>(ref().toPlttNameArray);

    ResTex* pResTexArray = ofs_to_ptr<ResTex>(ref().toResTexArray);
    ResPltt* pResPlttArray = ofs_to_ptr<ResPltt>(ref().toResPlttArray);

    int numBound = 0;

    for (int i = 0; i < numTexture; i++) {
        // Entries found by an earlier call are kept.
        ResTex tex(pResTexArray[i]);

        if (tex.IsValid()) {
            numBound++;
        } else {
            ResTex found =
                file.GetResTex(GetResNameFromOffsetArray(pTexNameArray, i));

            if (found.IsValid()) {
                pResTexArray[i] = found;
                numBound++;
            }
        }
    }

    for (int i = 0; i < numPalette; i++) {
        ResPltt pltt(pResPlttArray[i]);

        if (pltt.IsValid()) {
            numBound++;
        } else {
            ResPltt found =
                file.GetResPltt(GetResNameFromOffsetArray(pPlttNameArray, i));

            if (found.IsValid()) {
                pResPlttArray[i] = found;
                numBound++;
            }
        }
    }

    return numBound == numTexture + numPalette;
}

} // namespace g3d
} // namespace nw4r
