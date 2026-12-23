/* lib/libs/nw4r_snd_snd_voice_2__802120F0.c: nw4r_snd_Voice_SetRemoteFilter. Belongs to lib/libs/nw4r_snd_snd_voice_2.c, kept apart because its declarations differ from its neighbours'. */
/* 802120F0 size 0x38 likely: vtable 802A34BC, up to 4x2 AxVoices, dirty flags at +0xA2 */
#include "wb/libs.h"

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
