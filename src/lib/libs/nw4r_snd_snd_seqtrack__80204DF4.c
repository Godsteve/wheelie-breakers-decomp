/* lib/libs/nw4r_snd_snd_seqtrack__80204DF4.c: nw4r_snd_SeqTrack_SetMute. Belongs to lib/libs/nw4r_snd_snd_seqtrack.c, kept apart because its declarations differ from its neighbours'. */
/* 80204DF4 size 0x168 likely: vtable 802A3268, object order */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Mutes the track or makes it audible again. The mode decides what happens to the notes that are playing: they
 * stop at once, fade out, or play on. */
extern "C" void nw4r_snd_SeqTrack_SetMute(SeqTrack* self, SeqMute mute) {
    SoundThreadLock lock;

    switch (mute) {
    case MUTE_OFF:
        self->mParserTrackParam.muteFlag = false;
        break;
    /* stop the notes at once */
    case MUTE_STOP:
        self->StopAllChannel();
        self->mParserTrackParam.muteFlag = true;
        break;
    /* let the notes fade out */
    case MUTE_RELEASE:
        self->ReleaseAllChannelInline(-1);
        self->FreeAllChannelInline();
        self->mParserTrackParam.muteFlag = true;
        break;
    /* only new notes are suppressed */
    case MUTE_NO_STOP:
        self->mParserTrackParam.muteFlag = true;
        break;
    }
    lock.Unlock();
}
