/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Resets the sound and takes the buffers for the stream. Each bit in trackFlags stands for one track. */
extern "C" StrmPlayer::SetupResult nw4r_snd_StrmSound_Setup(StrmSound* self, StrmBufferPool* bufferPool, int channels, u16 trackFlags) {
    self->InitParam();
    return self->mStrmPlayer.Setup(bufferPool, channels, trackFlags, self->GetVoiceOutCount());
}
