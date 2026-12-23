/* lib/libs/nw4r_snd_snd_basicsound__801FC7B0.c: nw4r_snd_BasicSound_SetPlayerPriority. Belongs to lib/libs/nw4r_snd_snd_basicsound.c, kept apart because its declarations differ from its neighbours'. */
/* 801FC7B0 size 0x58 likely: vtable 802A2E60, object order, behaviour */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Changes the priority of the sound inside its sound player. */
extern "C" void nw4r_snd_BasicSound_SetPlayerPriority(BasicSound* self, int priority) {
    self->UpdatePlayerPriority(priority);
}
