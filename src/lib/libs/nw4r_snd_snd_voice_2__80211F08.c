/* lib/libs/nw4r_snd_snd_voice_2__80211F08.c: nw4r_snd_Voice_GetFormat. Belongs to lib/libs/nw4r_snd_snd_voice_2.c, kept apart because its declarations differ from its neighbours'. */
/* 80211F08 size 0x1C likely: vtable 802A34BC, up to 4x2 AxVoices, dirty flags at +0xA2 */
#include "wb/libs.h"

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
