/* wb-flags: -lang=c++ -inline auto -ipa file -Cpp_exceptions off -fp_contract off -use_lmw_stmw off -DREVOLUTION -DNDEBUG -DNW4R_BIG_ENDIAN -DNW4R_PRODUCT -DRP_PRODUCT -DNW4R_VERSION=20070608 -DBUILD_VERSION=1 -DVERSION_RSPE01_01 -i . -i include/wb/nw4r_game -i libs/ogws/include -i libs/ogws/include/MSL -i libs/ogws/include/MSL/internal -i libs/ogws/include/nw4r */
#include "wb/ogws_g3d.h"

/* Based on nw4r/g3d/g3d_light.cpp of doldecomp/ogws (CC0), changed to what this game does. */

namespace nw4r {
namespace g3d {

/* Returns the light that stands at one of the 8 places of the set, or NULL when that place is empty. */
LightObj* LightSet::GetLightObj(u32 lightIdx) {
    if (IsValid() && lightIdx < G3DState::NUM_LIGHT_IN_LIGHT_SET) {
        /* The set only holds numbers; the lights themselves belong to the scene's light setting. */
        s8 lightObjIdx = mpLightSetData->idxLight[lightIdx];

        if (lightObjIdx >= 0) {
            return &mpSetting->GetLightObjArray()[lightObjIdx];
        }
    }
    return NULL;
}

} // namespace g3d
} // namespace nw4r
