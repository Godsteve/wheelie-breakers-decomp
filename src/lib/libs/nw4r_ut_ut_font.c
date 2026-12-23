/* lib/libs/nw4r_ut_ut_font.c  0x80217638-0x80217720. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

void __dl__FPv(s32 arg0);
s32 __dt__Q34nw4r2ut4FontFv(s32 arg0, s32 arg1);

/* 80217638 size 0xA8 likely: selects reader function by encoding */
#pragma push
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
enum FontEncoding { FONT_ENCODING_UTF8, FONT_ENCODING_UTF16, FONT_ENCODING_SJIS, FONT_ENCODING_CP1252 };

extern "C" {
/* Chooses the function that reads characters from a text, depending on the encoding of the font. */
void nw4r_ut_Font_InitReaderFunc(Font *self, FontEncoding encoding) {
    switch (encoding) {
    case FONT_ENCODING_UTF8:
        self->readerFunc = &CharStrmReader::ReadNextCharUTF8;
        break;
    case FONT_ENCODING_UTF16:
        self->readerFunc = &CharStrmReader::ReadNextCharUTF16;
        break;
    case FONT_ENCODING_SJIS:
        self->readerFunc = &CharStrmReader::ReadNextCharSJIS;
        break;
    /* also used for unknown encodings */
    case FONT_ENCODING_CP1252:
    default:
        self->readerFunc = &CharStrmReader::ReadNextCharCP1252;
        break;
    }
}
}

#pragma cplusplus reset
#pragma pop

/* 802176E0 size 0x40 likely: selects reader function by encoding */
s32 __dt__Q34nw4r2ut4FontFv(s32 arg0, s32 arg1) {
    if ((arg0 != 0) && (arg1 > 0)) {
        __dl__FPv(arg0);
    }
    return arg0;
}
