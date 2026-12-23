/* lib/libs/nw4r_ut_ut_charstrmreader__80216210.c: nw4r_ut_CharStrmReader_ReadNextCharUTF8. Belongs to lib/libs/nw4r_ut_ut_charstrmreader.c, kept apart because its declarations differ from its neighbours'. */
/* 80216210 size 0x78 likely: decoding by lead byte */
#include "wb/libs.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* reads the characters of a string one by one; the functions differ only in the text encoding */
struct CharStrmReader {
    /* 0x00 */ const void *stream;
    /* 0x04 */ u16 (*readNextChar)(CharStrmReader *self);

    template <typename T> T GetChar(int offset) const { return ((const T *)stream)[offset]; }
    template <typename T> void StepStrm(int count) { *(const T **)&stream += count; }
};

/* Reads the next character of a UTF-8 text and moves on behind it. A character takes one to three bytes;
 * four-byte characters are not supported. */
extern "C" u16 nw4r_ut_CharStrmReader_ReadNextCharUTF8(CharStrmReader *self) {
    u16 ch;

    /* one byte: plain ASCII */
    if (!(self->GetChar<u8>(0) & 0x80)) {
        ch = self->GetChar<u8>(0);
        self->StepStrm<u8>(1);
    /* two bytes; the lower six bits of each following byte belong to the character */
    } else if ((self->GetChar<u8>(0) & 0xE0) == 0xC0) {
        ch = ((self->GetChar<u8>(0) & 0x1F) << 6) | (self->GetChar<u8>(1) & 0x3F);
        self->StepStrm<u8>(2);
    } else {
        ch = ((self->GetChar<u8>(0) & 0x1F) << 12) | ((self->GetChar<u8>(1) & 0x3F) << 6) | (self->GetChar<u8>(2) & 0x3F);
        self->StepStrm<u8>(3);
    }
    return ch;
}

#pragma cplusplus reset
