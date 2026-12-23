/* lib/libs/nw4r_snd_snd_basicsound__801FB6CC.c: nw4r_snd_BasicSound_Stop. Belongs to lib/libs/nw4r_snd_snd_basicsound.c, kept apart because its declarations differ from its neighbours'. */
/* 801FB6CC size 0x1E8 likely: vtable 802A2E60, object order, behaviour */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Stops the sound, with a fade-out over the given number of frames. It stops at once when frames is 0 or when
 * nothing is audible anyway. */
extern "C" void nw4r_snd_BasicSound_Stop(BasicSound* self, int frames) {
    BasicPlayer& player = self->GetBasicPlayer();

    if (frames == 0 || !player.IsActive() || !player.IsStarted() || player.IsPause()) {
        self->Shutdown();
        return;
    }

    /* a sound that is already quieter needs less time */
    int fadeFrames = frames * self->mFadeVolume.GetValue();
    self->mFadeVolume.SetTarget(0.0f, fadeFrames);

    /* a fading sound may be replaced first */
    self->UpdatePlayerPriority(0);
    self->mAutoStopFlag = false;
    self->pausePhase_ = BasicSound::PAUSE_NONE;
    self->resumePending_ = false;
    self->mFadeOutFlag = true;
}
