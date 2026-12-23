/* lib/libs/nw4r_g3d_g3d_state_2.c  0x8022F50C-0x8022F594. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"


/* 8022F50C size 0x88 guess: skips the load when the cached resource is unchanged */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

struct MTX33 {
    f32 m[3][3];
    MTX33() {}
};
struct MTX34 {
    f32 m[3][4];
};

extern "C" {
void CalcViewNrmMtx__Q34nw4r3g3d6detailFPQ34nw4r4math5MTX33PCQ34nw4r4math5MTX34(MTX33 *normal, const MTX34 *position);
}

/* the view matrices of the model that is drawn now */
struct PosNrmArrayState {
    /* 0x00 */ const MTX34 *viewPosMtxArray;
    /* 0x04 */ const MTX33 *viewNrmMtxArray;
    /* 0x08 */ const MTX34 *viewTexMtxArray;

    const MTX34 *GetViewPosMtxPtr(u32 id) const {
        if (viewPosMtxArray != NULL) { return &viewPosMtxArray[id]; }
        return NULL;
    }
    const MTX33 *GetViewNrmMtxPtr(u32 id) const {
        if (viewNrmMtxArray != NULL) { return &viewNrmMtxArray[id]; }

        static MTX33 normal;
        CalcViewNrmMtx__Q34nw4r3g3d6detailFPQ34nw4r4math5MTX33PCQ34nw4r4math5MTX34(&normal, GetViewPosMtxPtr(id));
        return &normal;
    }
};
static PosNrmArrayState sPosNrmArrayState;

/* Returns the view matrix for normals (surface directions) with the given number. */
extern "C" const MTX33 *GetViewNrmMtxPtr__Q34nw4r3g3d8G3DStateFUl(u32 id) {
    return sPosNrmArrayState.GetViewNrmMtxPtr(id);
}

#pragma cplusplus reset
#pragma pop
