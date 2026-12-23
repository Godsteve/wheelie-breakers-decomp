#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"

using namespace nw4r::ut;

extern "C" {
void __dl__FPv(void *memory);
ResFontBase *nw4r_ut_ResFontBase_dtor(ResFontBase *self, int flag);

/* flag > 0: the object was allocated and its memory is given back */
ResFontBase *nw4r_ut_ResFont_dtor(ResFontBase *self, int flag) {
    if (self != NULL) {
        nw4r_ut_ResFontBase_dtor(self, 0);
        if (flag > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}
}

#pragma cplusplus reset
