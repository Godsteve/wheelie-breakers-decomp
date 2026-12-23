/* lib/libs/nw4r_snd_snd_basicsound__801FB570.c: nw4r_snd_BasicSound_InitParam. Belongs to lib/libs/nw4r_snd_snd_basicsound.c, kept apart because its declarations differ from its neighbours'. */
/* 801FB570 size 0x144 likely: vtable 802A2E60, object order, behaviour */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Resets a sound object before it plays a new sound. Clears all flags, counters and fades and sets neutral
 * volume, pitch and position. */
extern "C" void nw4r_snd_BasicSound_InitParam(BasicSound* self) {
    self->pausePhase_ = BasicSound::PAUSE_NONE;
    self->resumePending_ = false;
    self->mStartFlag = false;
    self->mStartedFlag = false;
    self->mAutoStopFlag = false;
    self->mFadeOutFlag = false;
    self->mAutoStopCounter = 0;
    self->mUpdateCounter = 0;

    /* start at silence and reach full volume after one frame */
    self->mFadeVolume.InitValue(0.0f);
    self->mPauseFadeVolume.InitValue(1.0f);
    self->mFadeVolume.SetTarget(1.0f, 1);

    /* values the game can change */
    self->mInitVolume = 1.0f;
    self->mExtPitch = 1.0f;
    self->mExtPan = 0.0f;
    self->mExtSurroundPan = 0.0f;
    self->mExtMoveVolume.InitValue(1.0f);
    self->mLpfFreq = 0.0f;
    /* the sound player decides where the sound goes; without one it is the TV */
    self->mOutputLineFlag = self->mSoundPlayer != NULL ? self->mSoundPlayer->GetOutputLine() : OUTPUT_LINE_MAIN;
    self->mMainOutVolume = 1.0f;
    self->mMainSend = 0.0f;
    for (int i = 0; i < AUX_BUS_NUM; i++) {
        self->mFxSend[i] = 0.0f;
    }
    for (int i = 0; i < WPAD_MAX_CONTROLLERS; i++) {
        self->mRemoteOutVolume[i] = 1.0f;
    }

    /* values from the 3D position */
    self->mAmbientParam.volume = 1.0f;
    self->mAmbientParam.pitch = 1.0f;
    self->mAmbientParam.pan = 0.0f;
    self->mAmbientParam.surroundPan = 0.0f;
    self->mAmbientParam.fxSend = 0.0f;
    self->mAmbientParam.lpf = 0.0f;
    self->mAmbientParam.priority = 0;
}
