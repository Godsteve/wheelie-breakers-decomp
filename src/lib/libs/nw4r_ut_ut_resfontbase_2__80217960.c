/* lib/libs/nw4r_ut_ut_resfontbase_2__80217960.c: nw4r_ut_ResFontBase_GetCharWidth. Belongs to lib/libs/nw4r_ut_ut_resfontbase_2.c, kept apart because its declarations differ from its neighbours'. */
/* 80217960 size 0x4C likely: vtable 802A370C, same slot order as the nw4hbm copy */
#include "wb/libs.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"

using namespace nw4r::ut;

struct CharWidths { /* size 3 */
    /* 0x0 */ s8 left;
    /* 0x1 */ u8 glyphWidth;
    /* 0x2 */ s8 charWidth;
};

/* only the virtual functions of the font classes; the slots before GetCharWidths are not needed here */
class FontInterface {
public:
    virtual ~FontInterface();
    virtual void f0C(); virtual void f10(); virtual void f14(); virtual void f18(); virtual void f1C();
    virtual void f20(); virtual void f24(); virtual void f28(); virtual void f2C(); virtual void f30();
    virtual void f34(); virtual void f38(); virtual void f3C(); virtual void f40(); virtual void f44();
    virtual int GetCharWidth(u16 c) const;
    virtual const CharWidths GetCharWidths(u16 c) const;
};

/* Returns the width of a character including the space around it. */
extern "C" int nw4r_ut_ResFontBase_GetCharWidth(const FontInterface *self, u16 c) {
    return self->GetCharWidths(c).charWidth;
}

#pragma cplusplus reset
