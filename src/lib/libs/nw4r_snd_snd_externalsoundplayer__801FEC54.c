/* lib/libs/nw4r_snd_snd_externalsoundplayer__801FEC54.c: nw4r_snd_ExternalSoundPlayer_SetPlayableSoundCount. Belongs to lib/libs/nw4r_snd_snd_externalsoundplayer.c, kept apart because its declarations differ from its neighbours'. */
/* 801FEC54 size 0xBC likely: object order, list of BasicSound */
#include "wb/libs.h"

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
