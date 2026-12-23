/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Destructor. Stops the sequence first. */
extern "C" SeqPlayer* nw4r_snd_SeqPlayer_dtor(SeqPlayer* self, int inCharge) {
    if (self != NULL) {
        SetPlayerVtables(self, nw4r_snd_SeqPlayer_vtable);
        self->StopInline();
        if (inCharge > 0) {
            operator delete(self);
        }
    }
    return self;
}
