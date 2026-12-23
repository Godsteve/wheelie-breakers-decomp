/* lib/libs/nw4r_g3d_res_g3d_resmat_4.c  0x80220104-0x80220168. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

void DCStoreRangeNoSync(s32 arg0, u32 arg1);
void *GetResTev__Q34nw4r3g3d6ResMatFv(void **arg0);
void Init__Q34nw4r3g3d6ResMatFv(void **arg0);

/* 80220104 size 0x24 likely: offset +0x3C */
void Init__Q34nw4r3g3d6ResMatFv(void **arg0) {
    s32 temp_r0;
    void *temp_r3;
    void *var_r3;

    temp_r3 = *arg0;
    temp_r0 = M2C_FIELD(temp_r3, s32 *, 0x3C);
    if (temp_r0 != 0) {
        var_r3 = temp_r3 + temp_r0;
    } else {
        var_r3 = NULL;
    }
    DCStoreRangeNoSync((s32) var_r3, 0x180U);
}

/* 80220128 size 0x20 likely: offset +0x28 */
void *GetResTev__Q34nw4r3g3d6ResMatFv(void **arg0) {
    s32 temp_r0;
    void *temp_r3;

    temp_r3 = *arg0;
    temp_r0 = M2C_FIELD(temp_r3, s32 *, 0x28);
    if (temp_r0 != 0) {
        return temp_r3 + temp_r0;
    }
    return NULL;
}

/* 80220148 size 0x20 likely: offset +0x34 */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

namespace nw4r {
namespace g3d {
struct ResMatData {
    /* 0x00 */ u8 unk00[0x34];
    /* 0x34 */ s32 ofsFur;                     /* from the start of the material, 0 = none */
};
}
}

/* Returns the fur settings of the material, or NULL when it has none. */
extern "C" void *nw4r_g3d_ResMat_GetResMatFur(const ResMat *self) {
    ResMatData *data = self->data;

    if (data->ofsFur != 0) {
        return (u8 *)data + data->ofsFur;
    }
    return NULL;
}

#pragma cplusplus reset
#pragma pop
