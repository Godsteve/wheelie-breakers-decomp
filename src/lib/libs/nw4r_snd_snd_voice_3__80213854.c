/* lib/libs/nw4r_snd_snd_voice_3__80213854.c: InvalidateWaveData__Q44nw4r3snd6detail5VoiceFPCvPCv. Belongs to lib/libs/nw4r_snd_snd_voice_3.c, kept apart because its declarations differ from its neighbours'. */
/* 80213854 size 0x14C likely: vtable 802A34BC, up to 4x2 AxVoices, dirty flags at +0xA2 */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Stops the voice and clears everything that belongs to playing and pausing. */
inline void StopVoice(Voice* voice) {
    if (voice->mIsStarted) {
        voice->StopAllAxVoice();
        voice->mIsStarted = false;
    }
    voice->mIsPausing = false;
    voice->mIsPause = false;
    voice->mIsStarting = false;
}
/* The wave data between start and end is going to be removed from memory. If this voice plays from there it is stopped
 * at once, and its owner is told. All voices of a channel play the same data, so looking at the first one is enough. */
extern "C" void InvalidateWaveData__Q44nw4r3snd6detail5VoiceFPCvPCv(Voice* self, const void* start, const void* end) {
    bool isUsed = false;
    for (int i = 0; i < self->mChannelCount; i++) {
        AxVoice* axVoice = self->mAxVoice[i][0];
        if (axVoice != NULL && axVoice->IsDataAddressCoverd(start, end)) {
            isUsed = true;
            break;
        }
    }
    if (isUsed) {
        StopVoice(self);
        if (self->mCallback != NULL) {
            self->mCallback(self, Voice::CALLBACK_STATUS_CANCEL, self->mCallbackArg);
        }
    }
}
