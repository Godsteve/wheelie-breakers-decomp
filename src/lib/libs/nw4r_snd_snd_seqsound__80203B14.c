/* lib/libs/nw4r_snd_snd_seqsound__80203B14.c: nw4r_snd_SeqSound_Shutdown. Belongs to lib/libs/nw4r_snd_snd_seqsound.c, kept apart because its declarations differ from its neighbours'. */
/* 80203B14 size 0xDC likely: vtable 802A3218, object order */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Ends the sound: cancels loading, closes the file and gives the sound object back to its manager. */
extern "C" void nw4r_snd_SeqSound_Shutdown(SeqSound* self) {
    OSMutex* mutex;
    SoundInstanceManager<SeqSound>* manager;

    if (self->mLoadingFlag) {
        /* the data is still being loaded */
        TaskManager::GetInstance().CancelTask(&self->mSeqLoadTask);
    }
    if (self->mFileStream != NULL) {
        self->mFileStream->Close();
        self->mFileStream = NULL;
    }
    nw4r_snd_BasicSound_Shutdown(self);
    /* destroy the object and return its memory */
    manager = self->mManager;
    mutex = &manager->mMutex;
    OSLockMutex(mutex);
    if (manager->mPriorityList.IsEmpty()) {
        OSUnlockMutex(mutex);
        return;
    }
    manager->mPriorityList.Erase(self);
    self->~SeqSound();
    manager->mPool.FreeImpl(self);
    OSUnlockMutex(mutex);
}
