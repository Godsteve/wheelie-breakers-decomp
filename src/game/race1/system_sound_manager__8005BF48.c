/* game/race1/system_sound_manager__8005BF48.c: SoundVec3_Sub. Belongs to game/race1/system_sound_manager.c, kept apart because its declarations differ from its neighbours'. */
/* 8005BF48 size 0x24 likely: subtracts two vectors | live: ran only where expected */
#include "wb/race1.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/nw4r_vec3.h"
extern "C" {
/* Returns a - b for two vectors. */
VEC3 SoundVec3_Sub(const VEC3 *a, const VEC3 *b) {
    return *a - *b;
}
}
#pragma cplusplus reset
