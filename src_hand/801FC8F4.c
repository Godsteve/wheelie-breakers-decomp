/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Sets how much of the sound goes to one of the effect buses. */
extern "C" void nw4r_snd_BasicSound_SetFxSend(BasicSound* self, int bus, f32 send) {
    self->mFxSend[bus] = send;
}
