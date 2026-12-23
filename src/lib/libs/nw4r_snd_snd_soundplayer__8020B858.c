/* lib/libs/nw4r_snd_snd_soundplayer__8020B858.c: nw4r_snd_SoundPlayer_detail_InsertPriorityList. Belongs to lib/libs/nw4r_snd_snd_soundplayer.c, kept apart because its declarations differ from its neighbours'. */
/* 8020B858 size 0xF8 guess: remove and reinsert by priority */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* SoundPlayer::detail_SortPriorityList(BasicSound*): puts one sound back at its place */
extern "C" void nw4r_snd_SoundPlayer_detail_InsertPriorityList(SoundPlayer* self, BasicSound* sound) {
    self->RemovePriorityList(sound);
    self->InsertPriorityList(sound);
}
