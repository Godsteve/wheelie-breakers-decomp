/* lib/libs/rvl_sdk_homebuttonmenulib_nw4hbm_ut_ut_charstrmreader__801DAF00.c: nw4hbm_ut_CharStrmReader_ReadNextCharUTF16. Belongs to lib/libs/rvl_sdk_homebuttonmenulib_nw4hbm_ut_ut_charstrmreader.c, kept apart because its declarations differ from its neighbours'. */
/* 801DAF00 size 0x1C likely: position in the library object order, behaviour and call structure */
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

/* Reads the next character of a UTF-16 text and moves on by one 16-bit unit. Returns the character code. */
extern "C" u16 nw4hbm_ut_CharStrmReader_ReadNextCharUTF16(CharStrmReader *self) {
    u16 ch = self->GetChar<u16>(0);
    self->StepStrm<u16>(1);
    return ch;
}

#pragma cplusplus reset
