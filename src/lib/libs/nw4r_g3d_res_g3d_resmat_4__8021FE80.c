/* lib/libs/nw4r_g3d_res_g3d_resmat_4__8021FE80.c: BindTex__Q34nw4r3g3d6ResMatFQ34nw4r3g3d6ResTex. Belongs to lib/libs/nw4r_g3d_res_g3d_resmat_4.c, kept apart because its declarations differ from its neighbours'. */
/* 8021FE80 size 0x284 guess: sub-resource size, DC / copy / BP register pattern */
#include "wb/libs.h"

/* wb-flags: -lang=c++ -inline auto -ipa file -Cpp_exceptions off -fp_contract off -use_lmw_stmw off -DREVOLUTION -DNDEBUG -DNW4R_BIG_ENDIAN -DNW4R_PRODUCT -DRP_PRODUCT -DNW4R_VERSION=20070608 -DBUILD_VERSION=1 -DVERSION_RSPE01_01 -i . -i include/wb/nw4r_layout -i libs/ogws/include -i libs/ogws/include/MSL -i libs/ogws/include/MSL/internal -i libs/ogws/include/nw4r */
#include "wb/ogws_g3d.h"

namespace nw4r {
namespace g3d {

/* Helper from the same source file; the compiler builds it into the function below. */
inline GXTexObj* ResTexObj::GetTexObj(GXTexMapID id) {
    if (IsValid() && id >= GX_TEXMAP0 && id <= GX_TEXMAP7) {
        return &ptr()->texObj[id];
    }

    return NULL;
}

/* Helper from the same source file; the compiler builds it into the function below. */
inline void ResTexObj::Validate(GXTexMapID id) {
    if (IsValid() && id >= GX_TEXMAP0 && id <= GX_TEXMAP7) {
        ptr()->flagUsedTexMapID |= (1 << id);
    }
}

/* Helper from the same source file; the compiler builds it into the function below. */
inline void ResTexPlttInfo::BindTex_(const ResTex tex, ResTexObj texObj) {
    ResTexPlttInfoData& r = ref();
    r.pTexData = const_cast<ResTexData*>(&tex.ref());

    void* pTexData;
    u16 width, height;
    f32 minLod, maxLod;
    GXBool mipmap;

    GXTexObj* pGXObj = texObj.GetTexObj(r.mapID);

    if (IsCIFmt()) {
        GXCITexFmt fmtCi;
        tex.GetTexObjCIParam(&pTexData, &width, &height, &fmtCi, &minLod,
                             &maxLod, &mipmap);

        GXInitTexObjCI(pGXObj, pTexData, width, height,
                       static_cast<GXTexFmt>(fmtCi), r.wrap_s, r.wrap_t, mipmap,
                       r.tlutID);
    } else {
        GXTexFmt fmt;
        tex.GetTexObjParam(&pTexData, &width, &height, &fmt, &minLod, &maxLod,
                           &mipmap);

        GXInitTexObj(pGXObj, pTexData, width, height, fmt, r.wrap_s, r.wrap_t,
                     mipmap);
    }

    GXInitTexObjLOD(pGXObj, r.min_filt, r.mag_filt, minLod, maxLod, r.lod_bias,
                    r.bias_clamp, r.do_edge_lod, r.max_aniso);

    texObj.Validate(r.mapID);
}

/* Name of a texture, with its length in front. */
inline ResName GetNameOfTexture(const ResTex tex) {
    if (tex.ref().name != 0) {
        return NW4R_G3D_OFS_TO_RESNAME(&tex.ref(), tex.ref().name);
    }

    return ResName(NULL);
}

/* Connects this entry with a texture if it asks for one of that name. Textures with a palette and those without
 * do not fit together. Returns false when the entry still has no texture. */
inline bool ResTexPlttInfo::Bind(const ResTex tex, ResTexObj texObj) {
    if (ref().pTexData == NULL) {
        if (GetNameOfTexture(tex) == GetTexResName() && (!IsCIFmt() || tex.IsCIFmt())) {
            BindTex_(tex, texObj);
        } else {
            return false;
        }
    }

    return true;
}

/* Offers one texture to the material; every place that uses a texture of this name takes it. Returns true when
 * all places have their texture now. */
bool ResMat::BindTex(const ResTex tex) {
    u32 i;
    u32 bindNum = 0;

    u32 texPlttInfoNum = GetNumResTexPlttInfo();
    for (i = 0; i < texPlttInfoNum; i++) {
        if (GetResTexPlttInfo(i).Bind(tex, GetResTexObj())) {
            bindNum++;
        }
    }

    return bindNum == texPlttInfoNum;
}

} // namespace g3d
} // namespace nw4r
