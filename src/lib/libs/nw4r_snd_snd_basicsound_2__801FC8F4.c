/* lib/libs/nw4r_snd_snd_basicsound_2__801FC8F4.c: nw4r_snd_BasicSound_SetFxSend. Belongs to lib/libs/nw4r_snd_snd_basicsound_2.c, kept apart because its declarations differ from its neighbours'. */
/* 801FC8F4 size 0x10 likely: vtable 802A2E60, object order, behaviour */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Sets how much of the sound goes to one of the effect buses. */
extern "C" void nw4r_snd_BasicSound_SetFxSend(BasicSound* self, int bus, f32 send) {
    self->mFxSend[bus] = send;
}
