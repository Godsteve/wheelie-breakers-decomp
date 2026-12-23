/* game/engine/race_racer__8002A3EC.c. Whole file, kept in src_hand/units/racer_rear.c */
#include "wb/engine.h"

/* wb-unit: 8002A3EC 8002A418 */
/* the player drives: neither locked nor out of control */
s32 Racer_IsControllable(Racer *self) {
    if (self->flags & 4) {
        return 0;
    }
    return !(self->flags & 1);
}

/* always 0 */
s32 fn_8002A410(void) {
    return 0;
}

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/vec_r3a.h"
extern "C" {
struct RearModelParam {
    u8 unk0[0x1F0];
    f32 rearLength; /* 0x1F0 */
};
struct RacerRearView {
    u8 unk0[0x36C];
    CMtx34 bodyMtx; /* 0x36C */
    u8 unk39C[0x12C];
    RearModelParam *modelParam; /* 0x4C8 */
};
VEC3 Mtx34_MultVec(const CMtx34 *self, const VEC3 &v);
/* the point at the rear end of the bike, in the world */
VEC3 Racer_GetRearPos(RacerRearView *self) {
    f32 length = self->modelParam->rearLength;
    VEC3 rear(0.0f, 0.0f, -length);
    return Mtx34_MultVec(&self->bodyMtx, rear);
}
}
#pragma cplusplus reset
