/* lib/libs/nw4r_snd_snd_fxreverbhi__801E7544.c: nw4r_snd_FxReverbHi_dtorWrapper. Belongs to lib/libs/nw4r_snd_snd_fxreverbhi.c, kept apart because its declarations differ from its neighbours'. */
/* 801E7544 size 0x90 guess: calls the FxReverbHi destructor */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* object of the game with the effect as its second field */
struct ReverbHolder {
    u32 unk0;      // 0x0
    FxReverbHi fx; // 0x4
};
/* Destructor of the record that holds the reverb effect: does the same work as the destructor of the effect.
 * The record itself is freed when inCharge is above 0. The checks for NULL come from the compiler. */
extern "C" ReverbHolder* nw4r_snd_FxReverbHi_dtorWrapper(ReverbHolder* self, int inCharge) {
    if (self != NULL) {
        if (&self->fx != NULL) {
            if (&self->fx != NULL) {
                SetVtable(&self->fx, nw4r_snd_FxReverbHi_vtable);
                self->fx.Shutdown();
                self->fx.ReleaseWorkBuffer();
            }
        }
        if (inCharge > 0) {
            operator delete(self);
        }
    }
    return self;
}
