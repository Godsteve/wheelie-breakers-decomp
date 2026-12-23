/* wb-flags: -lang=c++ -inline auto -ipa file -Cpp_exceptions off -fp_contract off -use_lmw_stmw off -DREVOLUTION -DNDEBUG -DNW4R_BIG_ENDIAN -DNW4R_PRODUCT -DRP_PRODUCT -DNW4R_VERSION=20070608 -DBUILD_VERSION=1 -DVERSION_RSPE01_01 -i . -i include/wb/nw4r_layout -i libs/ogws/include -i libs/ogws/include/MSL -i libs/ogws/include/MSL/internal -i libs/ogws/include/nw4r */
#include "wb/ogws_g3d.h"

namespace nw4r {
namespace g3d {

/* Height of one layer of fur between the skin (0) and the tips (1). Fur is drawn as many thin shells around the
 * model; they lie at even distances, or closer together towards the tips. */
f32 ResMatFur::GetLyrRate(u32 layer) const {
    if (IsValid()) {
        u32 numLayer = ref().numLayer;

        switch (ref().layerRateType) {
        case ResMatFurData::LAYER_RATE_EVEN: {
            return static_cast<f32>(layer + 1) / static_cast<f32>(numLayer);
        }

        case ResMatFurData::LAYER_RATE_CURVED: {
            return static_cast<f32>(pow(static_cast<f32>(layer + 1) / static_cast<f32>(numLayer), 0.6f));
        }

        default: {
            return 0.0f;
        }
        }
    }

    return 0.0f;
}

} // namespace g3d
} // namespace nw4r
