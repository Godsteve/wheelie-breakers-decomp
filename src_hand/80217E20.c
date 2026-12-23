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
