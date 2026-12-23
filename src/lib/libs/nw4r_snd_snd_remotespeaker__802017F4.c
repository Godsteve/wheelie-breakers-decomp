/* lib/libs/nw4r_snd_snd_remotespeaker__802017F4.c: nw4r_snd_RemoteSpeaker_IsEnabledOutput. Belongs to lib/libs/nw4r_snd_snd_remotespeaker.c, kept apart because its declarations differ from its neighbours'. */
/* 802017F4 size 0x1C guess: WPAD speaker calls, WENC encode, object order */
#include "wb/libs.h"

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
