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
