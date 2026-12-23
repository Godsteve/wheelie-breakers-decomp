#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"

using namespace nw4r::ut;

namespace nw4r {
namespace ut {

class CharStrmReader {
public:
    u16 ReadNextCharUTF8();
    u16 ReadNextCharUTF16();
    u16 ReadNextCharSJIS();
    u16 ReadNextCharCP1252();
};

}
}
typedef u16 (CharStrmReader::*ReaderFunc)();

struct Font {
    /* 0x0 */ const void *const *vtable;
    /* 0x4 */ ReaderFunc readerFunc;
};
struct FontResource : public Font { /* nw4r::ut::detail::ResFontBase */
    /* 0x10 */ void *resource;
    /* 0x14 */ FontInformation *info;
    /* 0x18 */ u16 lastCharCode;
    /* 0x1A */ u16 lastGlyphIndex;
};
enum { GLYPH_INDEX_NOT_FOUND = 0xFFFF };

extern "C" {
extern const void *const lbl_802A36A0[];        /* vtable of Font */
extern const void *const nw4r_ut_ResFontBase_vtable[];
extern const ReaderFunc lbl_802A3700;          /* &CharStrmReader::ReadNextCharCP1252 */

static inline void Font_ctor(Font *self) {
    self->vtable = lbl_802A36A0;
    self->readerFunc = lbl_802A3700;
}

/* Constructor of the base class for fonts from a file. No file is set yet and no character was looked up. */
FontResource *nw4r_ut_ResFontBase_ctor(FontResource *self) {
    Font_ctor(self);
    self->vtable = nw4r_ut_ResFontBase_vtable;
    self->resource = NULL;
    self->info = NULL;
    self->lastCharCode = 0;
    self->lastGlyphIndex = GLYPH_INDEX_NOT_FOUND;
    return self;
}
}

#pragma cplusplus reset
