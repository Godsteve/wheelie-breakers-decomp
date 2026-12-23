/* lib/libs/nw4r_snd_snd_seqtrack__802046CC.c: nw4r_snd_SeqTrack_UpdateChannelParam. Belongs to lib/libs/nw4r_snd_snd_seqtrack.c, kept apart because its declarations differ from its neighbours'. */
/* 802046CC size 0x5C4 likely: vtable 802A3268, object order */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Brings volume, pitch, pan, filter and effects of all sounding notes of the track up to date. Every value is made of
 * up to three parts: what the commands of the sequence have set, what the game has set for this track, and what is set
 * for the whole player. Volumes and pitch factors are multiplied, the others are added. The three volumes set by commands
 * count squared, those set by the game do not. */
extern "C" void nw4r_snd_SeqTrack_UpdateChannelParam(SeqTrack* self) {
    SoundThreadLock lock;
    if (!self->mOpenFlag) {
        lock.Unlock();
        return;
    }
    if (self->mChannelList == NULL) {
        lock.Unlock();
        return;
    }
    f32 volume = 1.0f;
    f32 trackVolume = self->mParserTrackParam.volume.GetValue() / 127.0f;
    f32 trackVolume2 = self->mParserTrackParam.volume2 / 127.0f;
    f32 playerVolume = self->mPlayer->GetParserPlayerParam().volume / 127.0f;
    volume *= trackVolume * trackVolume;
    volume *= trackVolume2 * trackVolume2;
    volume *= playerVolume * playerVolume;
    volume *= self->mExtVolume;
    volume *= self->mPlayer->GetVolume();

    f32 pitch = (self->mParserTrackParam.pitchBend / 128.0f) * self->mParserTrackParam.bendRange; /* in half tones */

    f32 pitchRatio = 1.0f;
    pitchRatio *= self->mPlayer->GetPitch();
    pitchRatio *= self->mExtPitch;

    f32 pan = 0.0f;
    pan += ut::Clamp(self->mParserTrackParam.pan.GetValue() / 63.0f, -1.0f, 1.0f);
    pan *= self->mPanRange;
    pan *= self->mPlayer->GetPanRange();
    pan += self->mExtPan;
    pan += self->mPlayer->GetPan();

    f32 surroundPan = 0.0f;
    surroundPan += ut::Clamp(self->mParserTrackParam.surroundPan.GetValue() / 63.0f, 0.0f, 2.0f);
    surroundPan += self->mExtSurroundPan;
    surroundPan += self->mPlayer->GetSurroundPan();

    f32 lpfFreq = 0.0f;
    lpfFreq += (self->mParserTrackParam.lpfFreq - 64) / 64.0f;
    lpfFreq += self->mExtLpfFreq;
    lpfFreq += self->mPlayer->GetLpfFreq();

    int remoteFilter = 0;
    remoteFilter += self->mPlayer->GetRemoteFilter();

    f32 mainSend = 0.0f;
    mainSend += self->mParserTrackParam.mainSend / 127.0f - 1.0f;
    mainSend += self->mExtMainSend;
    mainSend += self->mPlayer->GetMainSend();

    f32 fxSend[AUX_BUS_NUM];
    for (int i = 0; i < AUX_BUS_NUM; i++) {
        fxSend[i] = 0.0f;
        fxSend[i] += self->mParserTrackParam.fxSend[i] / 127.0f;
        fxSend[i] += self->mExtFxSend[i];
        fxSend[i] += self->mPlayer->GetFxSend(i);
    }

    f32 remoteSend[WPAD_MAX_CONTROLLERS];
    f32 remoteFxSend[WPAD_MAX_CONTROLLERS];
    for (int i = 0; i < WPAD_MAX_CONTROLLERS; i++) {
        remoteSend[i] = 0.0f;
        remoteSend[i] += self->mPlayer->GetRemoteSend(i);
        remoteFxSend[i] = 0.0f;
        remoteFxSend[i] += self->mPlayer->GetRemoteFxSend(i);
    }

    for (Channel* channel = self->mChannelList; channel != NULL; channel = channel->GetNextTrackChannel()) {
        channel->SetUserVolume(volume);
        channel->SetUserPitch(pitch);
        channel->SetUserPitchRatio(pitchRatio);
        channel->SetUserPan(pan);
        channel->SetUserSurroundPan(surroundPan);
        channel->SetUserLpfFreq(lpfFreq);
        channel->SetRemoteFilter(remoteFilter);
        channel->SetOutputLine(self->mPlayer->GetOutputLine());
        channel->SetMainOutVolume(self->mPlayer->GetMainOutVolume());
        channel->SetMainSend(mainSend);
        for (int i = 0; i < AUX_BUS_NUM; i++) {
            channel->SetFxSend(static_cast<AuxBus>(i), fxSend[i]);
        }
        for (int i = 0; i < WPAD_MAX_CONTROLLERS; i++) {
            channel->SetRemoteOutVolume(i, self->mPlayer->GetRemoteOutVolume(i));
            channel->SetRemoteSend(i, remoteSend[i]);
            channel->SetRemoteFxSend(i, remoteFxSend[i]);
        }
        for (int i = 0; i < self->mPlayer->GetVoiceOutCount(); i++) {
            channel->SetVoiceOutParam(i, self->mPlayer->GetTrackParam(i));
        }
        channel->SetLfoParam(self->mParserTrackParam.lfoParam);
        channel->SetLfoTarget(static_cast<Channel::LfoTarget>(self->mParserTrackParam.lfoTarget));
    }
    lock.Unlock();
}
