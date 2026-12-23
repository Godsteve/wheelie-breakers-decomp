/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

inline void DestroyPool(PoolImpl& pool, OSMutex& poolMutex, void* buffer, u32 size) {
    ut::HeldMutex lock = ut::LockMutex(poolMutex);
    pool.DestroyImpl(buffer, size);
    lock.Unlock();
}
/* Separates the player from its archive and gives back all memory. The archive player can be set up again
 * afterwards. */
extern "C" void nw4r_snd_SoundArchivePlayer_Shutdown(SoundArchivePlayer* self) {
    self->mSoundArchive = NULL;
    self->mGroupTable = NULL;
    self->mFileManager = NULL;
    self->mSeqTrackAllocator = NULL;

    /* destroy the sound players */
    for (u32 i = 0; i < self->mSoundPlayerCount; i++) {
        nw4r_snd_SoundPlayer_dtor(&self->mSoundPlayers[i], -1);
    }
    self->mSoundPlayerCount = 0;
    self->mSoundPlayers = NULL;
    self->mStrmBufferPool.Shutdown();

    /* take the setup memory out of all pools */
    if (self->mSetupBufferAddress != NULL) {
        DestroyPool(self->mSeqSoundManager.mPool, self->mSeqSoundManager.mMutex, self->mSetupBufferAddress, self->mSetupBufferSize);
        DestroyPool(self->mStrmSoundManager.mPool, self->mStrmSoundManager.mMutex, self->mSetupBufferAddress, self->mSetupBufferSize);
        DestroyPool(self->mWaveSoundManager.mPool, self->mWaveSoundManager.mMutex, self->mSetupBufferAddress, self->mSetupBufferSize);
        nw4r_snd_MmlSeqTrackAllocator_Destroy(&self->mMmlSeqTrackAllocator, self->mSetupBufferAddress, self->mSetupBufferSize);
        self->mSetupBufferAddress = NULL;
        self->mSetupBufferSize = 0;
    }
}
