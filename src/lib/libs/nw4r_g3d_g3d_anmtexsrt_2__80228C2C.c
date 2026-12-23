/* lib/libs/nw4r_g3d_g3d_anmtexsrt_2__80228C2C.c: GetResult__Q34nw4r3g3d15AnmObjTexSrtResFPQ34nw4r3g3d15TexSrtAnmResultUl. Belongs to lib/libs/nw4r_g3d_g3d_anmtexsrt_2.c, kept apart because its declarations differ from its neighbours'. */
/* 80228C2C size 0x74 exact match: type string AnmObjTexSrtRes, vtable 802A3D28 slot order */
#include "wb/libs.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

extern "C" void GetAnmResult__Q34nw4r3g3d12ResAnmTexSrtCFPQ34nw4r3g3d15TexSrtAnmResultUlf(const ResAnmTexSrt *self, TexSrtAnmResult *result,
                                                                                     u32 index, f32 frame);

/* Returns the texture movement for one material at the current frame. The answer comes from the cache when
 * there is one. */
extern "C" const TexSrtAnmResult *GetResult__Q34nw4r3g3d15AnmObjTexSrtResFPQ34nw4r3g3d15TexSrtAnmResultUl(AnmObjTexSrtRes *self,
                                                                                                TexSrtAnmResult *result, u32 index) {
    u32 id = self->binding[index];

    /* this material is not animated */
    if (id & (BINDING_UNDEFINED | BINDING_INVALID)) {
        result->flags = 0;
        return result;
    }
    /* already calculated for this frame */
    if (self->resultCache != NULL) {
        return &self->resultCache[id];
    }
    GetAnmResult__Q34nw4r3g3d12ResAnmTexSrtCFPQ34nw4r3g3d15TexSrtAnmResultUlf(&self->resource, result, id, self->GetFrm());
    return result;
}

#pragma cplusplus reset
