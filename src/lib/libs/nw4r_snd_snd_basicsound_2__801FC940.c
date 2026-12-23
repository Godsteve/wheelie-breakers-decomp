/* lib/libs/nw4r_snd_snd_basicsound_2__801FC940.c: nw4r_snd_BasicSound_SetPanMode. Belongs to lib/libs/nw4r_snd_snd_basicsound_2.c, kept apart because its declarations differ from its neighbours'. */
/* 801FC940 size 0x3C likely: vtable 802A2E60, object order, behaviour */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Chooses how stereo sound data is placed between left and right. */
extern "C" void nw4r_snd_BasicSound_SetPanMode(BasicSound* self, PanMode mode) {
    self->GetBasicPlayer().SetPanMode(mode);
}
