/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r::snd;
using namespace nw4r::snd::detail;
using namespace nw4r;

/* Returns the sample that is playing now, taken from the first DSP voice. 0 when the voice is not in use. */
extern "C" u32 nw4r_snd_Voice_GetCurrentPlayingSample(const Voice* self) {
    if (self->IsActive()) {
        return self->mAxVoice[0][0]->GetCurrentPlayingSample();
    }

    return 0;
}
