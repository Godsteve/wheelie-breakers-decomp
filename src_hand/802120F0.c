/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r::snd;
using namespace nw4r::snd::detail;
using namespace nw4r;

/* Sets the strength of the filter for the Wii Remote speakers. */
extern "C" void nw4r_snd_Voice_SetRemoteFilter(Voice* self, int filter) {
    filter = ut::Clamp(filter, 0, REMOTE_FILTER_MAX);

    if (filter == self->mRemoteFilter) {
        return;
    }

    self->mRemoteFilter = filter;
    self->mSyncFlag |= Voice::SYNC_AX_REMOTE;
}
