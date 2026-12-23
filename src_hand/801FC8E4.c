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
