/* lib/libs/nw4r_ut_ut_charstrmreader__802162A4.c: nw4r_ut_CharStrmReader_ReadNextCharCP1252. Belongs to lib/libs/nw4r_ut_ut_charstrmreader.c, kept apart because its declarations differ from its neighbours'. */
/* 802162A4 size 0x1C likely: decoding by lead byte */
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

/* Reads the next character of a text in the Western European encoding (one byte each) and moves on behind it. */
extern "C" u16 nw4r_ut_CharStrmReader_ReadNextCharCP1252(CharStrmReader *self) {
    u16 ch = self->GetChar<u8>(0);
    self->StepStrm<u8>(1);
    return ch;
}

#pragma cplusplus reset
