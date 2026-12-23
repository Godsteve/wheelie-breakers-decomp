/* lib/libs/rvl_sdk_homebuttonmenulib_nw4hbm_ut_ut_tagprocessorbase__801DD6AC.c: Process__Q36nw4hbm2ut19TagProcessorBase<c>FUsPQ36nw4hbm2ut15PrintContext<c>. Belongs to lib/libs/rvl_sdk_homebuttonmenulib_nw4hbm_ut_ut_tagprocessorbase.c, kept apart because its declarations differ from its neighbours'. */
/* 801DD6AC size 0x160 likely: tab and newline */
#include "wb/libs.h"

/* wb-flags: -lang=c++ -inline auto -ipa file -Cpp_exceptions off -fp_contract off -use_lmw_stmw off -sdata 0 -sdata2 0 */
namespace nw4hbm {
namespace ut {
/* What the text writer does after a control code. */
enum Operation {
    OPERATION_DEFAULT,       /* nothing special */
    OPERATION_NO_CHAR_SPACE, /* no extra gap before the next character */
    OPERATION_CHAR_SPACE,    /* extra gap before the next character */
    OPERATION_NEXT_LINE,     /* a new line has begun */
    OPERATION_END_DRAW       /* stop here */
};
class Rect;

class CharWriter {
public:
    f32 GetCursorX() const;
    f32 GetCursorY() const;
    void SetCursor(f32 x, f32 y);
    void SetCursorX(f32 x);
    f32 GetFontWidth() const;
    f32 GetFontHeight() const;
    bool IsWidthFixed() const;
    f32 GetFixedWidth() const;
};

template <typename T>
class TextWriterBase : public CharWriter {
public:
    f32 GetLineHeight() const;
};

/* State of the text that is being drawn. */
template <typename T>
struct PrintContext {
    /* 0x00 */ TextWriterBase<T>* writer;
    /* 0x04 */ const T* str;
    /* 0x08 */ f32 xOrigin;
    /* 0x0C */ f32 yOrigin;
    /* 0x10 */ u32 flags;
};
} // namespace ut
} // namespace nw4hbm

extern "C" {
int nw4hbm_ut_TextWriterBase_c_GetTabWidth(const nw4hbm::ut::TextWriterBase<char>* writer);
f32 nw4hbm_ut_TextWriterBase_c_GetLineHeight(const nw4hbm::ut::TextWriterBase<char>* writer);
}

namespace nw4hbm {
namespace ut {
/* Handles control codes inside a text, such as a new line or a tab. Games can derive their own from it. */
template <typename T>
class TagProcessorBase {
public:
    Operation Process(u16 code, PrintContext<T>* context);
    Operation CalcRect(Rect* rect, u16 code, PrintContext<T>* context);

    void* const* mVtable;
};

/* Moves the cursor to the beginning of the next line. */
static inline void ProcessLinefeed(PrintContext<char>* context) {
    TextWriterBase<char>& writer = *context->writer;

    f32 x = context->xOrigin;
    f32 y = writer.GetCursorY() + nw4hbm_ut_TextWriterBase_c_GetLineHeight(&writer);

    writer.SetCursor(x, y);
}

/* Moves the cursor to the next tab stop. Tab stops are a whole number of character widths apart. */
static inline void ProcessTab(PrintContext<char>* context) {
    TextWriterBase<char>& writer = *context->writer;
    int tabWidth = nw4hbm_ut_TextWriterBase_c_GetTabWidth(&writer);

    if (tabWidth > 0) {
        f32 charWidth = writer.IsWidthFixed() ? writer.GetFixedWidth() : writer.GetFontWidth();
        f32 distance = writer.GetCursorX() - context->xOrigin;
        f32 tabPixels = (f32)tabWidth * charWidth;
        int nextStop = (int)(distance / tabPixels) + 1;
        f32 x = tabPixels * (f32)nextStop + context->xOrigin;

        writer.SetCursorX(x);
    }
}

/* Carries out a control code while text is drawn and tells the writer how to go on. */
template <>
/* Handles a control code in a normal string: a new line or a tab moves the cursor. Returns what the text writer
 * has to do next. */
Operation TagProcessorBase<char>::Process(u16 code, PrintContext<char>* context) {
    switch (code) {
    case '\n':
        ProcessLinefeed(context);
        return OPERATION_NEXT_LINE;
    case '\t':
        ProcessTab(context);
        return OPERATION_NO_CHAR_SPACE;
    default:
        return OPERATION_DEFAULT;
    }
}
} // namespace ut
} // namespace nw4hbm
