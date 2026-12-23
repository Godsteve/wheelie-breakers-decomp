/* lib/libs/nw4r_snd_snd_voicemanager__80213AA8.c: nw4r_snd_VoiceManager_Setup. Belongs to lib/libs/nw4r_snd_snd_voicemanager.c, kept apart because its declarations differ from its neighbours'. */
/* 80213AA8 size 0xA4 likely: guarded static 803936AC, Voice size 0x11C */
#include "wb/libs.h"

s32 __ct__Q44nw4r3snd6detail5VoiceFv(void *arg0);
/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r::snd;
using namespace nw4r::snd::detail;
using namespace nw4r;

/* Divides the given memory into voices and puts them all in the list of free voices. Works only once. */
extern "C" void nw4r_snd_VoiceManager_Setup(VoiceManager* self, void* buffer, u32 size) {
    if (self->mInitialized) {
        return;
    }

    u32 voices = size / sizeof(Voice);
    u8* ptr = static_cast<u8*>(buffer);

    for (u32 i = 0; i < voices; i++) {
        Voice* voice = (Voice*)ptr;
        if (voice != NULL) {
            voice = __ct__Q44nw4r3snd6detail5VoiceFv(voice);
        }
        self->mFreeVoiceList.PushBack(voice);
        ptr += sizeof(Voice);
    }

    self->mInitialized = true;
}
