/* lib/libs/nw4r_snd_snd_seqplayer__8020009C.c: nw4r_snd_SeqPlayer_OnShutdownSoundThread. Belongs to lib/libs/nw4r_snd_snd_seqplayer.c, kept apart because its declarations differ from its neighbours'. */
/* 8020009C size 0x10 likely: vtable 802A31B0 slot order */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Called when the sound thread ends. Stops the sequence. */
extern "C" void nw4r_snd_SeqPlayer_OnShutdownSoundThread(SeqPlayer* self) {
    self->Stop();
}
