/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* BasicSound::SetRemoteFilter */
extern "C" void nw4r_snd_BasicSound_SetRemoteFilter(BasicSound* self, int filter) {
    self->GetBasicPlayer().SetRemoteFilter(filter);
}
