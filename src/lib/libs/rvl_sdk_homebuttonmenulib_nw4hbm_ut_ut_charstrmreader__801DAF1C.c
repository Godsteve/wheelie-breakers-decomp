/* lib/libs/rvl_sdk_homebuttonmenulib_nw4hbm_ut_ut_charstrmreader__801DAF1C.c: nw4hbm_ut_CharStrmReader_ReadNextCharCP1252. Belongs to lib/libs/rvl_sdk_homebuttonmenulib_nw4hbm_ut_ut_charstrmreader.c, kept apart because its declarations differ from its neighbours'. */
/* 801DAF1C size 0x1C likely: position in the library object order, behaviour and call structure */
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

/* Reads the next character of a text with one byte for each character (code page 1252) and moves on. Returns
 * the character code. */
extern "C" u16 nw4hbm_ut_CharStrmReader_ReadNextCharCP1252(CharStrmReader *self) {
    u16 ch = self->GetChar<u8>(0);
    self->StepStrm<u8>(1);
    return ch;
}

#pragma cplusplus reset
