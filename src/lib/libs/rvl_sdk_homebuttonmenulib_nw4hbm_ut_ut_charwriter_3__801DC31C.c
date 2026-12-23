/* lib/libs/rvl_sdk_homebuttonmenulib_nw4hbm_ut_ut_charwriter_3__801DC31C.c: Print__Q36nw4hbm2ut10CharWriterFUs. Belongs to lib/libs/rvl_sdk_homebuttonmenulib_nw4hbm_ut_ut_charwriter_3.c, kept apart because its declarations differ from its neighbours'. */
/* 801DC31C size 0x13C likely: position in the library object order, behaviour and call structure */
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

struct CharWidths {
    /* 0x0 */ s8 left;       /* gap in front of the picture */
    /* 0x1 */ u8 glyphWidth; /* width of the picture */
    /* 0x2 */ s8 charWidth;  /* how far the cursor moves */
};

/* One character of a font: where its picture lies in which texture. */
struct Glyph {
    /* 0x00 */ void* pTexture;
    /* 0x04 */ CharWidths widths;
    /* 0x07 */ u8 height;
    /* 0x08 */ int texFormat;
    /* 0x0C */ u16 texWidth;
    /* 0x0E */ u16 texHeight;
    /* 0x10 */ u16 cellX;
    /* 0x12 */ u16 cellY;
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

    f32 Print(u16 code);
    void PrintGlyph(f32 x, f32 y, f32 z, const Glyph& glyph);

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

/* Draws one character and moves the cursor behind it. Returns how far the cursor moved. */
f32 CharWriter::Print(u16 code) {
    Glyph glyph;
    f32 width;
    f32 left;

    mFont->GetGlyph(&glyph, code);
    CharWidths& widths = glyph.widths;

    if (mIsWidthFixed) {
        /* every character takes the same room: put it in the middle of it */
        f32 margin = (mFixedWidth - widths.charWidth * mScale.x) / 2.0f;

        width = mFixedWidth;
        left = margin + widths.left * mScale.x;
    } else {
        width = widths.charWidth * mScale.x;
        left = widths.left * mScale.x;
    }

    PrintGlyph(mCursorPos.x + left, mCursorPos.y, mCursorPos.z, glyph);

    mCursorPos.x += width;
    return width;
}
} // namespace ut
} // namespace nw4hbm
