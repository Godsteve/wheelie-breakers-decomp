/* game/engine/race_racer__8002A2FC.c: Racer_GetBoxSize. Belongs to game/engine/race_racer.c, kept apart because its declarations differ from its neighbours'. */
/* 8002A2FC size 0x34 tested: 2D8 vector widened by the tilt 4E0 | live: (.46 .785 1.165) = half sizes; x grows to 1.66 when the bike leans (+4E0) */
#include "wb/engine.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/vec_r3a.h"
extern "C" {
/* Returns the size of the bike's box. It gets wider when the bike leans to the side. */
VEC3 Racer_GetBoxSize(Racer *self) {
    VEC3 size = *(VEC3 *)&self->boxSize;

    size.x += 2.0f * __fabsf(self->tilt);
    return size;
}
}
#pragma cplusplus reset
