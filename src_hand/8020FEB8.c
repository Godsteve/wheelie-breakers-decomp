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
