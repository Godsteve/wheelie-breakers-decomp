/* lib/libs/nw4r_snd_snd_soundplayer__8020B950.c: nw4r_snd_SoundPlayer_detail_SortPriorityList. Belongs to lib/libs/nw4r_snd_snd_soundplayer.c, kept apart because its declarations differ from its neighbours'. */
/* 8020B950 size 0x184 likely: object order, SoundThread mutex around BasicSound lists */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Sorts the sounds of this player by their current priority, lowest first. */
extern "C" void nw4r_snd_SoundPlayer_detail_SortPriorityList(SoundPlayer* self) {
    SoundThreadLock lock;

    if (self->mPriorityList.GetSize() < 2) {
        lock.Unlock();
        return;
    }

    /* one list for each possible priority */
    static BasicSoundPlayerPrioList tmpList[BasicSound::PRIORITY_MAX + 1];

    while (!self->mPriorityList.IsEmpty()) {
        BasicSound& front = self->mPriorityList.GetFront();
        self->mPriorityList.PopFront();
        /* put every sound in the list of its priority */
        tmpList[front.CalcCurrentPlayerPriority()].PushBack(&front);
    }
    /* join the lists again */
    for (int i = 0; i < BasicSound::PRIORITY_MAX + 1; i++) {
        while (!tmpList[i].IsEmpty()) {
            BasicSound& front = tmpList[i].GetFront();
            tmpList[i].PopFront();
            self->mPriorityList.PushBack(&front);
        }
    }
    lock.Unlock();
}
