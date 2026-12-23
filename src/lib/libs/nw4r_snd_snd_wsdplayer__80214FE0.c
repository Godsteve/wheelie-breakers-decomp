/* lib/libs/nw4r_snd_snd_wsdplayer__80214FE0.c: nw4r_snd_WsdPlayer_InitParam. Belongs to lib/libs/nw4r_snd_snd_wsdplayer.c, kept apart because its declarations differ from its neighbours'. */
/* 80214FE0 size 0xA8 likely: vtable 802A3518, object order */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Resets the player before a new wave sound. The callback is used to start its note. */
extern "C" void nw4r_snd_WsdPlayer_InitParam(WsdPlayer* self, int voices, const WsdPlayer::WsdCallback* callback, u32 callbackArg) {
    self->BasicPlayer::InitParam();

    self->mStartedFlag = false;
    self->mPauseFlag = false;
    self->mReleasePriorityFixFlag = false;
    self->mPanRange = 1.0f;
    self->mVoiceOutCount = voices;
    self->mPriority = WsdPlayer::DEFAULT_PRIORITY;
    self->mCallback = callback;
    self->mCallbackData = callbackArg;
    /* no sound data yet; neutral settings */
    self->mWsdData = NULL;
    self->mWsdIndex = -1;

    self->mWaveSoundInfo.pitch = 1.0f;
    /* 64 is the middle */
    self->mWaveSoundInfo.pan = 64;
    self->mWaveSoundInfo.surroundPan = 0;
    self->mWaveSoundInfo.fxSendA = 0;
    self->mWaveSoundInfo.fxSendB = 0;
    self->mWaveSoundInfo.fxSendC = 0;
    self->mWaveSoundInfo.mainSend = 127;

    self->mLfoParam.Init();
    /* no note is playing */
    self->mWavePlayFlag = false;
    self->mChannel = NULL;
}
