/* lib/libs/nw4r_ut_ut_textwriterbase_2__8021A534.c: nw4r_ut_TextWriterBase_PrintImpl. Belongs to lib/libs/nw4r_ut_ut_textwriterbase_2.c, kept apart because its declarations differ from its neighbours'. */
/* 8021A534 size 0xA68 likely: object order, TagProcessor and CharWriter calls */
#include "wb/libs.h"

/* wb-flags: -inline auto -ipa file -fp_contract off -Cpp_exceptions off */
#pragma cplusplus on
#include "types.h"

namespace nw4r {
namespace ut {

template <typename T> inline T Max(T a, T b) { return a < b ? b : a; }

struct Rect { /* size 0x10 */
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;

    Rect() : left(0.0f), top(0.0f), right(0.0f), bottom(0.0f) {}
    ~Rect() {}
    f32 GetWidth() const { return right - left; }
};

struct Color { /* size 4; copied byte by byte */
    /* 0x0 */ u8 r;
    /* 0x1 */ u8 g;
    /* 0x2 */ u8 b;
    /* 0x3 */ u8 a;

    Color() {}
    ~Color() {}
};

/* reads one character after the other from a string; the font chooses the function for its encoding */
class CharStrmReader { /* size 0x10 */
public:
    typedef u16 (CharStrmReader::*ReadNextCharFunc)();

    ~CharStrmReader() {}
    void Set(const char *stream) { charStrm = stream; }
    const void *GetCurrentPos() const { return charStrm; }
    u16 Next() { return (this->*readFunc)(); }

    /* 0x0 */ const void *charStrm;
    /* 0x4 */ ReadNextCharFunc readFunc;
};

class Font { /* only the virtual functions that are used up to GetCharWidth */
public:
    virtual ~Font();
    virtual int GetWidth() const;         /* 0x0C */
    virtual int GetHeight() const;        /* 0x10 */
    virtual int GetAscent() const;        /* 0x14 */
    virtual int GetDescent() const;       /* 0x18 */
    virtual int GetBaselinePos() const;   /* 0x1C */
    virtual int GetCellHeight() const;    /* 0x20 */
    virtual int GetCellWidth() const;     /* 0x24 */
    virtual int GetMaxCharWidth() const;  /* 0x28 */
    virtual int GetType() const;          /* 0x2C */
    virtual int GetTextureFormat() const; /* 0x30 */
    virtual int GetLineFeed() const;      /* 0x34 */
    virtual void GetDefaultCharWidths() const;     /* 0x38 */
    virtual void SetDefaultCharWidths();           /* 0x3C */
    virtual bool SetAlternateChar(u16 character);  /* 0x40 */
    virtual void SetLineFeed(int lineFeed);        /* 0x44 */
    virtual int GetCharWidth(u16 character) const; /* 0x48 */
    CharStrmReader GetCharStrmReader() const;
};

/* plain data below the vector classes, so that a copy moves words */
struct Vec2Data { /* size 8 */
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
};
struct Vec2 : public Vec2Data {
    Vec2() {}
};
struct Vec3Data { /* size 0xC */
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
};
struct Vec3 : public Vec3Data {
    Vec3() {}
};

class CharWriter { /* size 0x4C */
public:
    CharWriter();
    ~CharWriter();

    f32 Print(u16 character);
    f32 GetFontAscent() const;

    f32 GetScaleH() const { return scale.x; }
    f32 GetScaleV() const { return scale.y; }
    f32 GetCursorX() const { return cursor.x; }
    f32 GetCursorY() const { return cursor.y; }
    void SetCursorX(f32 x) { cursor.x = x; }
    void SetCursorY(f32 y) { cursor.y = y; }
    void SetCursor(f32 x, f32 y) {
        cursor.x = x;
        cursor.y = y;
    }
    void MoveCursorX(f32 dx) { cursor.x += dx; }
    void MoveCursorY(f32 dy) { cursor.y += dy; }
    bool IsWidthFixed() const { return isWidthFixed; }
    f32 GetFixedWidth() const { return fixedWidth; }
    const Font *GetFont() const { return font; }

    struct ColorMapping {
        /* 0x0 */ Color min;
        /* 0x4 */ Color max;
    };
    struct VertexColor {
        /* 0x0 */ Color leftUp;
        /* 0x4 */ Color rightUp;
        /* 0x8 */ Color leftDown;
        /* 0xC */ Color rightDown;
    };
    struct TextColor {
        /* 0x0 */ Color start;
        /* 0x4 */ Color end;
        /* 0x8 */ s32 gradationMode;
    };
    struct TextureFilter {
        /* 0x0 */ s32 atSmall;
        /* 0x4 */ s32 atLarge;
    };

