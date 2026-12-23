/* lib/libs/nw4r_g3d_res_g3d_resmat_4__8021FDB8.c: Bind__Q34nw4r3g3d6ResMatFQ34nw4r3g3d7ResFile. Belongs to lib/libs/nw4r_g3d_res_g3d_resmat_4.c, kept apart because its declarations differ from its neighbours'. */
/* 8021FDB8 size 0xC8 likely: sub-resource size, DC / copy / BP register pattern */
#include "wb/libs.h"

/* wb-flags: -lang=c++ -inline auto -ipa file -Cpp_exceptions off -fp_contract off -use_lmw_stmw off -DREVOLUTION -DNDEBUG -DNW4R_BIG_ENDIAN -DNW4R_PRODUCT -DRP_PRODUCT -DNW4R_VERSION=20070608 -DBUILD_VERSION=1 -DVERSION_RSPE01_01 -i . -i include/wb/nw4r_layout -i libs/ogws/include -i libs/ogws/include/MSL -i libs/ogws/include/MSL/internal -i libs/ogws/include/nw4r */
#include "wb/ogws_g3d.h"

namespace nw4r {
namespace g3d {

/* Connects the material with the textures and palettes in the given resource file. Each entry of the
 * material's list names one texture and the hardware slot it goes to.
 * Returns true when every entry was found. */
bool ResMat::Bind(const ResFile file) {
    u32 i;
    u32 bindNum = 0;

    u32 texPlttInfoNum = GetNumResTexPlttInfo();
    for (i = 0; i < texPlttInfoNum; i++) {
        if (GetResTexPlttInfo(i).Bind(file, GetResTexObj(), GetResTlutObj())) {
            bindNum++;
        }
    }

    return bindNum == texPlttInfoNum;
}

} // namespace g3d
} // namespace nw4r
