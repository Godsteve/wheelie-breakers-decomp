/* lib/libs/nw4r_ut_ut_textwriterbase.c  0x80219788-0x8021983C. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

void __dl__FPv(s32 arg0);
s32 __dt__Q34nw4r2ut10CharWriterFv(s32 arg0, s32 arg1);
s32 nw4r_ut_TextWriterBase_dtor(s32 arg0, s32 arg1);

/* 80219788 size 0x5C likely: object order, TagProcessor and CharWriter calls */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#define WB_WITH_GX_TRANSFORM
#include "wb/lib_r4h.h"

using namespace nw4r::ut;
typedef TextWriterBase<char> TextWriter;

extern "C" void __ct__Q34nw4r2ut10CharWriterFv(CharWriter *self);

/* Constructor of a text writer. No line width limit, no extra space, tab stops every four characters. */
extern "C" TextWriter *nw4r_ut_TextWriterBase_ctor(TextWriter *self) {
    __ct__Q34nw4r2ut10CharWriterFv(self);
    self->widthLimit = 3.4028235e38f;          /* FLT_MAX: no limit */
    self->charSpace = 0.0f;
    self->lineSpace = 0.0f;
    self->tabWidth = 4;
    self->drawFlag = 0;
    self->tagProcessor = &TextWriter::mDefaultTagProcessor;
    return self;
}

#pragma cplusplus reset
#pragma pop

/* 802197E4 size 0x58 likely: object order, TagProcessor and CharWriter calls */
s32 nw4r_ut_TextWriterBase_dtor(s32 arg0, s32 arg1) {
    if (arg0 != 0) {
        __dt__Q34nw4r2ut10CharWriterFv(arg0, 0);
        if (arg1 > 0) {
            __dl__FPv(arg0);
        }
    }
    return arg0;
}
