/* lib/libs/nw4r_snd_snd_seqplayer_2__8020271C.c: nw4r_snd_SeqPlayer_Setup. Belongs to lib/libs/nw4r_snd_snd_seqplayer_2.c, kept apart because its declarations differ from its neighbours'. */
/* 8020271C size 0x294 likely: vtable 802A31B0, object order */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Prepares the player for a new sequence and takes the tracks it needs. Each bit in allocTrackFlags stands for
 * one track. Fails when not enough tracks are free. */
extern "C" SeqPlayer::SetupResult nw4r_snd_SeqPlayer_Setup(SeqPlayer* self, SeqTrackAllocator* allocator, u32 allocTrackFlags, int voices, NoteOnCallback* callback) {
    SoundThreadLock lock;

    self->StopInline();
    self->InitParam(voices, callback);

    ut::InterruptState interruptLock = ut::LockInterrupts();
    /* count the tracks first, so that either all or none are taken */
    int tracks = 0;
    for (u32 trackFlags = allocTrackFlags; trackFlags != 0; trackFlags >>= 1) {
        if (trackFlags & 1) {
            tracks++;
        }
    }
    if (tracks > allocator->GetAllocatableTrackCount()) {
        interruptLock.Unlock();
        lock.Unlock();
        return SeqPlayer::SETUP_ERR_CANNOT_ALLOCATE_TRACK;
    }

    /* take one track for each bit */
    u32 trackFlags = allocTrackFlags;
    for (int i = 0; trackFlags != 0; trackFlags >>= 1, i++) {
        if (trackFlags & 1) {
            SeqTrack* track = allocator->AllocTrack(self);
            self->SetPlayerTrack(i, track);
        }
    }
    interruptLock.Unlock();

    /* the player wants to know when sound data is removed from memory */
    DisposeCallbackManager::GetInstance().RegisterDisposeCallback(self);
    self->mSeqTrackAllocator = allocator;
    self->mActiveFlag = true;
    lock.Unlock();
    return SeqPlayer::SETUP_SUCCESS;
}
