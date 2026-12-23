/* lib/libs/nw4r_g3d_g3d_anmtexsrt_2__80228CF4.c: ApplyTexSrtAnmResult__Q24nw4r3g3dFQ34nw4r3g3d9ResTexSrtPCQ34nw4r3g3d15TexSrtAnmResult. Belongs to lib/libs/nw4r_g3d_g3d_anmtexsrt_2.c, kept apart because its declarations differ from its neighbours'. */
/* 80228CF4 size 0x9C guess: writes ResTexSrt and indirect matrices */
#include "wb/libs.h"

/* wb-flags: -lang=c++ -inline auto -ipa file -Cpp_exceptions off -fp_contract off -use_lmw_stmw off -DREVOLUTION -DNDEBUG -DNW4R_BIG_ENDIAN -DNW4R_PRODUCT -DRP_PRODUCT -DNW4R_VERSION=20070608 -DBUILD_VERSION=1 -DVERSION_RSPE01_01 -i . -i include/wb/nw4r_layout -i libs/ogws/include -i libs/ogws/include/MSL -i libs/ogws/include/MSL/internal -i libs/ogws/include/nw4r */
#include "wb/ogws_g3d.h"

namespace nw4r {
namespace g3d {

/* Copies the animated texture transformations of a material into its data. Only transformations are taken
 * that the material uses and the animation contains. */
void ApplyTexSrtAnmResult(ResTexSrt srt, const TexSrtAnmResult* pResult) {
    ResTexSrtData& r = srt.ref();

    // Four flag bits belong to each transformation, the lowest of them says that it exists.
    u32 usedFlags = r.flag;
    u32 anmFlags = pResult->flags;
    u32 mask = 0x0F;

    for (int i = 0; usedFlags != 0 && anmFlags != 0;
         usedFlags >>= TexSrt::NUM_OF_FLAGS, anmFlags >>= TexSrt::NUM_OF_FLAGS, mask <<= TexSrt::NUM_OF_FLAGS, i++) {

        if (!(usedFlags & 1) || !(anmFlags & 1)) {
            continue;
        }

        r.texMtxMode = pResult->texMtxMode;
        r.texSrt[i] = pResult->srt[i];
        r.flag = (r.flag & ~mask) | (pResult->flags & mask);
    }
}

} // namespace g3d
} // namespace nw4r
