/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r::snd;
using namespace nw4r::snd::detail;
using namespace nw4r;

/* Pauses or continues the voice with the next update. */
extern "C" void nw4r_snd_Voice_Pause(Voice* self, bool flag) {
    if (self->mIsPause == flag) {
        return;
    }

    self->mIsPause = flag;
    self->mSyncFlag |= Voice::SYNC_AX_VOICE;
}
