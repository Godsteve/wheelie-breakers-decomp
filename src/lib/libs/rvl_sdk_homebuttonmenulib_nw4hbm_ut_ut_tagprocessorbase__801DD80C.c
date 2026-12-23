/* lib/libs/rvl_sdk_homebuttonmenulib_nw4hbm_ut_ut_tagprocessorbase__801DD80C.c: CalcRect__Q36nw4hbm2ut19TagProcessorBase<c>FPQ36nw4hbm2ut4RectUsPQ36nw4hbm2ut15PrintContext<c>. Belongs to lib/libs/rvl_sdk_homebuttonmenulib_nw4hbm_ut_ut_tagprocessorbase.c, kept apart because its declarations differ from its neighbours'. */
/* 801DD80C size 0x238 likely: position in the library object order, behaviour and call structure */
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

/* Takes the second value if the first is not negative, else the third. The library's own header
   (libs/ogws/include/nw4r/math/math_arithmetic.h) uses this machine instruction as well, to avoid a branch. */
static inline f32 FSelect(register f32 condition, register f32 ifPositive, register f32 ifNegative) {
    register f32 result;
    asm { fsel result, condition, ifPositive, ifNegative }
    return result;
}

class Rect {
public:
    /* Swaps the sides where needed, so that left <= right and top <= bottom. */
    void Normalize() {
        f32 l = left;
        f32 t = top;
        f32 r = right;
        f32 b = bottom;

        left = FSelect(r - l, l, r);
        right = FSelect(r - l, r, l);
        top = FSelect(b - t, t, b);
        bottom = FSelect(b - t, b, t);
    }

    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
};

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

/* The same as Process, but for measuring: also stores the area the cursor passes over. */
template <>
/* Works out the area that a control code in a normal string covers, and moves the cursor like Process. The area
 * goes into rect. Returns what the text writer has to do next. */
Operation TagProcessorBase<char>::CalcRect(Rect* rect, u16 code, PrintContext<char>* context) {
    switch (code) {
    case '\n': {
        TextWriterBase<char>& writer = *context->writer;

        /* new line: from the old cursor position to the start and lower edge of the new line */
        rect->right = writer.GetCursorX();
        rect->top = writer.GetCursorY();

        ProcessLinefeed(context);

        rect->left = writer.GetCursorX();
        rect->bottom = writer.GetCursorY() + context->writer->GetFontHeight();

        /* the new line may begin left of the old position */
        rect->Normalize();
        return OPERATION_NEXT_LINE;
    }
    case '\t': {
        TextWriterBase<char>& writer = *context->writer;

        rect->left = writer.GetCursorX();

        ProcessTab(context);

        rect->right = writer.GetCursorX();
        rect->top = writer.GetCursorY();
        /* tab: one line high */
        rect->bottom = rect->top + writer.GetFontHeight();

        rect->Normalize();
        return OPERATION_NO_CHAR_SPACE;
    }
    default:
        return OPERATION_DEFAULT;
    }
}
} // namespace ut
} // namespace nw4hbm
