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
