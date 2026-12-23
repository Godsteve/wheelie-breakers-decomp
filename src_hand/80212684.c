/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r::snd;
using namespace nw4r::snd::detail;
using namespace nw4r;

/* Lets all DSP voices of one channel stop at the given sample. */
extern "C" void nw4r_snd_Voice_StopAtPoint(Voice* self, int channel, const void* base, u32 samples) {
    for (int i = 0; i < self->mVoiceOutCount; i++) {
        AxVoice* axVoice = self->mAxVoice[channel][i];
        if (axVoice != NULL) {
            axVoice->StopAtPoint(base, samples);
        }
    }
}
