/* game/engine/race_racer__8002B3C4.c: Racer_IsPointInBox. Belongs to game/engine/race_racer.c, kept apart because its declarations differ from its neighbours'. */
/* 8002B3C4 size 0x168 proven: inverse matrix, compares with the box */
#include "wb/engine.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#define WB_VEC3_REVERSED
#include "wb/vec_r3a.h"
extern "C" {
struct RacerBoxParam {
    u8 unk0[0x1DC];
    VEC3 boxCenter; /* 0x1DC */
    f32 boxHalfWidth; /* 0x1E8 */
    u8 unk1EC[0x4];
    f32 boxHalfLength; /* 0x1F0 */
};
struct RacerBoxView {
    u8 unk0[0x30C];
    CMtx34 worldMtx; /* 0x30C */
    u8 unk33C[0x18C];
    RacerBoxParam *modelParam; /* 0x4C8 */
};

void Mtx34_Inverse(CMtx34 *self);
void Mtx34_dtor(CMtx34 *self, s16 inCharge);
VEC3 Mtx34_MultVec(const CMtx34 *self, const VEC3 *v);

/* tests a world position against the racer's box, which is widened by margin */
s32 Racer_IsPointInBox(RacerBoxView *self, VEC3 point, f32 margin) {
    s32 isInside;
    _MTX34 inverse = self->worldMtx;
    f32 limit;

    Mtx34_Inverse((CMtx34 *)&inverse);
    VEC3 local = Mtx34_MultVec((CMtx34 *)&inverse, &point);
    local -= self->modelParam->boxCenter;
    isInside = 1;
    limit = self->modelParam->boxHalfWidth + margin;
    if (local.x > limit || local.x < -limit) {
        isInside = 0;
    } else {
        limit = self->modelParam->boxHalfLength + margin;
        if (local.z > limit || local.z < -limit) {
            isInside = 0;
        } else if (local.y > 10.0f || local.y < -10.0f) {
            isInside = 0;
        }
    }
    Mtx34_dtor((CMtx34 *)&inverse, -1);
    return isInside;
}
}
#pragma cplusplus reset
