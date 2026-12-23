/* lib/libs/nw4r_snd_snd_wsdplayer__80215884.c: nw4r_snd_WsdPlayer_StartChannel. Belongs to lib/libs/nw4r_snd_snd_wsdplayer.c, kept apart because its declarations differ from its neighbours'. */
/* 80215884 size 0x1B8 likely: vtable 802A3518, object order */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Starts the note of the wave sound at the chosen position. The callback finds the sound data. Returns false
 * when there is no data, when the start lies behind the end, or when no channel is free. */
extern "C" bool nw4r_snd_WsdPlayer_StartChannel(WsdPlayer* self, const WsdPlayer::WsdCallback* callback, u32 callbackArg) {
    SoundThreadLock lock;
    /* priority of the note against all other notes */
    int priority = self->GetChannelPriority() + WsdPlayer::DEFAULT_PRIORITY;

    WaveData waveData;
    WaveSoundNoteInfo noteInfo;
    if (!callback->GetWaveSoundData(&self->mWaveSoundInfo, &noteInfo, &waveData, self->mWsdData, self->mWsdIndex, 0, callbackArg)) {
        lock.Unlock();
        return false;
    }

    /* convert the start position to samples */
    u32 startSample;
    if (self->mStartOffsetType == WsdPlayer::START_OFFSET_TYPE_SAMPLE) {
        startSample = self->mStartOffset;
    } else if (self->mStartOffsetType == WsdPlayer::START_OFFSET_TYPE_MILLISEC) {
        startSample = static_cast<s64>(self->mStartOffset) * waveData.sampleRate / 1000;
    }
    if (startSample > waveData.loopEnd) {
        lock.Unlock();
        return false;
    }

    /* take a channel and give it the volume curve of the sound */
    Channel* channel = Channel::AllocChannel(ut::Min<int>(waveData.channelCount, CHANNEL_MAX), self->GetVoiceOutCount(), priority,
                                             nw4r_snd_WsdPlayer_ChannelCallbackFunc, reinterpret_cast<u32>(self));
    if (channel == NULL) {
        lock.Unlock();
        return false;
    }

    channel->SetAttack(noteInfo.attack);
    channel->SetHold(noteInfo.hold);
    channel->SetDecay(noteInfo.decay);
    channel->SetSustain(noteInfo.sustain);
    channel->SetRelease(noteInfo.release);
    channel->SetReleasePriorityFix(self->mReleasePriorityFixFlag);
    /* -1: no fixed length, the note plays to the end of its data */
    channel->Start(waveData, -1, startSample);
    self->mChannel = channel;
    self->mWavePlayFlag = true;
    lock.Unlock();
    return true;
}
