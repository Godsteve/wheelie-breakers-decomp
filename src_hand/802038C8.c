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
