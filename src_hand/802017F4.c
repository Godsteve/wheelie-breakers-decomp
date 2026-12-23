/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Tells whether the speaker of this remote is ready and may be used. */
extern "C" bool nw4r_snd_RemoteSpeaker_IsEnabledOutput(const RemoteSpeaker* self) {
    if (!self->mInitFlag) {
        return false;
    }
    return self->mEnableFlag;
}
