/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Prepares a sound and connects it to the handle, so that it starts as soon as possible. */
extern "C" SoundStartable::StartResult nw4r_snd_SoundStartable_detail_StartSound(SoundStartable* self, SoundHandle* handle, u32 soundId,
                                                                                 const SoundStartable::StartInfo* startInfo) {
    return self->detail_SetupSound(handle, soundId, false, startInfo);
}
