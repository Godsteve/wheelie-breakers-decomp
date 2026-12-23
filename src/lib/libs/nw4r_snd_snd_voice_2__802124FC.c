/* lib/libs/nw4r_snd_snd_voice_2__802124FC.c: nw4r_snd_Voice_GetCurrentPlayingSample. Belongs to lib/libs/nw4r_snd_snd_voice_2.c, kept apart because its declarations differ from its neighbours'. */
/* 802124FC size 0x18 likely: vtable 802A34BC, up to 4x2 AxVoices, dirty flags at +0xA2 */
#include "wb/libs.h"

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
