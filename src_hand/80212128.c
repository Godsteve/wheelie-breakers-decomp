/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r::snd;
using namespace nw4r::snd::detail;
using namespace nw4r;

/* Chooses the outputs of the voice (TV and Wii Remote speakers) as bit flags. */
extern "C" void nw4r_snd_Voice_SetOutputLineFlag(Voice* self, int flag) {
    if (flag == self->mOutputLineFlag) {
        return;
    }

    self->mOutputLineFlag = flag;
    self->mSyncFlag |= Voice::SYNC_AX_MIX;
}
