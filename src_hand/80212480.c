/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Tells all hardware voices of one channel how the ADPCM decoder has to continue when the sound jumps back to the
 * start of its loop. */
extern "C" void SetAdpcmLoop__Q44nw4r3snd6detail5VoiceFiPCQ44nw4r3snd6detail14AdpcmLoopParam(Voice* self, int channel, const AdpcmLoopParam* param) {
    for (int i = 0; i < self->mVoiceOutCount; i++) {
        AxVoice* axVoice = self->mAxVoice[channel][i];
        if (axVoice != NULL) {
            axVoice->SetAdpcmLoop(param);
        }
    }
}
