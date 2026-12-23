/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r::snd;
using namespace nw4r::snd::detail;
using namespace nw4r;

/* Marks the voice to start with the next update. */
extern "C" void nw4r_snd_Voice_Start(Voice* self) {
    self->mIsStarting = true;
    self->mIsPause = false;
    self->mSyncFlag |= Voice::SYNC_AX_SRC_INITIAL;
}
