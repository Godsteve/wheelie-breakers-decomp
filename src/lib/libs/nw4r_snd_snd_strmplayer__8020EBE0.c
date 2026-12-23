/* lib/libs/nw4r_snd_snd_strmplayer__8020EBE0.c: nw4r_snd_StrmPlayer_UpdateVoiceParam. Belongs to lib/libs/nw4r_snd_snd_strmplayer.c, kept apart because its declarations differ from its neighbours'. */
/* 8020EBE0 size 0x378 likely: vtable 802A33E8, object order */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Passes volume, pitch, pan, filter and effects of one track on to its voice. Volume and pan are made of what is set
 * for the whole player, what the stream file says about the track, and what the game has set for the track. The other
 * values come from the player alone. */
extern "C" void nw4r_snd_StrmPlayer_UpdateVoiceParam(StrmPlayer* self, StrmPlayer::StrmTrack* track) {
    if (!track->activeFlag) {
        return;
    }

    f32 volume = 1.0f;
    volume *= self->GetVolume();
    volume *= track->info.volume / 127.0f;
    volume *= track->volume;

    f32 pitchRatio = 1.0f;
    pitchRatio *= self->GetPitch();

    /* in the file 64 is the middle, 0 fully left and 127 fully right; 1 and 2 give the same place */
    f32 pan = 0.0f;
    pan += self->GetPan();
    if (track->info.pan <= 1) {
        pan += (track->info.pan - 63) / 63.0f;
    } else {
        pan += (track->info.pan - 64) / 63.0f;
    }
    pan += track->pan;

    f32 surroundPan = 0.0f;
    surroundPan += self->GetSurroundPan();

    f32 lpfFreq = 1.0f; /* the filter is open */
    lpfFreq += self->GetLpfFreq();

    int remoteFilter = 0;
    remoteFilter += self->GetRemoteFilter();

    f32 mainSend = 0.0f;
    mainSend += self->GetMainSend();

    f32 fxSend[AUX_BUS_NUM];
    for (int i = 0; i < AUX_BUS_NUM; i++) {
        fxSend[i] = 0.0f;
        fxSend[i] += self->GetFxSend(i);
    }

    f32 remoteOutVolume[WPAD_MAX_CONTROLLERS];
    f32 remoteSend[WPAD_MAX_CONTROLLERS];
    f32 remoteFxSend[WPAD_MAX_CONTROLLERS];
    for (int i = 0; i < WPAD_MAX_CONTROLLERS; i++) {
        remoteOutVolume[i] = self->GetRemoteOutVolume(i);
        remoteSend[i] = 0.0f;
        remoteSend[i] += self->GetRemoteSend(i);
        remoteFxSend[i] = 0.0f;
        remoteFxSend[i] += self->GetRemoteFxSend(i);
    }

    /* the voice can be taken away at any time by an interrupt */
    ut::InterruptState lock = ut::LockInterrupts();
    Voice* voice = track->voice;
    if (voice != NULL) {
        voice->SetVolume(volume);
        voice->SetPitch(pitchRatio);
        voice->SetPan(pan);
        voice->SetSurroundPan(surroundPan);
        voice->SetLpfFreq(lpfFreq);
        voice->SetRemoteFilter(remoteFilter);
        voice->SetOutputLine(self->GetOutputLine());
        voice->SetMainOutVolume(self->GetMainOutVolume());
        voice->SetMainSend(mainSend);
        for (int i = 0; i < AUX_BUS_NUM; i++) {
            voice->SetFxSend(static_cast<AuxBus>(i), fxSend[i]);
        }
        for (int i = 0; i < WPAD_MAX_CONTROLLERS; i++) {
            voice->SetRemoteOutVolume(i, remoteOutVolume[i]);
            voice->SetRemoteSend(i, remoteSend[i]);
            voice->SetRemoteFxSend(i, remoteFxSend[i]);
        }
        for (int i = 0; i < self->mVoiceOutCount; i++) {
            voice->SetVoiceOutParam(i, self->GetTrackParam(i));
        }
    }
    lock.Unlock();
}
