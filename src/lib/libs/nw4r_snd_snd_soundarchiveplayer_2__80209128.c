/* lib/libs/nw4r_snd_snd_soundarchiveplayer_2__80209128.c: nw4r_snd_SoundArchivePlayer_SetupMram. Belongs to lib/libs/nw4r_snd_snd_soundarchiveplayer_2.c, kept apart because its declarations differ from its neighbours'. */
/* 80209128 size 0x298 likely: vtable 802A3340, object order */
#include "wb/libs.h"

s32 nw4r_snd_SoundArchivePlayer_SetupSoundPlayer(void *arg0, s32 arg1, s32 *arg2, s32 arg3, s32 arg_sp0);
/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

inline bool CreateGroupAddressTable(SoundArchivePlayer* self, const SoundArchive* archive, void** buffer, void* end) {
    void* tableEnd = ut::GetBlockEnd(*buffer, archive->GetGroupCount() * sizeof(SoundArchivePlayer::Group) + sizeof(u32));
    if (ut::ComparePtr(tableEnd, end) > 0) {
        return false;
    }
    self->mGroupTable = static_cast<detail::Util::Table<SoundArchivePlayer::Group>*>(*buffer);
    *buffer = tableEnd;
    self->mGroupTable->count = archive->GetGroupCount();
    for (int i = 0; i < self->mGroupTable->count; i++) {
        self->mGroupTable->items[i].address = NULL;
        self->mGroupTable->items[i].waveDataAddress = NULL;
    }
    return true;
}
inline void CreatePool(PoolImpl& pool, OSMutex& poolMutex, void* buffer, u32 size, u32 stride) {
    OSMutex* mutex = &poolMutex;
    OSLockMutex(mutex);
    pool.CreateImpl(buffer, size, stride);
    OSUnlockMutex(mutex);
}
inline bool SetupSeqSound(SoundArchivePlayer* self, int count, void** buffer, void* end) {
    u32 size = count * sizeof(SeqSound);
    void* managerEnd = ut::GetBlockEnd(*buffer, size);
    if (ut::ComparePtr(managerEnd, end) > 0) {
        return false;
    }
    CreatePool(self->mSeqSoundManager.mPool, self->mSeqSoundManager.mMutex, *buffer, size, sizeof(SeqSound));
    *buffer = managerEnd;
    return true;
}
template <typename T> inline bool SetupSoundManager(SoundInstanceManager<T>& manager, int count, void** buffer, void* end) {
    u32 size = count * sizeof(T);
    void* managerEnd = ut::GetBlockEnd(*buffer, size);
    if (ut::ComparePtr(managerEnd, end) > 0) {
        return false;
    }
    manager.Create(*buffer, size);
    *buffer = managerEnd;
    return true;
}
inline bool SetupSeqTrack(SoundArchivePlayer* self, int count, void** buffer, void* end) {
    u32 size = count * sizeof(MmlSeqTrack);
    void* trackEnd = ut::GetBlockEnd(*buffer, size);
    if (ut::ComparePtr(trackEnd, end) > 0) {
        return false;
    }
    nw4r_snd_MmlSeqTrackAllocator_Create(&self->mMmlSeqTrackAllocator, *buffer, size);
    return true;
}
/* Divides the setup buffer: sound players with their heaps, table of groups, sound objects and sequence tracks.
 * Returns false when the buffer is too small. */
extern "C" bool nw4r_snd_SoundArchivePlayer_SetupMram(SoundArchivePlayer* self, const SoundArchive* archive, void* buffer, u32 size) {
    void* current = buffer;
    void* end = ut::AddOffsetToPtr(buffer, size);

    if (!nw4r_snd_SoundArchivePlayer_SetupSoundPlayer(self, archive, &current, end)) {
        return false;
    }
    if (!CreateGroupAddressTable(self, archive, &current, end)) {
        return false;
    }

    SoundArchive::SoundArchivePlayerInfo info;
    /* the archive tells how many sounds of each kind can play at the same time */
    if (archive->ReadSoundArchivePlayerInfo(&info)) {
        if (!SetupSeqSound(self, info.seqSoundCount, &current, end)) {
            return false;
        }
        if (!SetupSoundManager(self->mStrmSoundManager, info.strmSoundCount, &current, end)) {
            return false;
        }
        if (!SetupSoundManager(self->mWaveSoundManager, info.waveSoundCount, &current, end)) {
            return false;
        }
        if (!SetupSeqTrack(self, info.seqTrackCount, &current, end)) {
            return false;
        }
    }

    /* only set when everything fitted */
    self->mSoundArchive = archive;
    self->mSetupBufferAddress = buffer;
    self->mSetupBufferSize = size;
    return true;
}
