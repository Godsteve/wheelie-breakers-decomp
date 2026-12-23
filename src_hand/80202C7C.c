/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Asks the player to jump forward by a number of ticks or milliseconds. The jump itself is done in the next
 * updates. */
extern "C" void nw4r_snd_SeqPlayer_Skip(SeqPlayer* self, SeqPlayer::OffsetType type, int offset) {
    SoundThreadLock lock;

    if (!self->mActiveFlag) {
        lock.Unlock();
        return;
    }
    switch (type) {
    case SeqPlayer::OFFSET_TYPE_TICK:
        self->mSkipTickCounter += offset;
        break;
    case SeqPlayer::OFFSET_TYPE_MILLISEC:
        self->mSkipTimeCounter += offset;
        break;
    }
    lock.Unlock();
}
