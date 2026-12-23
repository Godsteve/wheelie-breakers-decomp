/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

extern "C" {
void __dt__Q44nw4r3snd6detail4TaskFv(Task* self, int inCharge);
}
/* Destructor of the task that loads the file header. */
extern "C" StrmPlayer::StrmHeaderLoadTask* nw4r_snd_StrmPlayer_StrmHeaderLoadTask_dtor(StrmPlayer::StrmHeaderLoadTask* self, int inCharge) {
    if (self != NULL) {
        __dt__Q44nw4r3snd6detail4TaskFv(self, 0);
        if (inCharge > 0) {
            operator delete(self);
        }
    }
    return self;
}
