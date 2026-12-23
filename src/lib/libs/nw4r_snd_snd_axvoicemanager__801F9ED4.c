/* lib/libs/nw4r_snd_snd_axvoicemanager__801F9ED4.c: nw4r_snd_AxVoiceManager_GetRequiredMemSize. Belongs to lib/libs/nw4r_snd_snd_axvoicemanager.c, kept apart because its declarations differ from its neighbours'. */
/* 801F9ED4 size 0xC likely: free/prio voice lists, object order */
#include "wb/libs.h"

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
