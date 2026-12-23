/* lib/libs/rvl_sdk_homebuttonmenulib_nw4hbm_ut_ut_textwriterbase__801DF0C8.c: nw4hbm_ut_TextWriterBase_w_AdjustCursor. Belongs to lib/libs/rvl_sdk_homebuttonmenulib_nw4hbm_ut_ut_textwriterbase.c, kept apart because its declarations differ from its neighbours'. */
/* 801DF0C8 size 0x750 likely: position in the library object order, behaviour and call structure */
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

/* Draws whole strings with a CharWriter. T is the type of one character. */
template <typename T>
class TextWriterBase : public CharWriter {
public:
    /* How the lines and the whole block of text are placed around the cursor. */
    enum DrawFlag {
        ALIGN_TEXT_CENTER = 0x001,
        ALIGN_TEXT_RIGHT = 0x002,
        ALIGN_TEXT_MASK = 0x003,
        ALIGN_H_CENTER = 0x010,
        ALIGN_H_RIGHT = 0x020,
        ALIGN_H_MASK = 0x030,
        ALIGN_V_CENTER = 0x100,
        ALIGN_V_TOP = 0x200,
        ALIGN_V_MASK = 0x300,
        ALIGN_ALL_MASK = 0x333
    };

    bool IsDrawFlagSet(u32 mask, u32 flag) const { return (mDrawFlag & mask) == flag; }

    ~TextWriterBase() {}

    f32 CalcLineWidth(const T* str, int length);
    void CalcStringRect(Rect* rect, const T* str, int length) const;
    int CalcLineRectImpl(Rect* rect, const T* str, int length);
    void CalcStringRectImpl(Rect* rect, const T* str, int length);

    /* 0x4C */ f32 mCharSpace; /* extra gap between two characters */
    /* 0x50 */ f32 mLineSpace; /* extra gap between two lines */
    /* 0x54 */ int mTabWidth;  /* distance of the tab stops in characters */
    /* 0x58 */ u32 mDrawFlag;
    /* 0x5C */ TagProcessorBase<T>* mTagProcessor;
};

/* Width of one line. It is measured with a copy, so the cursor stays where it is. */
template <>
inline f32 TextWriterBase<wchar_t>::CalcLineWidth(const wchar_t* str, int length) {
    Rect rect;
    TextWriterBase<wchar_t> copy(*this);

    copy.SetCursor(0.0f, 0.0f);
    copy.CalcLineRectImpl(&rect, str, length);
    return rect.GetWidth();
}

/* Area of the whole text, measured with a copy as well. */
template <>
inline void TextWriterBase<wchar_t>::CalcStringRect(Rect* rect, const wchar_t* str, int length) const {
    TextWriterBase<wchar_t> copy(*this);

    copy.CalcStringRectImpl(rect, str, length);
}
} // namespace ut
} // namespace nw4hbm

using namespace nw4hbm::ut;

/* TextWriterBase<wchar_t>::AdjustCursor: moves the cursor to where the first line has to begin, so that
   the text is placed around the cursor as the draw flags ask. The origin becomes the upper left corner
   of the text block. Returns the width of the block, or 0 if it was not needed. */
extern "C" f32 nw4hbm_ut_TextWriterBase_w_AdjustCursor(TextWriterBase<wchar_t>* self, f32* xOrigin, f32* yOrigin, const wchar_t* str, int length) {
    typedef TextWriterBase<wchar_t> Writer;

    f32 textWidth = 0.0f;
    f32 textHeight = 0.0f;

    /* the simple placements get by without measuring */
    if (!self->IsDrawFlagSet(Writer::ALIGN_ALL_MASK, Writer::ALIGN_V_MASK) && !self->IsDrawFlagSet(Writer::ALIGN_ALL_MASK, 0)) {
        Rect textRect;

        self->CalcStringRect(&textRect, str, length);
        textWidth = textRect.left + textRect.right;
        textHeight = textRect.top + textRect.bottom;
    }

    /* the block as a whole, left to right */
    if (self->IsDrawFlagSet(Writer::ALIGN_H_MASK, Writer::ALIGN_H_CENTER)) {
        *xOrigin -= textWidth / 2.0f;
    } else if (self->IsDrawFlagSet(Writer::ALIGN_H_MASK, Writer::ALIGN_H_RIGHT)) {
        *xOrigin -= textWidth;
    }

    /* the block as a whole, top to bottom */
    if (self->IsDrawFlagSet(Writer::ALIGN_V_MASK, Writer::ALIGN_V_CENTER)) {
        *yOrigin -= textHeight / 2.0f;
    } else if (self->IsDrawFlagSet(Writer::ALIGN_V_MASK, Writer::ALIGN_V_TOP)) {
        *yOrigin -= textHeight;
    }

    /* the first line inside the block */
    if (self->IsDrawFlagSet(Writer::ALIGN_TEXT_MASK, Writer::ALIGN_TEXT_CENTER)) {
        f32 width = self->CalcLineWidth(str, length);
        f32 offset = (textWidth - width) / 2.0f;
        self->SetCursorX(*xOrigin + offset);
    } else if (self->IsDrawFlagSet(Writer::ALIGN_TEXT_MASK, Writer::ALIGN_TEXT_RIGHT)) {
        f32 width = self->CalcLineWidth(str, length);
        f32 offset = textWidth - width;
        self->SetCursorX(*xOrigin + offset);
    } else {
        self->SetCursorX(*xOrigin);
    }

    /* with both vertical bits set the cursor already means the base line, else it means the top and the base line is one ascent lower */
    if (self->IsDrawFlagSet(Writer::ALIGN_V_MASK, Writer::ALIGN_V_MASK)) {
        self->SetCursorY(*yOrigin);
    } else {
        self->SetCursorY(*yOrigin + self->GetFontAscent());
    }

    return textWidth;
}
