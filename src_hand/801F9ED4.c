/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Returns the memory needed for the given number of voices. 16 spare voices are added. */
extern "C" u32 nw4r_snd_AxVoiceManager_GetRequiredMemSize(const AxVoiceManager* self, int numVoices) {
    static const int VOICE_MARGIN = 16;
    return (numVoices + VOICE_MARGIN) * sizeof(AxVoice);
}
