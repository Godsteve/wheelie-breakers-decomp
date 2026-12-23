/* lib/libs/rvl_sdk_homebuttonmenulib_nw4hbm_lyt_lyt_picture_2__801D6D00.c: Append__Q36nw4hbm3lyt7PictureFRC9_GXTexObj. Belongs to lib/libs/rvl_sdk_homebuttonmenulib_nw4hbm_lyt_lyt_picture_2.c, kept apart because its declarations differ from its neighbours'. */
/* 801D6D00 size 0x170 likely: position in the library object order, behaviour and call structure */
#include "wb/libs.h"

/* wb-flags: -lang=c++ -ipa file -inline auto -fp_contract off -Cpp_exceptions off -use_lmw_stmw off -sdata 0 -sdata2 0 -DNDEBUG=1 -DTARGET_RVL -i libs/ipl/include/global -i libs/ipl/libs/NW4R/include -i libs/ipl/libs/RVL_SDK/include -i libs/ipl/libs/MSL/include */
#include "wb/hbm_lyt.h"

using namespace nw4hbm;
using namespace nw4hbm::lyt;

/* These functions of the material are listed under their nw4r names. */
extern "C" {
void SetTextureNum__Q34nw4r3lyt8MaterialFUc(Material *self, u8 count);
void SetTexture__Q34nw4r3lyt8MaterialFUcRC9_GXTexObj(Material *self, u8 index, const GXTexObj &texture);
void SetTexCoordGenNum__Q34nw4r3lyt8MaterialFUc(Material *self, u8 count);
}

/* Sets how many sets of texture coordinates are in use. */
inline void Picture::SetTexCoordNum(u8 count) {
    mTexCoordAry.SetSize(count);
}

/* Lays another texture over the picture. Nothing happens when the material has no room left. */
void Picture::Append(const GXTexObj &texture) {
    if (mpMaterial->GetTextureNum() >= mpMaterial->GetTextureCap() ||
        mpMaterial->GetTextureNum() >= mpMaterial->GetTexCoordGenCap()) {
        return;
    }

    u8 index = mpMaterial->GetTextureNum();
    SetTextureNum__Q34nw4r3lyt8MaterialFUc(mpMaterial, index + 1);
    SetTexture__Q34nw4r3lyt8MaterialFUcRC9_GXTexObj(mpMaterial, index, texture);

    /* every texture gets its own set of coordinates */
    SetTexCoordGenNum__Q34nw4r3lyt8MaterialFUc(mpMaterial, mpMaterial->GetTextureNum());
    mpMaterial->SetTexCoordGen(index, TexCoordGen());
    SetTexCoordNum(mpMaterial->GetTextureNum());

    /* a picture without a size takes the size of its first texture */
    if (mSize == Size(0.0f, 0.0f) && mpMaterial->GetTextureNum() == 1) {
        mSize = detail::GetTextureSize(mpMaterial, GX_TEXMAP0);
    }
}
