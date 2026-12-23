/* lib/libs/nw4r_snd_snd_seqsound__80203C74.c: nw4r_snd_SeqSound_OnUpdatePlayerPriority. Belongs to lib/libs/nw4r_snd_snd_seqsound.c, kept apart because its declarations differ from its neighbours'. */
/* 80203C74 size 0xE4 likely: vtable 802A3218, object order */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Called when the priority has changed. Moves the sound to its new place in the priority list. */
extern "C" void nw4r_snd_SeqSound_OnUpdatePlayerPriority(SeqSound* self) {
    UpdateSoundPriority(self);
}
