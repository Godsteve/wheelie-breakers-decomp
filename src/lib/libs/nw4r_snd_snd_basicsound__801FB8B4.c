/* lib/libs/nw4r_snd_snd_basicsound__801FB8B4.c: nw4r_snd_BasicSound_Pause. Belongs to lib/libs/nw4r_snd_snd_basicsound.c, kept apart because its declarations differ from its neighbours'. */
/* 801FB8B4 size 0x264 likely: vtable 802A2E60, object order, behaviour */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Pauses or continues a sound. flag is true for pause; frames is the length of the fade. */
extern "C" void nw4r_snd_BasicSound_Pause(BasicSound* self, bool flag, int frames) {
    if (flag) {
        switch (self->pausePhase_) {
        case BasicSound::PAUSE_NONE:
        case BasicSound::PAUSE_FADING_OUT:
        /* fade out; a sound that is partly faded needs less time */
        case BasicSound::PAUSE_FADING_IN: {
            int fadeFrames = frames * self->mPauseFadeVolume.GetValue();
            if (fadeFrames <= 0) {
                fadeFrames = 1;
            }
            self->mPauseFadeVolume.SetTarget(0.0f, fadeFrames);
            self->pausePhase_ = BasicSound::PAUSE_FADING_OUT;
            self->resumePending_ = false;
            break;
        }
        /* already paused */
        case BasicSound::PAUSE_HOLDING:
            return;
        default:
            return;
        }
    /* continue: fade in from the current volume */
    } else {
        switch (self->pausePhase_) {
        case BasicSound::PAUSE_NONE:
            return;
        case BasicSound::PAUSE_FADING_OUT:
        case BasicSound::PAUSE_HOLDING:
        case BasicSound::PAUSE_FADING_IN: {
            int fadeFrames = frames * (1.0f - self->mPauseFadeVolume.GetValue());
            if (fadeFrames <= 0) {
                fadeFrames = 1;
            }
            self->mPauseFadeVolume.SetTarget(1.0f, fadeFrames);
            self->pausePhase_ = BasicSound::PAUSE_FADING_IN;
            self->resumePending_ = true;
            break;
        }
        }
    }
}
