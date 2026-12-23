/* lib/libs/nw4r_snd_snd_voice_2__80211E18.c: Stop__Q44nw4r3snd6detail5VoiceFv. Belongs to lib/libs/nw4r_snd_snd_voice_2.c, kept apart because its declarations differ from its neighbours'. */
/* 80211E18 size 0xD0 likely: vtable 802A34BC, up to 4x2 AxVoices, dirty flags at +0xA2 */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Stops the voice. It keeps its hardware voices and can be started again. */
extern "C" void Stop__Q44nw4r3snd6detail5VoiceFv(Voice* self) {
    if (self->mIsStarted) {
        self->StopAllAxVoice();
        self->mIsStarted = false;
    }
    self->mIsPausing = false;
    self->mIsPause = false;
    self->mIsStarting = false;
}
