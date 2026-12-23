/* lib/libs/nw4r_snd_snd_channel__801FD8DC.c: nw4r_snd_Channel_VoiceCallbackFunc. Belongs to lib/libs/nw4r_snd_snd_channel.c, kept apart because its declarations differ from its neighbours'. */
/* 801FD8DC size 0x14C likely: object order, envelope/LFO/voice use */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Called by the voice when it ends without the channel asking for it: the sound data is over, or the voice was
 * taken away. Reports this to the owner of the note and frees the channel. */
extern "C" void nw4r_snd_Channel_VoiceCallbackFunc(Voice* dropVoice, Voice::VoiceCallbackStatus status, void* callbackArg) {
    Channel* self = static_cast<Channel*>(callbackArg);
    Channel::ChannelCallbackStatus channelStatus;

    switch (status) {
    /* translate the reason; only in the first two cases the voice must still be freed */
    case Voice::CALLBACK_STATUS_FINISH_WAVE:
        channelStatus = Channel::CALLBACK_STATUS_FINISH;
        dropVoice->Free();
        break;
    case Voice::CALLBACK_STATUS_CANCEL:
        channelStatus = Channel::CALLBACK_STATUS_CANCEL;
        dropVoice->Free();
        break;
    case Voice::CALLBACK_STATUS_DROP_VOICE:
        channelStatus = Channel::CALLBACK_STATUS_DROP;
        break;
    case Voice::CALLBACK_STATUS_DROP_DSP:
        channelStatus = Channel::CALLBACK_STATUS_DROP;
        break;
    }

    if (self->mCallback != NULL) {
        self->mCallback(self, channelStatus, self->mCallbackData);
    }
    /* tell the owner of the sound data that it is no longer used */
    if (self->findWaveCallback_ != NULL) {
        self->findWaveCallback_->at_0xC(self->mWaveData);
    }

    /* the channel is free again */
    self->mVoice = NULL;
    self->mPauseFlag = false;
    self->mActiveFlag = false;
    self->mAllocFlag = false;
    ChannelManager::GetInstance().Free(self);
}
