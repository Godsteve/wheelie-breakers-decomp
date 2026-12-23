/* lib/libs/nw4r_snd_snd_basicsound_2__801FCAF4.c: nw4r_snd_BasicSound_SetId. Belongs to lib/libs/nw4r_snd_snd_basicsound_2.c, kept apart because its declarations differ from its neighbours'. */
/* 801FCAF4 size 0x40 likely: vtable 802A2E60, object order, behaviour */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Sets the sound number in the sound and in its player. */
extern "C" void nw4r_snd_BasicSound_SetId(BasicSound* self, u32 id) {
    self->mId = id;
    self->GetBasicPlayer().SetId(id);
}