    /* 0x00 */ ColorMapping colorMapping;
    /* 0x08 */ VertexColor vertexColor;
    /* 0x18 */ TextColor textColor;
    /* 0x24 */ Vec2 scale;
    /* 0x2C */ Vec3 cursor;
    /* 0x38 */ TextureFilter filter;
    /* 0x40 */ u8 unk40[2];
    /* 0x42 */ u8 alpha;
    /* 0x43 */ bool isWidthFixed;
    /* 0x44 */ f32 fixedWidth;
    /* 0x48 */ const Font *font;
};

template <typename T> class TextWriterBase;

/* what a control character may use and change */
template <typename T> struct PrintContext { /* size 0x14 */
    enum { FLAGS_CHARSPACE = 1 << 0 };

    /* 0x00 */ TextWriterBase<T> *writer;
    /* 0x04 */ const T *str;
    /* 0x08 */ f32 x;
    /* 0x0C */ f32 y;
    /* 0x10 */ u32 flags;
};

/* handles the control characters (tab, line feed) */
template <typename T> class TagProcessorBase {
public:
    enum Operation { OPERATION_DEFAULT, OPERATION_NO_CHAR_SPACE, OPERATION_CHAR_SPACE, OPERATION_NEXT_LINE, OPERATION_END_DRAW };

    virtual ~TagProcessorBase();                                                          /* 0x08 */
    virtual Operation Process(u16 character, PrintContext<T> *context);                   /* 0x0C */
    virtual Operation CalcRect(Rect *rect, u16 character, PrintContext<T> *context);      /* 0x10 */
};

template <typename T> class TextWriterBase : public CharWriter { /* size 0x64 */
public:
    typedef TagProcessorBase<T> TagProcessorType;
    enum {
        ALIGN_TEXT_CENTER = 1 << 0,
        ALIGN_TEXT_RIGHT = 1 << 1,
        ALIGN_TEXT_MASK = ALIGN_TEXT_CENTER | ALIGN_TEXT_RIGHT,
        ALIGN_H_CENTER = 1 << 4,
        ALIGN_H_RIGHT = 1 << 5,
        ALIGN_H_MASK = ALIGN_H_CENTER | ALIGN_H_RIGHT,
        ALIGN_V_CENTER = 1 << 8,
        ALIGN_V_TOP = 1 << 9,
        ALIGN_V_MASK = ALIGN_V_CENTER | ALIGN_V_TOP,
        ALIGN_MASK = ALIGN_TEXT_MASK | ALIGN_H_MASK | ALIGN_V_MASK
    };

    ~TextWriterBase() {}
    f32 GetCharSpace() const { return charSpace; }
    f32 GetLineHeight() const;
    bool IsDrawFlagSet(u32 mask, u32 flag) const { return (drawFlag & mask) == flag; }

    bool CalcLineRectImpl(Rect *rect, const T **str, int length);
    void CalcStringRectImpl(Rect *rect, const T *str, int length);
    /* the measuring moves the cursor of its writer, so it is done with a copy */
    f32 CalcLineWidth(const T *str, int length) {
        Rect rect;
        TextWriterBase<T> clone(*this);
        clone.SetCursor(0.0f, 0.0f);
        clone.CalcLineRectImpl(&rect, &str, length);
        return rect.GetWidth();
    }
    void CalcStringRect(Rect *rect, const T *str, int length) const {
        TextWriterBase<T> clone(*this);
        clone.CalcStringRectImpl(rect, str, length);
    }

    /* 0x4C */ f32 widthLimit; /* FLT_MAX = no limit */
    /* 0x50 */ f32 charSpace;
    /* 0x54 */ f32 lineSpace;
    /* 0x58 */ s32 tabWidth; /* in characters */
    /* 0x5C */ u32 drawFlag; /* alignment */
    /* 0x60 */ TagProcessorBase<T> *tagProcessor;
};

typedef TextWriterBase<char> TextWriter;
#define FLT_MAX 3.4028234663852886e+38f

extern "C" f32 nw4r_ut_TextWriterBase_AdjustCursor(TextWriter *self, f32 *x, f32 *y, const char *str, int length);

/* draws a text; returns the width of its widest line */
extern "C" f32 nw4r_ut_TextWriterBase_PrintImpl(TextWriter *self, const char *str, int length, int keepBaseline) {
    f32 cursorX = self->GetCursorX();
    f32 cursorY = self->GetCursorY();
    f32 orgCursorY = cursorY;
    bool useLimit = self->widthLimit < FLT_MAX;
    f32 cursorYAdj = 0.0f;
    bool charSpace = false;
    const char *prevStream = str;  /* before the last character: a line that is too long is broken here */
    const char *prevNewLine = str; /* start of the line */

    f32 textWidth = nw4r_ut_TextWriterBase_AdjustCursor(self, &cursorX, &cursorY, str, length);
    cursorYAdj = orgCursorY - self->GetCursorY();

    PrintContext<char> context = { self, str, cursorX, cursorY };
    CharStrmReader reader = self->GetFont()->GetCharStrmReader();
    reader.Set(str);

    TextWriter::TagProcessorType::Operation operation;
    u16 character = reader.Next();
    while (static_cast<const char *>(reader.GetCurrentPos()) - str <= length) {
        if (character < ' ') {
            context.str = static_cast<const char *>(reader.GetCurrentPos());
            context.flags = charSpace ? 0 : PrintContext<char>::FLAGS_CHARSPACE;

            if (useLimit && character != '\n' && prevStream != prevNewLine) {
                PrintContext<char> context2 = context;
                TextWriter clone(*self);
                Rect rect;

                context2.writer = &clone;
                operation = self->tagProcessor->CalcRect(&rect, character, &context2);
                if (rect.GetWidth() > 0.0f && clone.GetCursorX() - context.x > self->widthLimit) {
                    character = '\n';
                    reader.Set(prevStream);
                    continue;
                }
            }

            operation = self->tagProcessor->Process(character, &context);
            if (operation == TextWriter::TagProcessorType::OPERATION_NEXT_LINE) {
                if (self->IsDrawFlagSet(TextWriter::ALIGN_TEXT_MASK, TextWriter::ALIGN_TEXT_CENTER)) {
                    int remain = length - (context.str - str);
                    f32 width = self->CalcLineWidth(context.str, remain);
                    f32 offset = (textWidth - width) / 2.0f;
                    self->SetCursorX(context.x + offset);
                } else if (self->IsDrawFlagSet(TextWriter::ALIGN_TEXT_MASK, TextWriter::ALIGN_TEXT_RIGHT)) {
                    int remain = length - (context.str - str);
                    f32 width = self->CalcLineWidth(context.str, remain);
                    f32 offset = textWidth - width;
                    self->SetCursorX(context.x + offset);
                } else {
                    f32 width = self->GetCursorX() - context.x;
                    textWidth = Max(textWidth, width);
                    self->SetCursorX(context.x);
                }
                if (useLimit) {
                    prevNewLine = static_cast<const char *>(reader.GetCurrentPos());
                }
                charSpace = false;
            } else if (operation == TextWriter::TagProcessorType::OPERATION_NO_CHAR_SPACE) {
                charSpace = false;
            } else if (operation == TextWriter::TagProcessorType::OPERATION_CHAR_SPACE) {
                charSpace = true;
            } else if (operation == TextWriter::TagProcessorType::OPERATION_END_DRAW) {
                break;
            }
            reader.Set(context.str);
        } else {
            f32 baseY = self->GetCursorY();

            if (useLimit && prevStream != prevNewLine) {
                f32 baseX = self->GetCursorX();
                f32 space = charSpace ? self->GetCharSpace() : 0.0f;
                f32 width = self->IsWidthFixed() ? self->GetFixedWidth() : self->GetFont()->GetCharWidth(character) * self->GetScaleH();
                if (baseX - cursorX + space + width > self->widthLimit) {
                    character = '\n';
                    reader.Set(prevStream);
                    continue;
                }
            }

            if (charSpace) {
                self->MoveCursorX(self->GetCharSpace());
            }
            charSpace = true;

            f32 adj = -self->GetFont()->GetBaselinePos() * self->GetScaleV();
            self->MoveCursorY(adj);
            self->Print(character);
            self->SetCursorY(baseY);
        }

        if (useLimit) {
            prevStream = static_cast<const char *>(reader.GetCurrentPos());
        }
        character = reader.Next();
    }

    f32 width = self->GetCursorX() - context.x;
    textWidth = Max(textWidth, width);

    if (self->IsDrawFlagSet(TextWriter::ALIGN_V_MASK, TextWriter::ALIGN_V_CENTER) || self->IsDrawFlagSet(TextWriter::ALIGN_V_MASK, TextWriter::ALIGN_V_TOP)) {
        self->SetCursorY(orgCursorY);
    } else if (keepBaseline) {
        if (self->IsDrawFlagSet(TextWriter::ALIGN_V_MASK, 0)) {
            self->SetCursorY(self->GetCursorY() - self->GetFontAscent());
        }
    } else {
        self->MoveCursorY(cursorYAdj);
    }
    return textWidth;
}

} // namespace ut
} // namespace nw4r

#pragma cplusplus reset
