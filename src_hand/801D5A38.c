/* wb-flags: -lang=c++ -ipa file -inline auto -fp_contract off -Cpp_exceptions off -use_lmw_stmw off -sdata 0 -sdata2 0 -DNDEBUG=1 -DTARGET_RVL -i libs/ipl/include/global -i libs/ipl/libs/NW4R/include -i libs/ipl/libs/RVL_SDK/include -i libs/ipl/libs/MSL/include */
#include "wb/hbm_lyt.h"

using namespace nw4hbm;
using namespace nw4hbm::lyt;

/* Copies a texture description. The user data belongs to the original and is not taken along. */
static inline void CopyTexture(GXTexObj *target, const GXTexObj *source) {
    *target = *source;
    GXInitTexObjUserData(target, NULL);
}

/* The textures stand at the very beginning of the material's memory. */
inline const GXTexObj *Material::GetTexMapAry() const {
    return detail::ConvertOffsToPtr<GXTexObj>(mpGXMem, 0);
}

/* Copies the texture with the given number. */
inline void Material::GetTexture(GXTexObj *texture, u8 index) const {
    CopyTexture(texture, &GetTexMapAry()[index]);
}

/* Returns width and height of one of the material's textures, or 0 x 0 if there is no such texture. */
Size detail::GetTextureSize(Material *material, u8 index) {
    if (index >= material->GetTextureNum()) {
        return Size(0.0f, 0.0f);
    }

    GXTexObj texture;
    material->GetTexture(&texture, index);
    return Size(GXGetTexObjWidth(&texture), GXGetTexObjHeight(&texture));
}
