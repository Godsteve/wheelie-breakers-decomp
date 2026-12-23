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
