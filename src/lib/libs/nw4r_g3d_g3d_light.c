/* lib/libs/nw4r_g3d_g3d_light.c  0x80240E74-0x80240EEC. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

void GXGetLightDir(void *arg0, f32 *arg1, f32 *arg2, f32 *arg3);
void GXGetLightPos(void *arg0, f32 *arg1, f32 *arg2, f32 *arg3);
void GetLightDir__Q34nw4r3g3d8LightObjCFPQ34nw4r4math4VEC3(s32 arg0, s32 arg1);
void GetLightPos__Q34nw4r3g3d8LightObjCFPQ34nw4r4math4VEC3(s32 arg0, s32 arg1);

/* 80240E74 size 0x40 likely: GXInitLightDir, sets flags */
#pragma push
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
#pragma pop

/* 80240EB4 size 0x1C exact match: GXGetLightPos */
void GetLightPos__Q34nw4r3g3d8LightObjCFPQ34nw4r4math4VEC3(s32 arg0, s32 arg1) {
    if (arg1 != 0) {
        GXGetLightPos(arg0 + 4, (f32 *) arg1, arg1 + 4, arg1 + 8);
    }
}

/* 80240ED0 size 0x1C exact match: GXGetLightDir */
void GetLightDir__Q34nw4r3g3d8LightObjCFPQ34nw4r4math4VEC3(s32 arg0, s32 arg1) {
    if (arg1 != 0) {
        GXGetLightDir(arg0 + 4, (f32 *) arg1, arg1 + 4, arg1 + 8);
    }
}
