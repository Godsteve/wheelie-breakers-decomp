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
