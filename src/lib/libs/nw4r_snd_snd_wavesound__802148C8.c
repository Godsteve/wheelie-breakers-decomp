/* lib/libs/nw4r_snd_snd_wavesound__802148C8.c: nw4r_snd_WaveSound_Prepare. Belongs to lib/libs/nw4r_snd_snd_wavesound.c, kept apart because its declarations differ from its neighbours'. */
/* 802148C8 size 0xA0 likely: vtable 802A34E0, WsdPlayer at +0x100 */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Makes the sound ready to play entry index of the given wave sound data. Returns false when the player
 * refuses. */
extern "C" bool nw4r_snd_WaveSound_Prepare(WaveSound* self, const void* wsdData, int index, WsdPlayer::StartOffsetType startType, int startOffset, const WsdPlayer::WsdCallback* callback, u32 callbackArg) {
    self->InitParam();
    if (!self->mWsdPlayer.Prepare(wsdData, index, startType, startOffset, self->GetVoiceOutCount(), callback, callbackArg)) {
        return false;
    }
    self->mPreparedFlag = true;
    return true;
}
