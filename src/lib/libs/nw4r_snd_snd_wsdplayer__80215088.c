/* lib/libs/nw4r_snd_snd_wsdplayer__80215088.c: nw4r_snd_WsdPlayer_Prepare. Belongs to lib/libs/nw4r_snd_snd_wsdplayer.c, kept apart because its declarations differ from its neighbours'. */
/* 80215088 size 0x19C likely: vtable 802A3518, object order */
#include "wb/libs.h"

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
