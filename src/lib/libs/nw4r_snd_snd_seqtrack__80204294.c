/* lib/libs/nw4r_snd_snd_seqtrack__80204294.c: nw4r_snd_SeqTrack_Close. Belongs to lib/libs/nw4r_snd_snd_seqtrack.c, kept apart because its declarations differ from its neighbours'. */
/* 80204294 size 0xD0 likely: vtable 802A3268, object order */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Closes the track. Notes that still play fade out by themselves. */
extern "C" void nw4r_snd_SeqTrack_Close(SeqTrack* self) {
    SoundThreadLock lock;

    self->ReleaseAllChannelInline(-1);
    self->FreeAllChannelInline();
    self->mOpenFlag = false;
    lock.Unlock();
}
