/* lib/libs/nw4r_snd_snd_seqtrack__80204364.c: nw4r_snd_SeqTrack_UpdateChannelLength. Belongs to lib/libs/nw4r_snd_snd_seqtrack.c, kept apart because its declarations differ from its neighbours'. */
/* 80204364 size 0xD0 likely: vtable 802A3268, object order */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Called once per tick. Counts down the length of the notes of the track and ends those that are over. A negative
 * length never ends by itself, and while the damper pedal is down every note goes on. */
extern "C" void nw4r_snd_SeqTrack_UpdateChannelLength(SeqTrack* self) {
    SoundThreadLock lock;
    if (!self->mOpenFlag) {
        lock.Unlock();
        return;
    }
    for (Channel* channel = self->mChannelList; channel != NULL; channel = channel->GetNextTrackChannel()) {
        if (channel->GetLength() > 0) {
            channel->SetLength(channel->GetLength() - 1);
        }
        if (channel->GetLength() == 0 && !channel->IsRelease() && !self->mParserTrackParam.damperFlag) {
            channel->NoteOff();
        }
        if (!channel->IsAutoUpdateSweep()) {
            channel->UpdateSweep(1); /* this pitch slide runs with the tempo of the sequence */
        }
    }
    lock.Unlock();
}
