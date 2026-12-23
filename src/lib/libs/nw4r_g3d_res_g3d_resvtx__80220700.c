/* lib/libs/nw4r_g3d_res_g3d_resvtx__80220700.c: nw4r_g3d_ResVtxFurPos_SetArray. Belongs to lib/libs/nw4r_g3d_res_g3d_resvtx.c, kept apart because its declarations differ from its neighbours'. */
/* 80220700 size 0x74 guess: GXSetArray / array getter pattern */
#include "wb/libs.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#define WB_WITH_GX_TRANSFORM
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

struct FurPositionBlock {
    /* 0x00 */ u32 size;
    /* 0x04 */ s32 ofsMdl;
    /* 0x08 */ s32 ofsArray;                   /* first position, 0 = none */
    /* 0x0C */ u8 unk0C[0x11];
    /* 0x1D */ u8 stride;
    /* 0x1E */ u16 numPositions;
    /* 0x20 */ s32 numLayers;
    /* 0x24 */ u32 layerSize;
};
struct ResVtxFurPos : public ResCommon<FurPositionBlock> {
    bool HasLayer(int layer) const {
        return ref().ofsArray != 0 && layer < ref().numLayers && layer >= 0;
    }
    const void *GetArray(int layer) const {
        return HasLayer(layer) ? (u8 *)&ref() + ref().ofsArray + layer * ref().layerSize : NULL;
    }
};
enum { GX_VA_POS = 9 };

extern "C" {
void GXSetArray(int attribute, const void *base, u8 stride);
}

/* Tells the graphics processor where the vertex positions of one fur layer are. */
extern "C" void nw4r_g3d_ResVtxFurPos_SetArray(const ResVtxFurPos *self, int layer) {
    ResVtxFurPos positions = *self;

    if (positions.IsValid()) {
        GXSetArray(GX_VA_POS, positions.GetArray(layer), positions.ref().stride);
    }
}

#pragma cplusplus reset
