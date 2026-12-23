/* game/engine/race_racer_part7.c  0x8002A2EC-0x8002A2FC. File name and borders are suggestions; see docs/regions/engine.md. */
#include "wb/engine.h"

f32 Mtx34_MultVec(s32 arg0, s32 arg1, s32 arg2);
void Racer_GetParamOffsetPos(Racer *self, void *arg1);

/* 8002A2EC size 0x10 tested: bike parameter vector 1DC in world space | live: value equals position plus parameter offset / minus 1.165 forward */
void Racer_GetParamOffsetPos(Racer *self, void *arg1) {
    Mtx34_MultVec((s32) self, (s32) (arg1 + 0x30C), M2C_FIELD(arg1, s32 *, 0x4C8) + 0x1DC);
}
