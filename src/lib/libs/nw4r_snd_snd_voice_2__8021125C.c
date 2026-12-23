/* lib/libs/nw4r_snd_snd_voice_2__8021125C.c: nw4r_snd_Voice_InitParam. Belongs to lib/libs/nw4r_snd_snd_voice_2.c, kept apart because its declarations differ from its neighbours'. */
/* 8021125C size 0xA8 likely: vtable 802A34BC, up to 4x2 AxVoices, dirty flags at +0xA2 */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r::snd;
using namespace nw4r::snd::detail;
using namespace nw4r;

/* Gives a voice neutral start values. channels is the number of channels of the sound, voices the number of DSP
 * voices for each channel. */
extern "C" void nw4r_snd_Voice_InitParam(Voice* self, int channels, int voices, Voice::VoiceCallback callback, void* arg) {
    self->mChannelCount = channels;
    self->mVoiceOutCount = voices;
    self->mCallback = callback;
    self->mCallbackArg = arg;

    self->mSyncFlag = 0;
    self->mIsPause = false;
    self->mIsPausing = false;
    self->mIsStarted = false;
    self->ignoreVoicePitch_ = false;

    /* volume, filter and position */
    self->mVolume = 1.0f;
    self->mVeInitVolume = 0.0f;
    self->mVeTargetVolume = 1.0f;
    self->mLpfFreq = 1.0f;
    self->mPan = 0.0f;
    self->mSurroundPan = 0.0f;
    /* outputs: TV, effect buses and the four remotes */
    self->mOutputLineFlag = OUTPUT_LINE_MAIN;
    self->mMainOutVolume = 1.0f;
    self->mMainSend = 1.0f;

    for (int i = 0; i < AUX_BUS_NUM; i++) {
        self->mFxSend[i] = 0.0f;
    }

    for (int i = 0; i < WPAD_MAX_CONTROLLERS; i++) {
        self->mRemoteOutVolume[i] = 1.0f;
        self->mRemoteSend[i] = 1.0f;
        self->mRemoteFxSend[i] = 0.0f;
    }

    /* pitch and mixing rules */
    self->mPitch = 1.0f;
    self->mRemoteFilter = 0;
    self->mPanMode = PAN_MODE_DUAL;
    self->mPanCurve = PAN_CURVE_SQRT;
}
