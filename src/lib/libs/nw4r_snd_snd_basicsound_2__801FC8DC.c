/* lib/libs/nw4r_snd_snd_basicsound_2__801FC8DC.c: nw4r_snd_BasicSound_SetPitch. Belongs to lib/libs/nw4r_snd_snd_basicsound_2.c, kept apart because its declarations differ from its neighbours'. */
/* 801FC8DC size 0x8 guess: writes +0xB0 */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Sets the pitch factor; 1 is the normal pitch. */
extern "C" void nw4r_snd_BasicSound_SetPitch(BasicSound* self, f32 pitch) {
    self->mExtPitch = pitch;
}
