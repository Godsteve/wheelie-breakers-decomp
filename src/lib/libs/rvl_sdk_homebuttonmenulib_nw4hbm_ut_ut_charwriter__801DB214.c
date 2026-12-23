/* lib/libs/rvl_sdk_homebuttonmenulib_nw4hbm_ut_ut_charwriter__801DB214.c: SetupGX__Q36nw4hbm2ut10CharWriterFv. Belongs to lib/libs/rvl_sdk_homebuttonmenulib_nw4hbm_ut_ut_charwriter.c, kept apart because its declarations differ from its neighbours'. */
/* 801DB214 size 0xA78 likely: position in the library object order, behaviour and call structure */
#include "wb/libs.h"

/* wb-flags: -lang=c++ -inline auto -ipa file -Cpp_exceptions off -fp_contract off -use_lmw_stmw off -sdata 0 -sdata2 0 */
struct GXColor {
    u8 r, g, b, a;
};

/* Values of the GX graphics library that are needed here. */
enum {
    GX_FOG_NONE = 0,
    GX_TEV_SWAP0 = 0,
    GX_CH_RED = 0,
    GX_CH_GREEN = 1,
    GX_CH_BLUE = 2,
    GX_CH_ALPHA = 3,
    GX_ZT_DISABLE = 0,
    GX_TF_Z8 = 17,
    GX_COLOR0A0 = 4,
    GX_COLOR1A1 = 5,
    GX_SRC_REG = 0,
    GX_SRC_VTX = 1,
    GX_LIGHT_NULL = 0,
    GX_DF_NONE = 0,
    GX_AF_NONE = 2,
    GX_TEXCOORD0 = 0,
    GX_TG_MTX2x4 = 1,
    GX_TG_TEX0 = 4,
    GX_IDENTITY = 60,
    GX_PTIDENTITY = 125,
    GX_BM_BLEND = 1,
    GX_BL_SRCALPHA = 4,
    GX_BL_INVSRCALPHA = 5,
    GX_LO_SET = 15,
    GX_TF_I4 = 0,
    GX_TF_I8 = 1,
    GX_TF_IA4 = 2,
    GX_TF_IA8 = 3,
    GX_TF_RGB565 = 4,
    GX_TF_RGB5A3 = 5,
    GX_TF_RGBA8 = 6,
    GX_VTXFMT0 = 0,
    GX_VA_POS = 9,
    GX_VA_CLR0 = 11,
    GX_VA_TEX0 = 13,
    GX_POS_XYZ = 1,
    GX_F32 = 4,
    GX_CLR_RGBA = 1,
    GX_RGBA8 = 5,
    GX_TEX_ST = 1,
    GX_U16 = 2,
    GX_DIRECT = 1,
    GX_TEVSTAGE0 = 0,
    GX_TEXMAP0 = 0,
    GX_TEXMAP_NULL = 255,
    GX_MODULATE = 0,
    GX_TEVPREV = 0,
    GX_CC_ZERO = 15,
    GX_CC_RASC = 10,
    GX_CA_TEXA = 4,
    GX_CA_ZERO = 7,
    GX_CA_RASA = 5,
    GX_TEV_ADD = 0,
    GX_TB_ZERO = 0,
    GX_CS_SCALE_1 = 0,
};

