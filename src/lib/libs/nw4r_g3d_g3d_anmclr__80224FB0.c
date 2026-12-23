/* lib/libs/nw4r_g3d_g3d_anmclr__80224FB0.c: TestExistence__Q34nw4r3g3d12AnmObjMatClrCFUl. Belongs to lib/libs/nw4r_g3d_g3d_anmclr.c, kept apart because its declarations differ from its neighbours'. */
/* 80224FB0 size 0x1C likely: first function of the object, tests the binding table entry at +0x14 */
#include "wb/libs.h"

/* wb-flags: -lang=c++ -inline auto -ipa file -Cpp_exceptions off -fp_contract off -use_lmw_stmw off -DREVOLUTION -DNDEBUG -DNW4R_BIG_ENDIAN -DNW4R_PRODUCT -DRP_PRODUCT -DNW4R_VERSION=20070608 -DBUILD_VERSION=1 -DVERSION_RSPE01_01 -i . -i include/wb/nw4r_layout -i libs/ogws/include -i libs/ogws/include/MSL -i libs/ogws/include/MSL/internal -i libs/ogws/include/nw4r */
#include "wb/ogws_g3d.h"

namespace nw4r {
namespace g3d {

/* Tells whether this animation has something for the material with the given index. */
bool AnmObjMatClr::TestExistence(u32 idx) const {
    return !(mpBinding[idx] & (BINDING_UNDEFINED | BINDING_INVALID));
}

} // namespace g3d
} // namespace nw4r
