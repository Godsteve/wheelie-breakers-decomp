/* lib/libs/nw4r_snd_snd_seqplayer_2__80202C7C.c: nw4r_snd_SeqPlayer_Skip. Belongs to lib/libs/nw4r_snd_snd_seqplayer_2.c, kept apart because its declarations differ from its neighbours'. */
/* 80202C7C size 0xC4 likely: vtable 802A31B0, object order */
#include "wb/libs.h"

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
