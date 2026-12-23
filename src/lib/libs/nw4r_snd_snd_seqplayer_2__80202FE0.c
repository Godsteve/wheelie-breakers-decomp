/* lib/libs/nw4r_snd_snd_seqplayer_2__80202FE0.c: nw4r_snd_SeqPlayer_ParseNextTick. Belongs to lib/libs/nw4r_snd_snd_seqplayer_2.c, kept apart because its declarations differ from its neighbours'. */
/* 80202FE0 size 0x138 likely: vtable 802A31B0, object order */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Moves all tracks on by one tick, the time unit of the sequence. Returns 1 when no track is open any more,
 * otherwise 0. doNoteOn is false when notes are to be skipped. */
extern "C" int nw4r_snd_SeqPlayer_ParseNextTick(SeqPlayer* self, bool doNoteOn) {
    SoundThreadLock lock;
    bool active = false;

    for (int i = 0; i < SeqPlayer::TRACK_NUM; i++) {
        SeqTrack* track = self->PlayerTrack(i);
        if (track == NULL) {
            continue;
        }
        /* count down the length of the playing notes */
        track->UpdateChannelLength();
        /* this track has reached its end */
        if (track->ParseNextTick(doNoteOn) < 0) {
            self->CloseTrack(i);
        }
        if (track->IsOpened()) {
            active = true;
        }
    }

    if (!active) {
        lock.Unlock();
        return 1;
    }
    lock.Unlock();
    return 0;
}
