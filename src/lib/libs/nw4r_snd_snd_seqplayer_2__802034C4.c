/* lib/libs/nw4r_snd_snd_seqplayer_2__802034C4.c: nw4r_snd_SeqPlayer_SkipTick. Belongs to lib/libs/nw4r_snd_snd_seqplayer_2.c, kept apart because its declarations differ from its neighbours'. */
/* 802034C4 size 0x2A0 likely: vtable 802A31B0, object order */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Jumps forward in the sequence without playing notes. Only a limited number of ticks is skipped per call; the
 * rest follows in the next update. */
extern "C" void nw4r_snd_SeqPlayer_SkipTick(SeqPlayer* self) {
    for (int i = 0; i < SeqPlayer::TRACK_NUM; i++) {
        SeqTrack* track = self->PlayerTrack(i);
        if (track != NULL) {
            /* stop the notes that still play; 127 is the fastest release */
            track->ReleaseAllChannel(127);
            track->FreeAllChannel();
        }
    }

    int skipCount = 0;
    /* the distance can be given in ticks and in milliseconds */
    while (self->mSkipTickCounter != 0 || self->mSkipTimeCounter * self->GetBaseTempo() >= 1.0f) {
        /* enough for this update */
        if (skipCount >= SeqPlayer::MAX_SKIP_TICK_PER_FRAME) {
            return;
        }

        if (self->mSkipTickCounter != 0) {
            self->mSkipTickCounter--;
        } else {
            f32 tickPerMsec = self->GetBaseTempo();
            f32 msecPerTick = 1.0f / tickPerMsec;
            self->mSkipTimeCounter -= msecPerTick;
        }

        /* the commands are carried out, but no notes are started */
        if (self->ParseNextTick(false) != 0) {
            self->FinishPlayer();
            return;
        }
        skipCount++;
        self->mTickCounter++;
    }
    self->mSkipTimeCounter = 0.0f;
}
