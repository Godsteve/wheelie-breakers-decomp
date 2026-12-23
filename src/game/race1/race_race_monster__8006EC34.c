/* game/race1/race_race_monster__8006EC34.c: RaceMonster_GetCenterPosition. Belongs to game/race1/race_race_monster.c, kept apart because its declarations differ from its neighbours'. */
/* 8006EC34 size 0xAC tested: monster matrix times centre offset +0x130 | live: off: monster HUD disappears */
#include "wb/race1.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/vec_r3a.h"
extern "C" {
void Mtx34_Translate(_MTX34 *self, const VEC3 *offset);
VEC3 Mtx34_GetTrans(const _MTX34 *self);
void Mtx34_dtor(_MTX34 *self, s32 inCharge);
struct GameMtx : _MTX34 {
    ~GameMtx() { Mtx34_dtor(this, -1); }
};
struct MonsterView {
    u8 unk0[0x130];
    VEC3 center; /* 0x130 */
    f32 radius;
    GameMtx mtx; /* 0x140 */
};

/* Returns the centre of the monster in world coordinates. */
VEC3 RaceMonster_GetCenterPosition(MonsterView *self) {
    GameMtx mtx = self->mtx;

    Mtx34_Translate(&mtx, &self->center);
    return Mtx34_GetTrans(&mtx);
}
}
#pragma cplusplus reset
