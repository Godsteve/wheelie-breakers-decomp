/* lib/libs/nw4r_snd_snd_basicsound_2__801FC838.c: nw4r_snd_BasicSound_SetVolume. Belongs to lib/libs/nw4r_snd_snd_basicsound_2.c, kept apart because its declarations differ from its neighbours'. */
/* 801FC838 size 0xA4 likely: vtable 802A2E60, object order, behaviour */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Moves the volume to the given value (0 to 1) within a number of frames. */
extern "C" void nw4r_snd_BasicSound_SetVolume(BasicSound* self, f32 volume, int frames) {
    self->mExtMoveVolume.SetTarget(ut::Clamp(volume, 0.0f, 1.0f), frames);
}
