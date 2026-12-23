/* lib/libs/nw4r_snd_snd_wsdplayer__80215F24.c: nw4r_snd_WsdPlayer_OnShutdownSoundThread. Belongs to lib/libs/nw4r_snd_snd_wsdplayer.c, kept apart because its declarations differ from its neighbours'. */
/* 80215F24 size 0x10 likely: vtable 802A3518, object order */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Called when the sound thread ends. Stops the wave sound. */
extern "C" void nw4r_snd_WsdPlayer_OnShutdownSoundThread(WsdPlayer* self) {
    self->Stop();
}
