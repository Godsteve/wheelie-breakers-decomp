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
