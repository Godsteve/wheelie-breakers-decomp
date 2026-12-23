/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Stops the channel at once, reports it to the owner of the note and gives the channel back. */
extern "C" void nw4r_snd_Channel_Stop(Channel* self) {
    if (self->mVoice == NULL) {
        return;
    }

    self->mVoice->Stop();
    self->mVoice->Free();
    self->mVoice = NULL;
    self->mPauseFlag = false;
    self->mActiveFlag = false;

    if (self->mCallback != NULL) {
        self->mCallback(self, Channel::CALLBACK_STATUS_STOPPED, self->mCallbackData);
    }
    /* tell the owner of the sound data that it is no longer used */
    if (self->findWaveCallback_ != NULL) {
        self->findWaveCallback_->at_0xC(self->mWaveData);
    }
    if (self->mAllocFlag) {
        self->mAllocFlag = false;
        ChannelManager::GetInstance().Free(self);
    }
}
