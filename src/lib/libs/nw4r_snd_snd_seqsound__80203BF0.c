/* lib/libs/nw4r_snd_snd_seqsound__80203BF0.c: nw4r_snd_SeqSound_dtor. Belongs to lib/libs/nw4r_snd_snd_seqsound.c, kept apart because its declarations differ from its neighbours'. */
/* 80203BF0 size 0x6C likely: vtable 802A3218, object order */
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
/* Destructor of a sequence sound. Destroys the load task and the player. */
extern "C" SeqSound* nw4r_snd_SeqSound_dtor(SeqSound* self, int inCharge) {
    if (self != NULL) {
        if (&self->mSeqLoadTask != NULL) {
            __dt__Q44nw4r3snd6detail4TaskFv(&self->mSeqLoadTask, 0);
        }
        nw4r_snd_SeqPlayer_dtor(&self->mSeqPlayer, -1);
        if (inCharge > 0) {
            operator delete(self);
        }
    }
    return self;
}
