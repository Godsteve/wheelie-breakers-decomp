/* lib/libs/nw4r_snd_snd_basicsound__801FC254.c: nw4r_snd_BasicSound_UpdateParam. Belongs to lib/libs/nw4r_snd_snd_basicsound.c, kept apart because its declarations differ from its neighbours'. */
/* 801FC254 size 0x398 likely: vtable 802A2E60, object order, behaviour */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Combines all values that influence a sound and passes them to its player. Volume and pitch are multiplied,
 * positions and effect amounts are added. */
extern "C" void nw4r_snd_BasicSound_UpdateParam(BasicSound* self) {
    /* volume: sound, sound player, game, fades, 3D position and actor */
    f32 volume = 1.0f;
    volume *= self->mInitVolume;
    volume *= self->mSoundPlayer->GetVolume();
    volume *= self->mExtMoveVolume.GetValue();
    volume *= self->mFadeVolume.GetValue();
    volume *= self->mPauseFadeVolume.GetValue();
    volume *= self->mAmbientParam.volume;
    volume *= self->actorValues_.volume;

    /* position left/right and front/back */
    f32 pan = 0.0f;
    pan += self->mExtPan;
    pan += self->mAmbientParam.pan;
    pan += self->actorValues_.pan;

    f32 surroundPan = 0.0f;
    surroundPan += self->mExtSurroundPan;
    surroundPan += self->mAmbientParam.surroundPan;

    /* pitch */
    f32 pitch = 1.0f;
    pitch *= self->mExtPitch;
    pitch *= self->mAmbientParam.pitch;
    pitch *= self->actorValues_.pitch;

    /* low-pass filter */
    f32 lpfFreq = self->mLpfFreq;
    lpfFreq += self->mAmbientParam.lpf;
    lpfFreq += self->mSoundPlayer->GetLpfFreq();

    int outputLineFlag = self->mOutputLineFlag;

    /* volume on the TV, then on each of the four remotes */
    f32 mainOutVolume = 1.0f;
    mainOutVolume *= self->mMainOutVolume;
    mainOutVolume *= self->mSoundPlayer->GetMainOutVolume();

    f32 remoteOutVolume[WPAD_MAX_CONTROLLERS];
    for (int i = 0; i < WPAD_MAX_CONTROLLERS; i++) {
        remoteOutVolume[i] = 1.0f;
        remoteOutVolume[i] *= self->mSoundPlayer->detail_GetRemoteOutVolume(i);
        remoteOutVolume[i] *= self->mRemoteOutVolume[i];
    }

    /* amount for the direct output and for each effect bus */
    f32 mainSend = 0.0f;
    mainSend += self->mMainSend;
    mainSend += self->mSoundPlayer->GetMainSend();

    f32 fxSend[AUX_BUS_NUM];
    for (int i = 0; i < AUX_BUS_NUM; i++) {
        fxSend[i] = 0.0f;
        fxSend[i] += self->mFxSend[i];
        fxSend[i] += self->mSoundPlayer->GetFxSend(i);
    }
    /* the 3D effect amount goes to the first bus only */
    fxSend[0] += self->mAmbientParam.fxSend;

    /* pass on the results */
    BasicPlayer& player = self->GetBasicPlayer();
    player.SetVolume(volume);
    player.SetPan(pan);
    player.SetSurroundPan(surroundPan);
    player.SetPitch(pitch);
    player.SetLpfFreq(lpfFreq);
    player.SetOutputLine(outputLineFlag);
    player.SetMainOutVolume(mainOutVolume);
    for (int i = 0; i < WPAD_MAX_CONTROLLERS; i++) {
        player.SetRemoteOutVolume(i, remoteOutVolume[i]);
    }
    player.SetMainSend(mainSend);
    for (int i = 0; i < AUX_BUS_NUM; i++) {
        player.SetFxSend(i, fxSend[i]);
    }
}
