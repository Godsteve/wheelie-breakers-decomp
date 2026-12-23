/* lib/libs/nw4r_snd_snd_seqtrack__80204638.c: nw4r_snd_SeqTrack_PauseAllChannel. Belongs to lib/libs/nw4r_snd_snd_seqtrack.c, kept apart because its declarations differ from its neighbours'. */
/* 80204638 size 0x94 likely: vtable 802A3268, object order */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Pauses or continues all notes of the track. */
extern "C" void nw4r_snd_SeqTrack_PauseAllChannel(SeqTrack* self, bool flag) {
    SoundThreadLock lock;

    for (Channel* channel = self->mChannelList; channel != NULL; channel = channel->GetNextTrackChannel()) {
        if (channel->IsActive() && flag != channel->IsPause()) {
            channel->Pause(flag);
        }
    }
    lock.Unlock();
}
