/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Sets how many sounds may play at the same time. Sounds above the new limit are stopped, lowest priority
 * first. */
extern "C" void nw4r_snd_ExternalSoundPlayer_SetPlayableSoundCount(ExternalSoundPlayer* self, int count) {
    self->mPlayableCount = count;

    while (self->GetPlayingSoundCount() > self->GetPlayableSoundCount()) {
        self->GetLowestPrioritySound()->Shutdown();
    }
}
