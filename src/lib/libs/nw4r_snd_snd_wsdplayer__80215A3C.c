/* lib/libs/nw4r_snd_snd_wsdplayer__80215A3C.c: nw4r_snd_WsdPlayer_UpdateChannel. Belongs to lib/libs/nw4r_snd_snd_wsdplayer.c, kept apart because its declarations differ from its neighbours'. */
/* 80215A3C size 0x474 likely: vtable 802A3518, object order */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Combines the values of the player with the settings of the wave sound and passes them to the channel. */
extern "C" void nw4r_snd_WsdPlayer_UpdateChannel(WsdPlayer* self) {
    SoundThreadLock lock;

    if (self->mChannel == NULL) {
        lock.Unlock();
        return;
    }

    /* volume and pitch are multiplied */
    f32 volume = 1.0f;
    volume *= self->GetVolume();

    f32 pitchRatio = 1.0f;
    pitchRatio *= self->GetPitch();
    pitchRatio *= self->mWaveSoundInfo.pitch;

    /* position left/right: 64 is the middle, 0 is fully left and 127 fully right */
    f32 pan = 0.0f;
    if (self->mWaveSoundInfo.pan <= 1) {
        pan += (self->mWaveSoundInfo.pan - 63) / 63.0f;
    } else {
        pan += (self->mWaveSoundInfo.pan - 64) / 63.0f;
    }
    pan *= self->GetPanRange();
    pan += self->GetPan();

    /* position front/back; the setting of the sound is added twice, once here and once just below */
    f32 surroundPan = 0.0f;
    if (self->mWaveSoundInfo.surroundPan <= 1) {
        surroundPan += (self->mWaveSoundInfo.surroundPan + 1) / 63.0f;
    } else {
        surroundPan += self->mWaveSoundInfo.surroundPan / 63.0f;
    }
    surroundPan += self->mWaveSoundInfo.surroundPan / 64.0f;
    surroundPan += self->GetSurroundPan();

    /* filters and output amounts */
    f32 lpfFreq = 0.0f;
    lpfFreq += self->GetLpfFreq();

    int remoteFilter = 0;
    remoteFilter += self->GetRemoteFilter();

    f32 mainSend = 0.0f;
    mainSend += (self->mWaveSoundInfo.mainSend / 127.0f) - 1.0f;
    mainSend += self->GetMainSend();

    u8 infoSend[AUX_BUS_NUM];
    infoSend[AUX_A] = self->mWaveSoundInfo.fxSendA;
    infoSend[AUX_B] = self->mWaveSoundInfo.fxSendB;
    infoSend[AUX_C] = self->mWaveSoundInfo.fxSendC;

    f32 fxSend[AUX_BUS_NUM];
    for (int i = 0; i < AUX_BUS_NUM; i++) {
        fxSend[i] = 0.0f;
        fxSend[i] += infoSend[i] / 127.0f;
        fxSend[i] += self->GetFxSend(i);
    }

    f32 remoteSend[WPAD_MAX_CONTROLLERS];
    f32 remoteFxSend[WPAD_MAX_CONTROLLERS];
    for (int i = 0; i < WPAD_MAX_CONTROLLERS; i++) {
        remoteSend[i] = 0.0f;
        remoteSend[i] += self->GetRemoteSend(i);
        remoteFxSend[i] = 0.0f;
        remoteFxSend[i] += self->GetRemoteFxSend(i);
    }

    /* pass on the results */
    self->mChannel->SetPanMode(self->GetPanMode());
    self->mChannel->SetPanCurve(self->GetPanCurve());
    self->mChannel->SetUserVolume(volume);
    self->mChannel->SetUserPitchRatio(pitchRatio);
    self->mChannel->SetUserPan(pan);
    self->mChannel->SetUserSurroundPan(surroundPan);
    self->mChannel->SetUserLpfFreq(lpfFreq);
    self->mChannel->SetRemoteFilter(remoteFilter);
    self->mChannel->SetOutputLine(self->GetOutputLine());
    self->mChannel->SetMainOutVolume(self->GetMainOutVolume());
    self->mChannel->SetMainSend(mainSend);
    for (int i = 0; i < AUX_BUS_NUM; i++) {
        self->mChannel->SetFxSend(static_cast<AuxBus>(i), fxSend[i]);
    }
    for (int i = 0; i < WPAD_MAX_CONTROLLERS; i++) {
        self->mChannel->SetRemoteOutVolume(i, self->GetRemoteOutVolume(i));
        self->mChannel->SetRemoteSend(i, remoteSend[i]);
        self->mChannel->SetRemoteFxSend(i, remoteFxSend[i]);
    }
    for (int i = 0; i < self->GetVoiceOutCount(); i++) {
        /* own values for each output voice */
        self->mChannel->SetVoiceOutParam(i, self->GetTrackParam(i));
    }
    self->mChannel->SetLfoParam(self->mLfoParam);
    lock.Unlock();
}
