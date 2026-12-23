/* lib/libs/rvl_sdk_homebuttonmenulib_nw4hbm_ut_ut_textwriterbase__801DE860.c: CalcStringRectImpl__Q36nw4hbm2ut17TextWriterBase<w>FPQ36nw4hbm2ut4RectPCwi. Belongs to lib/libs/rvl_sdk_homebuttonmenulib_nw4hbm_ut_ut_textwriterbase.c, kept apart because its declarations differ from its neighbours'. */
/* 801DE860 size 0x118 likely: position in the library object order, behaviour and call structure */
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

template <typename T>
class TagProcessorBase;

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
    int CalcLineRectImpl(Rect* rect, const T* str, int length);
    void CalcStringRectImpl(Rect* rect, const T* str, int length);

    /* 0x4C */ f32 mCharSpace; /* extra gap between two characters */
    /* 0x50 */ f32 mLineSpace; /* extra gap between two lines */
    /* 0x54 */ int mTabWidth;  /* distance of the tab stops in characters */
    /* 0x58 */ u32 mDrawFlag;
    /* 0x5C */ TagProcessorBase<T>* mTagProcessor;
};

/* Measures a text of several lines: the result is the area that holds all of them. */
template <>
/* Measures a wide string of several lines without drawing it. It measures line by line and joins the areas in
 * rect. */
void TextWriterBase<wchar_t>::CalcStringRectImpl(Rect* rect, const wchar_t* str, int length) {
    int remain = length;
    const wchar_t* pos = str;

    rect->left = 0.0f;
    rect->right = 0.0f;
    rect->top = 0.0f;
    rect->bottom = 0.0f;

    SetCursor(0.0f, 0.0f);

    do {
        Rect line;
        /* the cursor stays on the line that was reached, so the next area lies below */
        int read = CalcLineRectImpl(&line, pos, remain);

        pos += read;
        remain -= read;

        rect->left = Min(rect->left, line.left);
        rect->top = Min(rect->top, line.top);
        rect->right = Max(rect->right, line.right);
        rect->bottom = Max(rect->bottom, line.bottom);
    } while (remain > 0);
}
} // namespace ut
} // namespace nw4hbm
