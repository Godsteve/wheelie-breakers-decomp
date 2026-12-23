/* lib/libs/rvl_sdk_homebuttonmenulib_nw4hbm_lyt_lyt_picture__801D6ABC.c: __ct__Q36nw4hbm3lyt7PictureFPCQ46nw4hbm3lyt3res7PictureRCQ36nw4hbm3lyt11ResBlockSet. Belongs to lib/libs/rvl_sdk_homebuttonmenulib_nw4hbm_lyt_lyt_picture.c, kept apart because its declarations differ from its neighbours'. */
/* 801D6ABC size 0x128 likely: position in the library object order, behaviour and call structure */
#include "wb/libs.h"

/* wb-flags: -lang=c++ -ipa file -inline auto -fp_contract off -Cpp_exceptions off -use_lmw_stmw off -sdata 0 -sdata2 0 -DNDEBUG=1 -DTARGET_RVL -i src_hand -i libs/ipl/include/global -i libs/ipl/libs/NW4R/include -i libs/ipl/libs/RVL_SDK/include -i libs/ipl/libs/MSL/include */
#include "wb/hbm_lyt.h"
/* The compiler makes the table of virtual functions where the destructor is, and the constructor needs it. */
#include "801D6BE4.c"
#include <new>

using namespace nw4hbm;
using namespace nw4hbm::lyt;

/* Gets memory for this many sets of texture coordinates. */
inline void Picture::ReserveTexCoord(u8 count) {
    mTexCoordAry.Reserve(count);
}

/* A picture without textures needs no memory for coordinates. */
inline void Picture::Init(u8 texCoordCount) {
    if (texCoordCount) {
        ReserveTexCoord(texCoordCount);
    }
}

/* Creates a picture from its block in the layout file: corner colours, texture coordinates
 * and material. The coordinates follow directly behind the block. */
Picture::Picture(const res::Picture *block, const ResBlockSet &resources) : Pane(block) {
    /* the graphics chip has eight sets of texture coordinates at most */
    u8 texCoordCount = ut::Min<u8>(block->texCoordNum, GX_MAX_TEXCOORD);
    Init(texCoordCount);

    for (int i = 0; i < (int)ARRAY_LENGTH(mVtxColors); i++) {
        mVtxColors[i] = block->vtxCols[i];
    }

    if (texCoordCount && !mTexCoordAry.IsEmpty()) {
        mTexCoordAry.Copy(&block[1], texCoordCount);
    }

    Material *memory = static_cast<Material *>(Layout::AllocMemory(sizeof(Material)));
    if (memory != NULL) {
        /* the material list starts with a table of offsets, counted from the list's own start */
        const u32 *offsets = detail::ConvertOffsToPtr<u32>(resources.pMaterialList, sizeof(*resources.pMaterialList));
        const res::Material *material =
            detail::ConvertOffsToPtr<res::Material>(resources.pMaterialList, offsets[block->materialIdx]);

        mpMaterial = new (memory) Material(material, resources);
    }
}
