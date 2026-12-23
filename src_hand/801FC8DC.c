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
