#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

struct LightObj {
    /* 0x00 */ u32 flags;
    /* 0x04 */ u32 light[16];                  /* GXLightObj */
    enum { FLAG_ENABLE = 1, FLAG_SPOT_LIGHT = 2 };
};

extern "C" {
void GXInitLightDir(void *light, f32 x, f32 y, f32 z);
}

/* Sets the direction of the light. The light is switched on and no longer counts as a spot light. */
extern "C" void nw4r_g3d_LightObj_InitLightDir(LightObj *self, f32 x, f32 y, f32 z) {
    GXInitLightDir(self->light, x, y, z);
    self->flags &= ~LightObj::FLAG_SPOT_LIGHT;
    self->flags |= LightObj::FLAG_ENABLE;
}

#pragma cplusplus reset
