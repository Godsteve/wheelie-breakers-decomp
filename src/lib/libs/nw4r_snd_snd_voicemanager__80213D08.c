/* lib/libs/nw4r_snd_snd_voicemanager__80213D08.c: nw4r_snd_VoiceManager_FreeVoice. Belongs to lib/libs/nw4r_snd_snd_voicemanager.c, kept apart because its declarations differ from its neighbours'. */
/* 80213D08 size 0x98 likely: guarded static 803936AC, Voice size 0x11C */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r::snd;
using namespace nw4r::snd::detail;
using namespace nw4r;

/* Puts a voice back in the list of free voices. */
extern "C" void nw4r_snd_VoiceManager_FreeVoice(VoiceManager* self, Voice* voice) {
    ut::InterruptLock lock;

    DisposeCallbackManager::GetInstance().UnregisterDisposeCallback(voice);
    self->RemoveVoiceList(voice);
    lock.Unlock();
}
