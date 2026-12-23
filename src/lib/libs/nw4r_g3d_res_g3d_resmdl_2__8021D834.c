/* lib/libs/nw4r_g3d_res_g3d_resmdl_2__8021D834.c: GetResMat__Q34nw4r3g3d6ResMdlCFQ34nw4r3g3d7ResName. Belongs to lib/libs/nw4r_g3d_res_g3d_resmdl_2.c, kept apart because its declarations differ from its neighbours'. */
/* 8021D834 size 0x50 likely: dictionary offset in ResMdlData (0x10 bytecode, 0x14 node, 0x18 pos, 0x1C nrm, 0x20 clr, 0x24 texcoord, 0x30 mat, 0x38 shp) */
#include "wb/libs.h"

/* wb-flags: -lang=c++ -inline auto -ipa file -Cpp_exceptions off -fp_contract off -use_lmw_stmw off -DREVOLUTION -DNDEBUG -DNW4R_BIG_ENDIAN -DNW4R_PRODUCT -DRP_PRODUCT -DNW4R_VERSION=20070608 -DBUILD_VERSION=1 -DVERSION_RSPE01_01 -i . -i include/wb/nw4r_layout -i libs/ogws/include -i libs/ogws/include/MSL -i libs/ogws/include/MSL/internal -i libs/ogws/include/nw4r */
#include "wb/ogws_g3d.h"

namespace nw4r {
namespace g3d {

/* Finds a material of the model by its name. An empty handle comes back when the model has no such
 * material, or no materials at all. */
ResMat ResMdl::GetResMat(const ResName name) const {
    return ResMat(ofs_to_obj<ResDic>(ref().toResMatDic)[name]);
}

} // namespace g3d
} // namespace nw4r
