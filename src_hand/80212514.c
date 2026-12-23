/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r::snd;
using namespace nw4r::snd::detail;
using namespace nw4r;

/* Sets the loop start for all DSP voices of one channel. */
extern "C" void nw4r_snd_Voice_SetLoopStart(Voice* self, int channel, const void* base, u32 samples) {
    for (int i = 0; i < self->mVoiceOutCount; i++) {
        AxVoice* axVoice = self->mAxVoice[channel][i];
        if (axVoice != NULL) {
            axVoice->SetLoopStart(base, samples);
        }
    }
}
