/* lib/libs/nw4r_snd_snd_channel__801FCD58.c: nw4r_snd_Channel_InitParam. Belongs to lib/libs/nw4r_snd_snd_channel.c, kept apart because its declarations differ from its neighbours'. */
/* 801FCD58 size 0x128 likely: object order, envelope/LFO/voice use */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Gives a channel neutral start values before it plays a note. The callback reports the end of the note. */
extern "C" void nw4r_snd_Channel_InitParam(Channel* self, Channel::ChannelCallback callback, u32 callbackArg) {
    self->mNextLink = NULL;
    self->mCallback = callback;
    self->mCallbackData = callbackArg;
    self->findWaveCallback_ = NULL;
    self->mWaveData = 0;
    /* state flags */
    self->mPauseFlag = false;
    self->mAutoSweep = true;
    self->mReleasePriorityFixFlag = false;
    self->mIgnoreNoteOffFlag = false;
    self->mLength = 0;
    /* pitch, volume and position of the note */
    self->mKey = Channel::KEY_INIT;
    self->mOriginalKey = Channel::ORIGINAL_KEY_INIT;
    self->mInitVolume = 1.0f;
    self->mInitPan = 0.0f;
    self->mInitSurroundPan = 0.0f;
    self->mTune = 1.0f;
    /* values that are changed while the note plays */
    self->mUserVolume = 1.0f;
    self->mUserPitch = 0.0f;
    self->mUserPitchRatio = 1.0f;
    self->mUserPan = 0.0f;
    self->mUserSurroundPan = 0.0f;
    self->mUserLpfFreq = 0.0f;
    self->mRemoteFilter = 0;
    /* outputs: TV, effect buses and the four remotes */
    self->mOutputLineFlag = OUTPUT_LINE_MAIN;
    self->mMainOutVolume = 1.0f;
    self->mMainSend = 0.0f;
    for (int i = 0; i < AUX_BUS_NUM; i++) {
        self->mFxSend[i] = 0.0f;
    }
    for (int i = 0; i < WPAD_MAX_CONTROLLERS; i++) {
        self->mRemoteOutVolume[i] = 1.0f;
        self->mRemoteSend[i] = 0.0f;
        self->mRemoteFxSend[i] = 0.0f;
    }
    self->mSilenceVolume.InitValue(Channel::SILENCE_VOLUME_MAX);
    /* no pitch slide, volume curve and slow oscillation at their start */
    self->mSweepPitch = 0.0f;
    self->mSweepLength = 0;
    self->mSweepCounter = 0;
    self->mEnvelope.Init(EnvGenerator::VOLUME_INIT);
    self->mLfo.GetParam().Init();
    self->mLfoTarget = Channel::LFO_TARGET_PITCH;
    self->mPanMode = PAN_MODE_DUAL;
    self->mPanCurve = PAN_CURVE_SQRT;
    self->mAlternateAssignId = 0;
}
