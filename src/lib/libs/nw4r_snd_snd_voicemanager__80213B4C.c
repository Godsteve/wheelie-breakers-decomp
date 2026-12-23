/* lib/libs/nw4r_snd_snd_voicemanager__80213B4C.c: nw4r_snd_VoiceManager_AllocVoice. Belongs to lib/libs/nw4r_snd_snd_voicemanager.c, kept apart because its declarations differ from its neighbours'. */
/* 80213B4C size 0x1BC likely: guarded static 803936AC, Voice size 0x11C */
#include "wb/libs.h"

/* wb-flags: -inline auto -ipa file -fp_contract off -Cpp_exceptions off */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* the members of VoiceManager with the library's own lock class */
class VoiceManagerImpl : public VoiceManager {
public:
    Voice* AllocVoice(int channels, int voices, int priority, Voice::VoiceCallback callback, void* arg);
    void AppendVoiceList(Voice* voice) {
        ut::AutoInterruptLock lock;

        mFreeVoiceList.Erase(voice);
        VoiceList::RevIterator it = mPrioVoiceList.GetEndReverseIter();
        for (; it != mPrioVoiceList.GetBeginReverseIter(); ++it) {
            if (it->GetPriority() <= voice->GetPriority()) {
                break;
            }
        }
        mPrioVoiceList.Insert(it.GetBase(), voice);
    }
    void UpdateEachVoicePriority(VoiceList::Iterator begin, VoiceList::Iterator end) {
        for (VoiceList::Iterator it = begin; it != end; ++it) {
            if (it->GetPriority() <= 1) {
                return;
            }
            if (it->GetPriority() != Voice::PRIORITY_MAX) {
                it->UpdateVoicesPriority();
            }
        }
    }
};

/* Takes a free voice and the DSP voices it needs. When no voice is free, the least important one
 * is stopped, unless its priority is higher than the new one.
 * callback reports when the voice ends. Returns NULL when nothing can be found. */
extern "C" Voice* nw4r_snd_VoiceManager_AllocVoice(VoiceManagerImpl* self, int channels, int voices, int priority, Voice::VoiceCallback callback, void* arg) {
    ut::AutoInterruptLock lock;

    if (self->mFreeVoiceList.IsEmpty() && self->DropLowestPriorityVoice(priority) == 0) {
        return NULL;
    }

    Voice& voice = self->mFreeVoiceList.GetFront();
    if (!voice.Acquire(channels, voices, priority, callback, arg)) {
        return NULL;
    }

    /* put it in the list in the order of priority */
    voice.mPriority = priority & Voice::PRIORITY_MAX;
    self->AppendVoiceList(&voice);
    self->UpdateEachVoicePriority(self->mPrioVoiceList.GetIteratorFromPointer(&voice), self->mPrioVoiceList.GetEndIter());
    /* the voice wants to know when sound data is removed from memory */
    DisposeCallbackManager::GetInstance().RegisterDisposeCallback(&voice);

    return &voice;
}
