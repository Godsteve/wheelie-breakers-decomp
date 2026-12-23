/* lib/libs/rvl_sdk_homebuttonmenulib_nw4hbm_ut_ut_charwriter_3__801DC4A4.c: PrintGlyph__Q36nw4hbm2ut10CharWriterFfffRCQ36nw4hbm2ut5Glyph. Belongs to lib/libs/rvl_sdk_homebuttonmenulib_nw4hbm_ut_ut_charwriter_3.c, kept apart because its declarations differ from its neighbours'. */
/* 801DC4A4 size 0x284 likely: position in the library object order, behaviour and call structure */
#include "wb/libs.h"

/* wb-flags: -lang=c++ -inline auto -ipa file -Cpp_exceptions off -fp_contract off -use_lmw_stmw off -sdata 0 -sdata2 0 */
struct GXColor {
    u8 r, g, b, a;
};

struct GXTexObj {
    u32 words[8];
};

/* Values of the GX graphics library that are needed here. */
enum {
    GX_QUADS = 128,
    GX_VTXFMT0 = 0,
    GX_CLAMP = 0,
    GX_ANISO_1 = 0,
    GX_TEXMAP0 = 0,
};

extern "C" {
void GXInitTexObj(GXTexObj* object, void* image, u16 width, u16 height, int format, int wrapS, int wrapT, u8 mipmap);
void GXInitTexObjLOD(GXTexObj* object, int minFilter, int magFilter, f32 minLod, f32 maxLod, f32 lodBias, u8 biasClamp, u8 edgeLod, int anisotropy);
void GXLoadTexObj(const GXTexObj* object, int map);
void GXBegin(int primitive, int format, u16 vertices);
}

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
        bool operator!=(const TextureFilter& other) const {
            return atSmall != other.atSmall || atLarge != other.atLarge;
        }

        int atSmall;
        int atLarge;
    };
    /* The texture that was loaded last. While it stays the same it need not be loaded again. */
    struct LoadingTexture {
        bool operator!=(const LoadingTexture& other) const {
            return slot != other.slot || texture != other.texture || filter != other.filter;
        }

        int slot;
        void* texture;
        TextureFilter filter;
    };

    void PrintGlyph(f32 x, f32 y, f32 z, const Glyph& glyph);
    void LoadTexture(const Glyph& glyph, int slot);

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

    static LoadingTexture mLoadingTexture;
};

/* The write-gather pipe: everything stored at this address goes to the graphics chip. */
union WritePipe {
    f32 asF32;
    u32 asU32;
    u16 asU16;
};
volatile WritePipe GXWGFifo : 0xCC008000;

/* Makes the texture of a character the active one, unless it is active already. */
inline void CharWriter::LoadTexture(const Glyph& glyph, int slot) {
    LoadingTexture wanted;
    wanted.slot = slot;
    wanted.texture = glyph.pTexture;
    wanted.filter = mFilter;

    if (wanted != mLoadingTexture) {
        GXTexObj object;

        GXInitTexObj(&object, glyph.pTexture, glyph.texWidth, glyph.texHeight, glyph.texFormat, GX_CLAMP, GX_CLAMP, 0);
        GXInitTexObjLOD(&object, mFilter.atSmall, mFilter.atLarge, 0.0f, 0.0f, 0.0f, 0, 0, GX_ANISO_1);
        GXLoadTexObj(&object, slot);

        mLoadingTexture = wanted;
    }
}

/* Sends one corner to the graphics chip: position, colour, place in the texture. */
inline void SendCorner(f32 x, f32 y, f32 z, const u32& color, u16 s, u16 t) {
    GXWGFifo.asF32 = x;
    GXWGFifo.asF32 = y;
    GXWGFifo.asF32 = z;
    GXWGFifo.asU32 = color;
    GXWGFifo.asU16 = s;
    GXWGFifo.asU16 = t;
}

/* Draws one character picture as a rectangle whose upper left corner is at (x, y). */
void CharWriter::PrintGlyph(f32 x, f32 y, f32 z, const Glyph& glyph) {
    f32 posLeft = x;
    f32 posTop = y;
    f32 posRight = posLeft + glyph.widths.glyphWidth * mScale.x;
    f32 posBottom = posTop + glyph.height * mScale.y;
    f32 posZ = z;

    /* texture coordinates are fixed-point numbers with 15 bits behind the point */
    u16 texLeft = (u32)(glyph.cellX << 15) / glyph.texWidth;
    u16 texTop = (u32)(glyph.cellY << 15) / glyph.texHeight;
    u16 texRight = (u32)((glyph.cellX + glyph.widths.glyphWidth) << 15) / glyph.texWidth;
    u16 texBottom = (u32)((glyph.cellY + glyph.height) << 15) / glyph.texHeight;

    LoadTexture(glyph, GX_TEXMAP0);

    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    SendCorner(posLeft, posTop, posZ, mVertexColor.lu.ToU32ref(), texLeft, texTop);
    SendCorner(posRight, posTop, posZ, mVertexColor.ru.ToU32ref(), texRight, texTop);
    SendCorner(posRight, posBottom, posZ, mVertexColor.rd.ToU32ref(), texRight, texBottom);
    SendCorner(posLeft, posBottom, posZ, mVertexColor.ld.ToU32ref(), texLeft, texBottom);
}
} // namespace ut
} // namespace nw4hbm
