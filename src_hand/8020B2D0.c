/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Creates the sound heap in the given memory. */
extern "C" bool nw4r_snd_SoundHeap_Create(SoundHeap* self, void* base, u32 size) {
    return self->mFrameHeap.Create(base, size);
}
