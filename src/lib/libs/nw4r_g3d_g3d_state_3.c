/* lib/libs/nw4r_g3d_g3d_state_3.c  0x8022FBB8-0x8022FD6C. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

M2C_UNK PSMTXIdentity(s32);
void Reset__Q44nw4r3g3d8G3DState11IndMtxOpStdFv(void *arg0);

/* 8022FBB8 size 0x164 likely: skips the load when the cached resource is unchanged */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

struct Vec {
    f32 x;
    f32 y;
    f32 z;
    Vec(f32 vx, f32 vy, f32 vz) : x(vx), y(vy), z(vz) {}
};
struct MTX34 {
    f32 m[3][4];
};

extern "C" {
void PSVECNormalize(const Vec *source, Vec *dest);
void PSMTXConcat(const MTX34 *a, const MTX34 *b, MTX34 *result);
void MTX34Zero__Q24nw4r4mathFPQ34nw4r4math5MTX34(MTX34 *mtx);
}

/* matrices for indirect textures (bump and warp effects) */
struct IndMtxOpStd {
    /* 0x00 */ const void *const *vtable;
    /* 0x04 */ bool isValid[3];
    /* 0x08 */ MTX34 mtx[3];
};
enum { GX_ITM_0 = 1, GX_ITM_2 = 3 };
enum { INDIRECT_WARP = 0, INDIRECT_NORMAL_MAP = 1, INDIRECT_NORMAL_MAP_SPECULAR = 2, INDIRECT_FUR = 3 };

/* Calculates the matrix for a bump map from the light direction and the normal matrix. Without a light the
 * matrix is set to zero. id is the number of the indirect texture matrix. */
extern "C" void nw4r_g3d_G3DState_IndMtxOp_SetNrmMapMtx(IndMtxOpStd *self, int id, const Vec *light, const MTX34 *normalMtx, int method) {
    /* warp and fur effects bring their own matrix */
    if (id >= GX_ITM_0 && id <= GX_ITM_2 && method != INDIRECT_WARP && method != INDIRECT_FUR) {
        u32 i = id - GX_ITM_0;
        self->isValid[i] = true;

        if (light != NULL) {
            /* first row: brightness from the angle to the light, scaled by one half */
            self->mtx[i].m[0][0] = 0.5f * -light->x;
            self->mtx[i].m[0][1] = 0.5f * -light->y;
            self->mtx[i].m[0][2] = 0.5f * -light->z;

            /* second row: shine, from the direction half way between light and view */
            if (method == INDIRECT_NORMAL_MAP_SPECULAR) {
                Vec half(light->x, light->y, light->z - 1.0f);
                PSVECNormalize(&half, &half);

                self->mtx[i].m[1][0] = 0.5f * -half.x;
                self->mtx[i].m[1][1] = 0.5f * -half.y;
                self->mtx[i].m[1][2] = 0.5f * -half.z;
            } else {
                self->mtx[i].m[1][0] = self->mtx[i].m[1][1] = self->mtx[i].m[1][2] = 0.0f;
            }
            /* turn it along with the model */
            PSMTXConcat(&self->mtx[i], normalMtx, &self->mtx[i]);
        } else {
            MTX34Zero__Q24nw4r4mathFPQ34nw4r4math5MTX34(&self->mtx[i]);
        }
    }
}

#pragma cplusplus reset
#pragma pop

/* 8022FD1C size 0x50 exact match: skips the load when the cached resource is unchanged */
void Reset__Q44nw4r3g3d8G3DState11IndMtxOpStdFv(void *arg0) {
    PSMTXIdentity(arg0 + 8);
    PSMTXIdentity(arg0 + 0x38);
    PSMTXIdentity(arg0 + 0x68);
    M2C_FIELD(arg0, s8 *, 6) = 0;
    M2C_FIELD(arg0, s8 *, 5) = 0;
    M2C_FIELD(arg0, s8 *, 4) = 0;
}
