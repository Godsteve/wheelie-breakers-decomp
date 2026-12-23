/* lib/libs/nw4r_snd_snd_seqplayer_2__80203260.c: nw4r_snd_SeqPlayer_UpdateTick. Belongs to lib/libs/nw4r_snd_snd_seqplayer_2.c, kept apart because its declarations differ from its neighbours'. */
/* 80203260 size 0x264 likely: vtable 802A31B0, object order */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Plays all ticks that fall into the given number of milliseconds. The rest of a tick is kept for the next
 * call. */
extern "C" void nw4r_snd_SeqPlayer_UpdateTick(SeqPlayer* self, int msec) {
    f32 tickPerMsec = self->GetBaseTempo();
    /* tempo 0: the sequence stands still */
    if (tickPerMsec == 0.0f) {
        return;
    }

    f32 restMsec = static_cast<f32>(msec);
    /* time until the next tick */
    f32 nextMsec = self->mTickFraction / tickPerMsec;

    while (nextMsec < restMsec) {
        restMsec -= nextMsec;

        /* all tracks have ended */
        if (self->ParseNextTick(true) != 0) {
            self->FinishPlayer();
            return;
        }
        self->mTickCounter++;

        /* the tick may have changed the tempo */
        tickPerMsec = self->GetBaseTempo();
        if (tickPerMsec == 0.0f) {
            return;
        }
        nextMsec = 1.0f / tickPerMsec;
    }

    nextMsec -= restMsec;
    self->mTickFraction = nextMsec * tickPerMsec;
}
