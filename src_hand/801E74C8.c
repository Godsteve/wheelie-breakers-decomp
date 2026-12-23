/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Destructor of the high-quality reverb effect: shuts it down and gives its memory back. The object itself is
 * freed when inCharge is above 0. */
extern "C" FxReverbHi* nw4r_snd_FxReverbHi_dtor(FxReverbHi* self, int inCharge) {
    if (self != NULL) {
        SetVtable(self, nw4r_snd_FxReverbHi_vtable);
        self->Shutdown();
        self->ReleaseWorkBuffer();
        if (inCharge > 0) {
            operator delete(self);
        }
    }
    return self;
}
