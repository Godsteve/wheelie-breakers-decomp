/* lib/libs/rvl_sdk_homebuttonmenulib_nw4hbm_ut_ut_textwriterbase__801DE484.c: CalcLineRectImpl__Q36nw4hbm2ut17TextWriterBase<w>FPQ36nw4hbm2ut4RectPCwi. Belongs to lib/libs/rvl_sdk_homebuttonmenulib_nw4hbm_ut_ut_textwriterbase.c, kept apart because its declarations differ from its neighbours'. */
/* 801DE484 size 0x3DC likely: position in the library object order, behaviour and call structure */
#include "wb/libs.h"

/* wb-flags: -lang=c++ -inline auto -ipa file -Cpp_exceptions off -fp_contract off -use_lmw_stmw off -sdata 0 -sdata2 0 */
struct GXColor {
    u8 r, g, b, a;
};

namespace nw4hbm {
namespace ut {
/* An RGBA colour that can also be read and written as one 32-bit number. */
struct Color : public GXColor {
    Color() { ToU32ref() = 0xFFFFFFFF; }
    Color(u32 value) { ToU32ref() = value; }
    Color(const GXColor& color) { ToU32ref() = *(const u32*)&color; }
    ~Color() {}

    Color& operator=(u32 value) {
        ToU32ref() = value;
        return *this;
    }
    Color& operator=(const GXColor& color) { return *this = *(const u32*)&color; }

    u32& ToU32ref() { return *(u32*)this; }
    const u32& ToU32ref() const { return *(const u32*)this; }
    operator u32() const { return ToU32ref(); }
};

struct CharWidths;
struct Glyph;

/* Walks through a string and returns one character code after the other.
   Which function decodes the bytes depends on the font. */
class CharStrmReader {
public:
    typedef u16 (CharStrmReader::*ReadFunc)();

    CharStrmReader(ReadFunc func) : mCharStrm(NULL), mReadFunc(func) {}

    void Set(const void* text) { mCharStrm = text; }
    const void* GetCurrentPos() const { return mCharStrm; }
    u16 Next() { return (this->*mReadFunc)(); }

    /* 0x0 */ const void* mCharStrm;
    /* 0x4 */ const ReadFunc mReadFunc;
};

/* Interface of all fonts; only the order of the functions matters here. */
class Font {
public:
    virtual ~Font();
    virtual int GetWidth() const = 0;
    virtual int GetHeight() const = 0;
    virtual int GetAscent() const = 0;
    virtual int GetDescent() const = 0;
    virtual int GetBaselinePos() const = 0;
    virtual int GetCellHeight() const = 0;
    virtual int GetCellWidth() const = 0;
    virtual int GetMaxCharWidth() const = 0;
    virtual int GetType() const = 0;
    virtual int GetTextureFormat() const = 0;
    virtual int GetLineFeed() const = 0;
    virtual void GetDefaultCharWidths() const = 0;
    virtual void SetDefaultCharWidths(const CharWidths& widths) = 0;
    virtual bool SetAlternateChar(u16 code) = 0;
    virtual void SetLineFeed(int lineFeed) = 0;
    virtual int GetCharWidth(u16 code) const = 0;
    virtual void GetCharWidths(u16 code) const = 0;
    virtual void GetGlyph(Glyph* glyph, u16 code) const = 0;
    virtual int GetEncoding() const = 0;

    CharStrmReader GetCharStrmReader() const;
};

struct VEC2 {
    f32 x, y;
};
struct VEC3 {
    f32 x, y, z;
};

/* Draws single characters and remembers the cursor, the colours and the scale. */
class CharWriter {
public:
    /* Direction in which the text colour changes. */
    enum GradationMode { GRADMODE_NONE, GRADMODE_H, GRADMODE_V };

    /* Colours that black and white of the font picture are turned into. */
    struct ColorMapping {
        Color min;
        Color max;
    };
    /* Colours of the four corners: left/right, up/down. */
    struct VertexColor {
        Color lu, ru;
        Color ld, rd;
    };
    struct TextColor {
        Color start;
        Color end;
        int gradationMode;
    };
    struct TextureFilter {
        int atSmall;
        int atLarge;
    };

    ~CharWriter();

    const Font* GetFont() const;
    f32 GetScaleH() const;
    f32 GetScaleV() const;
    f32 GetCursorX() const;
    f32 GetCursorY() const;
    f32 GetFontAscent() const;
    bool IsWidthFixed() const;
    f32 GetFixedWidth() const;
    void SetCursor(f32 x, f32 y);
    void SetCursorX(f32 x);
    void SetCursorY(f32 y);
    void MoveCursorX(f32 dx);
    void MoveCursorY(f32 dy);
    f32 Print(u16 code);

    /* 0x00 */ ColorMapping mColorMapping;
    /* 0x08 */ VertexColor mVertexColor;
    /* 0x18 */ TextColor mTextColor;
    /* 0x24 */ VEC2 mScale;
    /* 0x2C */ VEC3 mCursorPos;
    /* 0x38 */ TextureFilter mFilter;
    /* 0x40 */ u8 unk40[2];
    /* 0x42 */ u8 mAlpha;
    /* 0x43 */ bool mIsWidthFixed;
    /* 0x44 */ f32 mFixedWidth;
    /* 0x48 */ const Font* mFont;
};

class Rect {
public:
    Rect() : left(0.0f), top(0.0f), right(0.0f), bottom(0.0f) {}
    Rect(f32 l, f32 t, f32 r, f32 b) : left(l), top(t), right(r), bottom(b) {}
    ~Rect() {}

