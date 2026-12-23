/* lib/libs/nw4r_snd_snd_basicsound__801FC5EC.c: nw4r_snd_BasicSound_Shutdown. Belongs to lib/libs/nw4r_snd_snd_basicsound.c, kept apart because its declarations differ from its neighbours'. */
/* 801FC5EC size 0x16C likely: vtable 802A2E60, object order, behaviour */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Ends a sound and takes the sound object out of everything that knows it: handles, sound player, player heap
 * and 3D data. */
extern "C" void nw4r_snd_BasicSound_Shutdown(BasicSound* self) {
    BasicPlayer& player = self->GetBasicPlayer();

    if (player.IsActive()) {
        /* after a fade-out no rest of the sound may be heard */
        if (self->mFadeOutFlag) {
            player.SetVolume(0.0f);
        }
        player.Stop();
    }

    /* the object no longer stands for a sound */
    self->mId = BasicSound::INVALID_ID;
    self->GetBasicPlayer().SetId(BasicSound::INVALID_ID);

    /* handles of the game lose their sound */
    if (self->mGeneralHandle != NULL) {
        self->mGeneralHandle->DetachSound();
    }
    if (self->mTempGeneralHandle != NULL) {
        self->mTempGeneralHandle->DetachSound();
    }
    if (self->IsAttachedTempSpecialHandle()) {
        self->DetachTempSpecialHandle();
    }

    /* give back memory and the place in the sound players */
    if (self->mHeap != NULL) {
        self->mSoundPlayer->detail_FreePlayerHeap(self);
    }
    if (self->mSoundPlayer != NULL) {
        self->mSoundPlayer->detail_RemoveSound(self);
    }
    if (self->mExtSoundPlayer != NULL) {
        self->mExtSoundPlayer->RemoveSound(self);
    }
    /* free the data for the 3D position */
    if (self->ambient_.argAllocaterCallback != NULL) {
        self->ambient_.argAllocaterCallback->detail_FreeAmbientArg(self->ambient_.arg, self);
        self->ambient_.arg = NULL;
    }

    self->mStartedFlag = false;
    self->mFadeOutFlag = false;
}
