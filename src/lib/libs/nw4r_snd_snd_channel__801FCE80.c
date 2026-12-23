/* lib/libs/nw4r_snd_snd_channel__801FCE80.c: nw4r_snd_Channel_Update. Belongs to lib/libs/nw4r_snd_snd_channel.c, kept apart because its declarations differ from its neighbours'. */
/* 801FCE80 size 0x79C likely: object order, envelope/LFO/voice use */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Calculates volume, pitch and position of a playing note and passes them to its voice. periodic also moves the
 * volume curve, the pitch slide and the slow oscillation on by 3 ms. A released note that has become silent is
 * stopped. */
extern "C" void nw4r_snd_Channel_Update(Channel* self, bool periodic) {
    if (!self->mActiveFlag) {
        return;
    }
    if (self->mPauseFlag) {
        periodic = false;
    }

    f32 lfoValue = self->mLfo.GetValue();
    self->mSilenceVolume.Update();

    /* volume without the volume curve of the note */
    f32 volume = 1.0f;
    volume *= self->mInitVolume;
    volume *= self->mUserVolume;
    volume *= self->mSilenceVolume.GetValue() / static_cast<f32>(Channel::SILENCE_VOLUME_MAX);

    /* volume curve and oscillation at the start of this step */
    f32 veInitVolume = 1.0f;
    veInitVolume *= Util::CalcVolumeRatio(self->mEnvelope.GetValue());
    if (self->mLfoTarget == Channel::LFO_TARGET_VOLUME) {
        veInitVolume *= Util::CalcVolumeRatio(6.0f * lfoValue);
    }

    /* the note was released: stop it when it cannot be heard any more */
    if (self->mEnvelope.GetStatus() == EnvGenerator::STATUS_RELEASE) {
        if (self->mCallback != NULL) {
            if (veInitVolume == 0.0f) {
                self->StopInline();
                return;
            }
        } else if (volume * veInitVolume == 0.0f) {
            self->StopInline();
            return;
        }
    }

    /* pitch in half tones, relative to the key the sound was recorded with */
    f32 cent = 0.0f;
    cent += self->mKey - self->mOriginalKey;
    cent += self->GetSweepValue();
    cent += self->mUserPitch;
    if (self->mLfoTarget == Channel::LFO_TARGET_PITCH) {
        cent += lfoValue;
    }

    f32 pitchRatio = 1.0f;
    pitchRatio *= self->mTune;
    pitchRatio *= self->mUserPitchRatio;
    f32 pitch = Util::CalcPitchRatio(static_cast<int>(256.0f * cent));
    pitch *= pitchRatio;

    /* position left/right, then front/back */
    f32 pan = 0.0f;
    pan += self->mInitPan;
    pan += self->mUserPan;
    if (self->mLfoTarget == Channel::LFO_TARGET_PAN) {
        pan += lfoValue;
    }

    f32 surroundPan = 0.0f;
    surroundPan += self->mInitSurroundPan;
    surroundPan += self->mUserSurroundPan;

    /* filters and output amounts */
    f32 lpfFreq = 1.0f;
    lpfFreq += self->mUserLpfFreq;

    int remoteFilter = 0;
    remoteFilter += self->mRemoteFilter;

    f32 mainOutVolume = 1.0f;
    mainOutVolume *= self->mMainOutVolume;

    f32 mainSend = 0.0f;
    mainSend += self->mMainSend;

    f32 fxSend[AUX_BUS_NUM];
    for (int i = 0; i < AUX_BUS_NUM; i++) {
        fxSend[i] = 0.0f;
        fxSend[i] += self->mFxSend[i];
    }

    f32 remoteOutVolume[WPAD_MAX_CONTROLLERS];
    f32 remoteSend[WPAD_MAX_CONTROLLERS];
    f32 remoteFxSend[WPAD_MAX_CONTROLLERS];
    for (int i = 0; i < WPAD_MAX_CONTROLLERS; i++) {
        remoteOutVolume[i] = 1.0f;
        remoteOutVolume[i] *= self->mRemoteOutVolume[i];
        remoteSend[i] = 0.0f;
        remoteSend[i] += self->mRemoteSend[i];
        remoteFxSend[i] = 0.0f;
        remoteFxSend[i] += self->mRemoteFxSend[i];
    }

    /* move the time-dependent values on by 3 ms */
    if (periodic) {
        if (self->mAutoSweep) {
            self->UpdateSweepInline(3);
        }
        self->mLfo.Update(3);
        self->mEnvelope.Update(3);
    }

    /* volume at the end of this step; the voice moves smoothly to it */
    f32 nextLfoValue = self->mLfo.GetValue();

    f32 veTargetVolume = 1.0f;
    veTargetVolume *= Util::CalcVolumeRatio(self->mEnvelope.GetValue());
    if (self->mLfoTarget == Channel::LFO_TARGET_VOLUME) {
        veTargetVolume *= Util::CalcVolumeRatio(6.0f * nextLfoValue);
    }

    /* pass on the results */
    if (self->mVoice != NULL) {
        self->mVoice->SetPanMode(self->mPanMode);
        self->mVoice->SetPanCurve(self->mPanCurve);
        self->mVoice->SetVolume(volume);
        self->mVoice->SetVeVolume(veTargetVolume, veInitVolume);
        self->mVoice->SetPitch(pitch);
        self->mVoice->SetPan(pan);
        self->mVoice->SetSurroundPan(surroundPan);
        self->mVoice->SetLpfFreq(lpfFreq);
        self->mVoice->SetRemoteFilter(remoteFilter);
        self->mVoice->SetOutputLine(self->mOutputLineFlag);
        self->mVoice->SetMainOutVolume(mainOutVolume);
        self->mVoice->SetMainSend(mainSend);
        for (int i = 0; i < AUX_BUS_NUM; i++) {
            nw4r_snd_Voice_SetFxSend(self->mVoice, static_cast<AuxBus>(i), fxSend[i]);
        }
        for (int i = 0; i < WPAD_MAX_CONTROLLERS; i++) {
            nw4r_snd_Voice_SetRemoteOutVolume(self->mVoice, i, remoteOutVolume[i]);
            nw4r_snd_Voice_SetRemoteSend(self->mVoice, i, remoteSend[i]);
            nw4r_snd_Voice_SetRemoteFxSend(self->mVoice, i, remoteSend[i]); /* sic: remoteFxSend is never used */
        }
    }
}
