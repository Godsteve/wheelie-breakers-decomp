#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"

using namespace nw4r::ut;

extern "C" {
void __dl__FPv(void *memory);

/* flag > 0: the object was allocated and its memory is given back */
ResFontBase *nw4r_ut_ResFontBase_dtor(ResFontBase *self, s16 flag) {
    if (self != NULL && flag > 0) {
        __dl__FPv(self);
    }
    return self;
}
}

#pragma cplusplus reset