extern "C" {
void GXSetFog(int type, f32 startZ, f32 endZ, f32 nearZ, f32 farZ, GXColor color);
void GXSetTevSwapModeTable(int table, int red, int green, int blue, int alpha);
void GXSetZTexture(int op, int format, u32 bias);
void GXSetNumChans(u8 count);
void GXSetChanCtrl(int channel, u8 enable, int ambient, int material, u32 lights, int diffuse, int attenuation);
void GXSetNumTexGens(u8 count);
void GXSetTexCoordGen2(int coord, int function, int source, u32 matrix, u8 normalize, u32 postMatrix);
void GXSetNumIndStages(u8 count);
void GXSetBlendMode(int type, int source, int destination, int logicOp);
void GXSetNumTevStages(u8 count);
void GXSetTevDirect(int stage);
void GXSetTevSwapMode(int stage, int rasterSwap, int textureSwap);
void GXSetTevOrder(int stage, int coord, int map, int channel);
void GXSetTevOp(int stage, int mode);
void GXSetTevColorIn(int stage, int a, int b, int c, int d);
void GXSetTevAlphaIn(int stage, int a, int b, int c, int d);
void GXSetTevColorOp(int stage, int op, int bias, int scale, u8 clamp, int output);
void GXSetTevAlphaOp(int stage, int op, int bias, int scale, u8 clamp, int output);
void GXSetVtxAttrFmt(int format, int attribute, int count, int type, u8 fraction);
void GXClearVtxDesc(void);
void GXSetVtxDesc(int attribute, int type);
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
    /* The texture that was loaded last. While it stays the same it need not be loaded again. */
    struct LoadingTexture {
        void Reset() {
            slot = GX_TEXMAP_NULL;
            texture = NULL;
        }

        int slot;
        void* texture;
        TextureFilter filter;
    };

    void SetupGX();
    void ResetTextureCache() { mLoadingTexture.Reset(); }

    static void SetupVertexFormat();
    static void SetupGXDefault();
    static void SetupGXWithColorMapping(Color min, Color max);
    static void SetupGXForI();
    static void SetupGXForRGBA();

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

/* Settings that all kinds of fonts share: no fog, one colour channel taken from the corners,
   one texture, normal blending by transparency. */
static void SetupGXCommon() {
    static Color fog(0x00000000);

    GXSetFog(GX_FOG_NONE, 0.0f, 0.0f, 0.0f, 0.0f, fog);
    GXSetTevSwapModeTable(GX_TEV_SWAP0, GX_CH_RED, GX_CH_GREEN, GX_CH_BLUE, GX_CH_ALPHA);
    GXSetZTexture(GX_ZT_DISABLE, GX_TF_Z8, 0);

    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, 0, GX_SRC_REG, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetChanCtrl(GX_COLOR1A1, 0, GX_SRC_REG, GX_SRC_REG, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);

    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, 0, GX_PTIDENTITY);
    GXSetNumIndStages(0);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_SET);
}

/* The texture cache is shared by all writers. */
CharWriter::LoadingTexture CharWriter::mLoadingTexture;

/* A corner consists of a position, a colour and a place in the texture (see PrintGlyph). */
inline void CharWriter::SetupVertexFormat() {
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_U16, 15);

    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
}

/* Pictures with their own transparency: multiply the picture with the text colour. */
inline void CharWriter::SetupGXDefault() {
    SetupGXCommon();

    GXSetNumTevStages(1);
    GXSetTevDirect(GX_TEVSTAGE0);
    GXSetTevSwapMode(GX_TEVSTAGE0, GX_TEV_SWAP0, GX_TEV_SWAP0);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevOp(GX_TEVSTAGE0, GX_MODULATE);

    SetupVertexFormat();
}

/* Pictures that only hold brightness: the text colour is used as it is, the brightness is the transparency. */
inline void CharWriter::SetupGXForI() {
    SetupGXCommon();

    GXSetNumTevStages(1);
    GXSetTevDirect(GX_TEVSTAGE0);
    GXSetTevSwapMode(GX_TEVSTAGE0, GX_TEV_SWAP0, GX_TEV_SWAP0);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_RASC);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_TEXA, GX_CA_RASA, GX_CA_ZERO);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);

    SetupVertexFormat();
}

inline void CharWriter::SetupGXForRGBA() {
    SetupGXDefault();
}

/* Prepares the graphics chip for drawing text; must be called before Print.
   A colour mapping goes first. Without one the format of the font picture decides. */
void CharWriter::SetupGX() {
    ResetTextureCache();

    if (mColorMapping.min != 0x00000000 || mColorMapping.max != 0xFFFFFFFF) {
        SetupGXWithColorMapping(mColorMapping.min, mColorMapping.max);
    } else if (mFont != NULL) {
        switch (mFont->GetTextureFormat()) {
        case GX_TF_I4:
        case GX_TF_I8:
            SetupGXForI();
            break;
        case GX_TF_IA4:
        case GX_TF_IA8:
            SetupGXDefault();
            break;
        case GX_TF_RGB565:
        case GX_TF_RGB5A3:
        case GX_TF_RGBA8:
            SetupGXForRGBA();
            break;
        default:
            SetupGXDefault();
            break;
        }
    } else {
        SetupGXDefault();
    }
}
} // namespace ut
} // namespace nw4hbm
