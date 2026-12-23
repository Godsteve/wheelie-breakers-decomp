/* lib/libs/nw4r_snd_snd_voice_2__80212128.c: nw4r_snd_Voice_SetOutputLineFlag. Belongs to lib/libs/nw4r_snd_snd_voice_2.c, kept apart because its declarations differ from its neighbours'. */
/* 80212128 size 0x20 likely: vtable 802A34BC, up to 4x2 AxVoices, dirty flags at +0xA2 */
#include "wb/libs.h"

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
