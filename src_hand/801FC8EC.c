/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Chooses the outputs of the sound (TV and Wii Remote speakers) as bit flags. */
extern "C" void nw4r_snd_BasicSound_SetOutputLineFlag(BasicSound* self, int flags) {
    self->mOutputLineFlag = flags;
}
