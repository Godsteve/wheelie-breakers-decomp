/* lib/libs/nw4r_snd_snd_strmsound__80210230.c: nw4r_snd_StrmSound_Setup. Belongs to lib/libs/nw4r_snd_snd_strmsound.c, kept apart because its declarations differ from its neighbours'. */
/* 80210230 size 0x7C likely: vtable 802A3460, StrmPlayer at +0x100 */
#include "wb/libs.h"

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
