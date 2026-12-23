/* lib/libs/nw4r_snd_snd_seqsound__802038C8.c: nw4r_snd_SeqSound_Setup. Belongs to lib/libs/nw4r_snd_snd_seqsound.c, kept apart because its declarations differ from its neighbours'. */
/* 802038C8 size 0x7C likely: vtable 802A3218, object order */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Resets the sound and takes the tracks for the sequence. Each bit in allocTrackFlags stands for one track. */
extern "C" SeqPlayer::SetupResult nw4r_snd_SeqSound_Setup(SeqSound* self, SeqTrackAllocator* allocator, u32 allocTrackFlags, NoteOnCallback* callback) {
    self->InitParam();
    return self->mSeqPlayer.Setup(allocator, allocTrackFlags, self->GetVoiceOutCount(), callback);
}
