/* lib/libs/nw4r_snd_snd_basicsound_2__801FC904.c: nw4r_snd_BasicSound_SetRemoteFilter. Belongs to lib/libs/nw4r_snd_snd_basicsound_2.c, kept apart because its declarations differ from its neighbours'. */
/* 801FC904 size 0x3C guess: stores the argument at BasicPlayer +0x18 */
#include "wb/libs.h"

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
