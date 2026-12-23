/* lib/libs/nw4r_snd_snd_soundarchiveplayer_2__802095B8.c: nw4r_snd_SoundArchivePlayer_Update. Belongs to lib/libs/nw4r_snd_snd_soundarchiveplayer_2.c, kept apart because its declarations differ from its neighbours'. */
/* 802095B8 size 0x3BC likely: vtable 802A3340, object order */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

extern "C" {
typedef void* (*ListConstructor)(void* list);
typedef void* (*ListDestructor)(void* list, int inCharge);
void __construct_array(void* array, ListConstructor constructor, ListDestructor destructor, u32 size, u32 count);
void __destroy_arr(void* array, ListDestructor destructor, u32 size, u32 count);
void* nw4r_snd_SeqPlayerList_ctor(void* list);
void* nw4r_snd_SeqPlayerList_dtor(void* list, int inCharge);
void* nw4r_snd_StrmPlayerList_ctor(void* list);
void* nw4r_snd_StrmPlayerList_dtor(void* list, int inCharge);
void* nw4r_snd_WsdPlayerList_ctor(void* list);
void* nw4r_snd_WsdPlayerList_dtor(void* list, int inCharge);
}
/* sorts the sounds of a manager: one list for each priority, then all lists one after the other */
template <typename T> inline void SortPriorityList(SoundInstanceManager<T>& manager, ListConstructor constructor, ListDestructor destructor) {
    enum { LIST_COUNT = BasicSound::PRIORITY_MAX + 1 };
    struct ListWork { u32 size; void* node[2]; };

    if (manager.mPriorityList.GetSize() < 2) {
        return;
    }
    ut::MutexLock lock(manager.mMutex);
    ListWork work[LIST_COUNT];
    __construct_array(work, constructor, destructor, sizeof(ListWork), LIST_COUNT);

    while (!manager.mPriorityList.IsEmpty()) {
        BasicSound& sound = manager.mPriorityList.GetFront();
        manager.mPriorityList.PopFront();
        reinterpret_cast<BasicSoundPrioList*>(work)[sound.CalcCurrentPlayerPriority()].PushBack(&sound);
    }
    for (int i = 0; i < LIST_COUNT; i++) {
        while (!reinterpret_cast<BasicSoundPrioList*>(work)[i].IsEmpty()) {
            BasicSound& sound = reinterpret_cast<BasicSoundPrioList*>(work)[i].GetFront();
            reinterpret_cast<BasicSoundPrioList*>(work)[i].PopFront();
            manager.mPriorityList.PushBack(&sound);
        }
    }
    __destroy_arr(work, destructor, sizeof(ListWork), LIST_COUNT);
    lock.Unlock();
}
/* the same for the sequence sounds */
inline void SortSeqPriorityList(SoundInstanceManager<SeqSound>& manager, ListConstructor constructor, ListDestructor destructor) {
    enum { LIST_COUNT = BasicSound::PRIORITY_MAX + 1 };
    struct ListWork { u32 size; void* node[2]; };

    int i;
    if (manager.mPriorityList.GetSize() < 2) {
        return;
    }
    OSMutex* mutex = &manager.mMutex;
    OSLockMutex(mutex);
    ListWork work[LIST_COUNT];
    __construct_array(work, constructor, destructor, sizeof(ListWork), LIST_COUNT);

    while (!manager.mPriorityList.IsEmpty()) {
        BasicSound& sound = manager.mPriorityList.GetFront();
        manager.mPriorityList.PopFront();
        reinterpret_cast<BasicSoundPrioList*>(work)[sound.CalcCurrentPlayerPriority()].PushBack(&sound);
    }
    for (i = 0; i < LIST_COUNT; i++) {
        while (!reinterpret_cast<BasicSoundPrioList*>(work)[i].IsEmpty()) {
            BasicSound& sound = reinterpret_cast<BasicSoundPrioList*>(work)[i].GetFront();
            reinterpret_cast<BasicSoundPrioList*>(work)[i].PopFront();
            manager.mPriorityList.PushBack(&sound);
        }
    }
    __destroy_arr(work, destructor, sizeof(ListWork), LIST_COUNT);
    OSUnlockMutex(mutex);
}
/* Update for each frame. Updates all sound players, then sorts the running sounds of each kind by priority, so
 * that the least important one can be found quickly. */
extern "C" void nw4r_snd_SoundArchivePlayer_Update(SoundArchivePlayer* self) {
    for (u32 i = 0; i < self->mSoundPlayerCount; i++) {
        nw4r_snd_SoundPlayer_Update(&self->mSoundPlayers[i]);
    }
    SortSeqPriorityList(self->mSeqSoundManager, nw4r_snd_SeqPlayerList_ctor, nw4r_snd_SeqPlayerList_dtor);
    SortPriorityList(self->mStrmSoundManager, nw4r_snd_StrmPlayerList_ctor, nw4r_snd_StrmPlayerList_dtor);
    SortPriorityList(self->mWaveSoundManager, nw4r_snd_WsdPlayerList_ctor, nw4r_snd_WsdPlayerList_dtor);
}
