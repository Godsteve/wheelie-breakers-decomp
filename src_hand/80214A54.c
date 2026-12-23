/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Called when the priority has changed. Moves the sound to its new place in the priority list. */
extern "C" void nw4r_snd_WaveSound_OnUpdatePlayerPriority(WaveSound* self) {
    UpdateSoundPriority(self);
}
