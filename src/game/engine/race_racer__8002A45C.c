/* game/engine/race_racer__8002A45C.c: Racer_GetEffectCenterPos. Belongs to game/engine/race_racer.c, kept apart because its declarations differ from its neighbours'. */
/* 8002A45C size 0xAC likely: matrix 30C translated by offset 2C4 | live: ran only where expected */
#include "wb/engine.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/vec_r3a.h"
extern "C" {
void Mtx34_Translate(_MTX34 *self, const Vec3f *offset);
VEC3 Mtx34_GetTrans(const _MTX34 *self);
void Mtx34_dtor(_MTX34 *self, s16 inCharge);
struct GameMtx : _MTX34 {
    ~GameMtx() { Mtx34_dtor(this, -1); }
};

/* position of the bike's node EFF_CNT (followOffset) in world space; used as the place of a card effect */
VEC3 Racer_GetEffectCenterPos(Racer *self) {
    GameMtx mtx = *(GameMtx *)&self->worldMtx;

    Mtx34_Translate(&mtx, &self->followOffset);
    return Mtx34_GetTrans(&mtx);
}
}
#pragma cplusplus reset
