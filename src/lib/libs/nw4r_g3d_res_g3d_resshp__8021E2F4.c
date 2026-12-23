/* lib/libs/nw4r_g3d_res_g3d_resshp__8021E2F4.c: GetResVtxFurPos__Q34nw4r3g3d6ResShpCFv. Belongs to lib/libs/nw4r_g3d_res_g3d_resshp.c, kept apart because its declarations differ from its neighbours'. */
/* 8021E2F4 size 0x5C guess: index at +0x62 */
#include "wb/libs.h"

/* wb-flags: -lang=c++ -inline auto -ipa file -Cpp_exceptions off -fp_contract off -use_lmw_stmw off -DREVOLUTION -DNDEBUG -DNW4R_BIG_ENDIAN -DNW4R_PRODUCT -DRP_PRODUCT -DNW4R_VERSION=20070608 -DBUILD_VERSION=1 -DVERSION_RSPE01_01 -i . -i include/wb/nw4r_layout -i libs/ogws/include -i libs/ogws/include/MSL -i libs/ogws/include/MSL/internal -i libs/ogws/include/nw4r */
#include "wb/ogws_g3d.h"

namespace nw4r {
namespace g3d {

/* ResMdl::GetResVtxFurPos(int); the symbol list has it under this name. */
extern "C" ResVtxFurPos nw4r_g3d_ResMdl_GetResVtxFurPos_int(const ResMdl* self, int idx);

/* Returns the vertex positions for the fur of this shape, or an empty handle when the shape has none. */
ResVtxFurPos ResShp::GetResVtxFurPos() const {
    const ResShpData& r = ref();

    if (r.idVtxFurPos != -1) {
        ResMdl model = ofs_to_obj<ResMdl>(r.toResMdlData);
        return nw4r_g3d_ResMdl_GetResVtxFurPos_int(&model, r.idVtxFurPos);
    }

    return ResVtxFurPos(NULL);
}

} // namespace g3d
} // namespace nw4r
