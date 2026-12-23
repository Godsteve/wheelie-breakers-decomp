/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Changes the priority of the sound inside its sound player. */
extern "C" void nw4r_snd_BasicSound_SetPlayerPriority(BasicSound* self, int priority) {
    self->UpdatePlayerPriority(priority);
}
