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
