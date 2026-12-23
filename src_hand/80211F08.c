/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r::snd;
using namespace nw4r::snd::detail;
using namespace nw4r;

/* Returns the sample format of the voice, or 16-bit PCM when it is not in use. */
extern "C" AxVoice::Format nw4r_snd_Voice_GetFormat(const Voice* self) {
    if (self->IsActive()) {
        return self->mAxVoice[0][0]->GetFormat();
    }

    return AxVoice::FORMAT_PCM16;
}
