/* lib/libs/nw4r_snd_snd_basicsound_2__801FC8E4.c: nw4r_snd_BasicSound_SetPan. Belongs to lib/libs/nw4r_snd_snd_basicsound_2.c, kept apart because its declarations differ from its neighbours'. */
/* 801FC8E4 size 0x8 likely: vtable 802A2E60, object order, behaviour */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Sets the position between left (-1) and right (1). */
extern "C" void nw4r_snd_BasicSound_SetPan(BasicSound* self, f32 pan) {
    self->mExtPan = pan;
}
