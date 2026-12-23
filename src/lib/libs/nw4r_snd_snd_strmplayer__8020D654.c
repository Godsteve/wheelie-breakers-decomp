/* lib/libs/nw4r_snd_snd_strmplayer__8020D654.c: nw4r_snd_StrmPlayer_StrmDataLoadTask_dtor. Belongs to lib/libs/nw4r_snd_snd_strmplayer.c, kept apart because its declarations differ from its neighbours'. */
/* 8020D654 size 0x58 guess: vtable 802A33E8, object order */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

extern "C" {
void __dt__Q44nw4r3snd6detail4TaskFv(Task* self, int inCharge);
}
/* Destructor of the task that loads one data block. */
extern "C" StrmPlayer::StrmDataLoadTask* nw4r_snd_StrmPlayer_StrmDataLoadTask_dtor(StrmPlayer::StrmDataLoadTask* self, int inCharge) {
    if (self != NULL) {
        __dt__Q44nw4r3snd6detail4TaskFv(self, 0);
        if (inCharge > 0) {
            operator delete(self);
        }
    }
    return self;
}
