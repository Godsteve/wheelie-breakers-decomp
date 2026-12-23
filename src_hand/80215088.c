/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Prepares the player for entry index of the given wave sound data. A sound that is still playing is stopped. */
extern "C" bool nw4r_snd_WsdPlayer_Prepare(WsdPlayer* self, const void* wsdData, int index, WsdPlayer::StartOffsetType startType, int startOffset, int voices, const WsdPlayer::WsdCallback* callback, u32 callbackArg) {
    SoundThreadLock lock;

    if (self->mActiveFlag) {
        self->FinishPlayer();
    }
    self->InitParam(voices, callback, callbackArg);

    self->mWsdData = wsdData;
    self->mWsdIndex = index;
    self->mStartOffsetType = startType;
    self->mStartOffset = startOffset;

    /* the player wants to know when sound data is removed from memory */
    DisposeCallbackManager::GetInstance().RegisterDisposeCallback(self);
    self->mActiveFlag = true;
    lock.Unlock();
    return true;
}
