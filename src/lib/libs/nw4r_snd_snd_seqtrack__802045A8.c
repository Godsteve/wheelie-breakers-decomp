/* lib/libs/nw4r_snd_snd_seqtrack__802045A8.c: nw4r_snd_SeqTrack_ReleaseAllChannel. Belongs to lib/libs/nw4r_snd_snd_seqtrack.c, kept apart because its declarations differ from its neighbours'. */
/* 802045A8 size 0x90 likely: vtable 802A3268, object order */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Lets all notes of the track fade out. release is the speed; a negative number keeps the speed of each note. */
extern "C" void nw4r_snd_SeqTrack_ReleaseAllChannel(SeqTrack* self, int release) {
    SoundThreadLock lock;

    self->UpdateChannelParam();
    for (Channel* channel = self->mChannelList; channel != NULL; channel = channel->GetNextTrackChannel()) {
        if (channel->IsActive()) {
            if (release >= 0) {
                channel->SetRelease(static_cast<u8>(release));
            }
            channel->Release();
        }
    }
    lock.Unlock();
}
