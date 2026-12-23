/* lib/libs/nw4r_snd_snd_voicemanager__80213EB8.c: nw4r_snd_VoiceManager_ChangeVoicePriority. Belongs to lib/libs/nw4r_snd_snd_voicemanager.c, kept apart because its declarations differ from its neighbours'. */
/* 80213EB8 size 0x108 likely: guarded static 803936AC, Voice size 0x11C */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Moves a voice to its new place in the priority list and updates the voices behind it. */
extern "C" void nw4r_snd_VoiceManager_ChangeVoicePriority(VoiceManager* self, Voice* voice) {
    ut::InterruptState lock = ut::LockInterrupts();

    self->RemoveVoiceList(voice);
    self->AppendVoiceList(voice);
    self->UpdateEachVoicePriority(self->mPrioVoiceList.GetIteratorFromPointer(voice), self->mPrioVoiceList.GetEndIter());
    lock.Unlock();
}
