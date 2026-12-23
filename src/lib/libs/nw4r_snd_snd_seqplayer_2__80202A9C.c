/* lib/libs/nw4r_snd_snd_seqplayer_2__80202A9C.c: nw4r_snd_SeqPlayer_Stop. Belongs to lib/libs/nw4r_snd_snd_seqplayer_2.c, kept apart because its declarations differ from its neighbours'. */
/* 80202A9C size 0x150 likely: vtable 802A31B0, object order */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Stops the sequence. */
extern "C" void nw4r_snd_SeqPlayer_Stop(SeqPlayer* self) {
    SoundThreadLock lock;

    self->FinishPlayer();
    lock.Unlock();
}
