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
