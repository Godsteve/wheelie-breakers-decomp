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
