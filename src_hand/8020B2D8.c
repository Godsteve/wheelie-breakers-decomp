/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Destroys the sound heap. */
extern "C" void nw4r_snd_SoundHeap_Destroy(SoundHeap* self) {
    self->mFrameHeap.Destroy();
}
