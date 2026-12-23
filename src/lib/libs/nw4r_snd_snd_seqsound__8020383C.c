/* lib/libs/nw4r_snd_snd_seqsound__8020383C.c: nw4r_snd_SeqSound_SeqLoadTask_dtor. Belongs to lib/libs/nw4r_snd_snd_seqsound.c, kept apart because its declarations differ from its neighbours'. */
/* 8020383C size 0x58 likely: vtable 802A3218, object order */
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
/* Destructor of the task that loads sequence data. */
extern "C" SeqSound::SeqLoadTask* nw4r_snd_SeqSound_SeqLoadTask_dtor(SeqSound::SeqLoadTask* self, int inCharge) {
    if (self != NULL) {
        __dt__Q44nw4r3snd6detail4TaskFv(self, 0);
        if (inCharge > 0) {
            operator delete(self);
        }
    }
    return self;
}
