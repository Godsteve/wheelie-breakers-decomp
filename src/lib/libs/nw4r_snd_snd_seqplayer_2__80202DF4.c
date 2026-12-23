/* lib/libs/nw4r_snd_snd_seqplayer_2__80202DF4.c: nw4r_snd_SeqPlayer_InvalidateData. Belongs to lib/libs/nw4r_snd_snd_seqplayer_2.c, kept apart because its declarations differ from its neighbours'. */
/* 80202DF4 size 0x1CC likely: vtable 802A31B0, object order */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Called before memory from start to end is given free. Stops the sequence when the data of one of its tracks
 * lies there. */
extern "C" void nw4r_snd_SeqPlayer_InvalidateData(SeqPlayer* self, const void* start, const void* end) {
    SoundThreadLock lock;

    if (self->mActiveFlag) {
        for (int i = 0; i < SeqPlayer::TRACK_NUM; i++) {
            SeqTrack* track = self->PlayerTrack(i);
            if (track == NULL) {
                continue;
            }
            const u8* base = track->GetParserTrackParam().baseAddr;
            if (start <= base && base <= end) {
                self->StopInline();
                break;
            }
        }
    }
    lock.Unlock();
}
