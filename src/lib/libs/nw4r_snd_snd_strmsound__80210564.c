/* lib/libs/nw4r_snd_snd_strmsound__80210564.c: nw4r_snd_StrmSound_OnUpdatePlayerPriority. Belongs to lib/libs/nw4r_snd_snd_strmsound.c, kept apart because its declarations differ from its neighbours'. */
/* 80210564 size 0xE4 likely: vtable 802A3460, StrmPlayer at +0x100 */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Called when the priority has changed. Moves the sound to its new place in the priority list. */
extern "C" void nw4r_snd_StrmSound_OnUpdatePlayerPriority(StrmSound* self) {
    UpdateSoundPriority(self);
}
