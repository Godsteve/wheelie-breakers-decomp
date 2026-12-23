/* lib/libs/nw4r_snd_snd_strmplayer_2__8020FEB8.c: nw4r_snd_StrmPlayer_OnShutdownSoundThread. Belongs to lib/libs/nw4r_snd_snd_strmplayer_2.c, kept apart because its declarations differ from its neighbours'. */
/* 8020FEB8 size 0x10 likely: vtable 802A33E8, object order */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Called when the sound thread ends. Stops the stream. */
extern "C" void nw4r_snd_StrmPlayer_OnShutdownSoundThread(StrmPlayer* self) {
    self->Stop();
}