    f32 GetWidth() const { return right - left; }

    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
};

/* What the text writer does after a control code. */
enum Operation {
    OPERATION_DEFAULT,       /* nothing special */
    OPERATION_NO_CHAR_SPACE, /* no extra gap before the next character */
    OPERATION_CHAR_SPACE,    /* extra gap before the next character */
    OPERATION_NEXT_LINE,     /* a new line has begun */
    OPERATION_END_DRAW       /* stop here */
};

template <typename T>
class TextWriterBase;

/* State of the text that is being drawn. */
template <typename T>
struct PrintContext {
    /* 0x00 */ TextWriterBase<T>* writer;
    /* 0x04 */ const T* str;
    /* 0x08 */ f32 xOrigin;
    /* 0x0C */ f32 yOrigin;
    /* 0x10 */ u32 flags;
};

/* Handles control codes inside a text, such as a new line or a tab. Games can derive their own from it. */
template <typename T>
class TagProcessorBase {
public:
    virtual ~TagProcessorBase();
    virtual Operation Process(u16 code, PrintContext<T>* context);
    virtual Operation CalcRect(Rect* rect, u16 code, PrintContext<T>* context);
};

template <typename T>
inline T Min(T a, T b) {
    return a > b ? b : a;
}
template <typename T>
inline T Max(T a, T b) {
    return a < b ? b : a;
}

/* Draws whole strings with a CharWriter. T is the type of one character. */
template <typename T>
class TextWriterBase : public CharWriter {
public:
    f32 GetLineHeight() const {
        const Font* font = GetFont();
        int lineFeed = font != NULL ? font->GetLineFeed() : 0;

        return mLineSpace + lineFeed * GetScaleV();
    }
    f32 GetCharSpace() const { return mCharSpace; }

    int CalcLineRectImpl(Rect* rect, const T* str, int length);

    /* 0x4C */ f32 mCharSpace; /* extra gap between two characters */
    /* 0x50 */ f32 mLineSpace; /* extra gap between two lines */
    /* 0x54 */ int mTabWidth;  /* distance of the tab stops in characters */
    /* 0x58 */ u32 mDrawFlag;
    /* 0x5C */ TagProcessorBase<T>* mTagProcessor;
};

/* Measures one line without drawing it. Returns how many characters were read,
   including the control code that ended the line. */
template <>
/* Measures one line of a wide string without drawing it. The area goes into rect, measured from the start of
 * the line. Returns how many characters were read, including the new line code. */
int TextWriterBase<wchar_t>::CalcLineRectImpl(Rect* rect, const wchar_t* str, int length) {
    PrintContext<wchar_t> context = {this, str, 0.0f, 0.0f, 0};
    const Font* font = GetFont();

    f32 x = 0.0f;
    bool charSpace = false; /* no gap in front of the first character */

    CharStrmReader reader = font->GetCharStrmReader();

    rect->left = 0.0f;
    rect->right = 0.0f;
    /* the height of the line may be negative when the text is turned over */
    rect->top = Min(0.0f, GetLineHeight());
    rect->bottom = Max(0.0f, GetLineHeight());

    reader.Set(str);

    /* one character after the other, until the length is reached */
    for (u16 code = reader.Next(); (const wchar_t*)reader.GetCurrentPos() - str <= length; code = reader.Next()) {
        if (code < ' ') {
            /* control code: the tag processor moves the cursor and may read on in the string */
            Operation operation;
            Rect tagRect(x, 0.0f, 0.0f, 0.0f);

            context.str = (const wchar_t*)reader.GetCurrentPos();
            context.flags = 0;
            context.flags |= charSpace ? 0 : 1;

            SetCursorX(x);

            operation = mTagProcessor->CalcRect(&tagRect, code, &context);
            reader.Set(context.str);

            rect->left = Min(rect->left, tagRect.left);
            rect->top = Min(rect->top, tagRect.top);
            rect->right = Max(rect->right, tagRect.right);
            rect->bottom = Max(rect->bottom, tagRect.bottom);

            x = GetCursorX();

            if (operation == OPERATION_END_DRAW) {
                return length;
            } else if (operation == OPERATION_NO_CHAR_SPACE) {
                charSpace = false;
            } else if (operation == OPERATION_CHAR_SPACE) {
                charSpace = true;
            } else if (operation == OPERATION_NEXT_LINE) {
                break;
            }
        } else {
            if (charSpace) {
                x += GetCharSpace();
            }
            charSpace = true;

            /* normal character: all have the same width, or the font gives it */
            if (IsWidthFixed()) {
                x += GetFixedWidth();
            } else {
                x += GetFont()->GetCharWidth(code) * GetScaleH();
            }

            rect->left = Min(rect->left, x);
            rect->right = Max(rect->right, x);
        }
    }

    return (const wchar_t*)reader.GetCurrentPos() - str;
}
} // namespace ut
} // namespace nw4hbm
