/* lib/libs/nw4r_g3d_res_g3d_resmdl_2__8021DA3C.c: Bind__Q34nw4r3g3d6ResMdlFQ34nw4r3g3d7ResFile. Belongs to lib/libs/nw4r_g3d_res_g3d_resmdl_2.c, kept apart because its declarations differ from its neighbours'. */
/* 8021DA3C size 0x10C likely: binds every ResMat to a ResFile */
#include "wb/libs.h"

/* wb-flags: -lang=c++ -inline auto -ipa file -Cpp_exceptions off -fp_contract off -use_lmw_stmw off -DREVOLUTION -DNDEBUG -DNW4R_BIG_ENDIAN -DNW4R_PRODUCT -DRP_PRODUCT -DNW4R_VERSION=20070608 -DBUILD_VERSION=1 -DVERSION_RSPE01_01 -i . -i include/wb/nw4r_layout -i libs/ogws/include -i libs/ogws/include/MSL -i libs/ogws/include/MSL/internal -i libs/ogws/include/nw4r */
#include "wb/ogws_g3d.h"

namespace nw4r {
namespace g3d {

/* Connects every material of the model with its textures and palettes from the given resource file.
 * Returns true only when nothing was missing. */
bool ResMdl::Bind(const ResFile file) {
    u32 i;
    bool success = true;

    u32 numMaterials = ofs_to_obj<ResDic>(ref().toResMatDic).GetNumData();
    for (i = 0; i < numMaterials; i++) {
        ResMat material(ofs_to_obj<ResDic>(ref().toResMatDic)[static_cast<int>(i)]);

        // The call stands first on purpose: every material is bound, even after one has failed.
        success = material.Bind(file) && success;
    }

    return success;
}

} // namespace g3d
} // namespace nw4r
