/* lib/libs/nw4r_ut_ut_resfont.c  0x80217E20-0x80217EB4. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"


/* 80217E20 size 0x3C likely: vtable 802A3768, RFNT */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"

extern "C" const void *const nw4r_ut_ResFontBase_vtable[];
extern "C" const void *const nw4r_ut_ResFont_vtable[];

struct ResFont {
    /* 0x00 */ const void *const *vtable;
    /* 0x04 */ u8 unk04[0x18];
};

extern "C" void nw4r_ut_ResFontBase_ctor(ResFont *self);

/* Constructor of a font that is loaded from a file. */
extern "C" ResFont *nw4r_ut_ResFont_ctor(ResFont *self) {
    nw4r_ut_ResFontBase_ctor(self);
    self->vtable = nw4r_ut_ResFont_vtable;
    return self;
}

#pragma cplusplus reset
#pragma pop

/* 80217E5C size 0x58 likely: vtable 802A3768, RFNT */
#pragma push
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
#pragma pop
