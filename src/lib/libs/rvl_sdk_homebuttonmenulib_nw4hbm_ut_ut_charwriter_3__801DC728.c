/* lib/libs/rvl_sdk_homebuttonmenulib_nw4hbm_ut_ut_charwriter_3__801DC728.c: SetupGXWithColorMapping__Q36nw4hbm2ut10CharWriterFQ36nw4hbm2ut5ColorQ36nw4hbm2ut5Color. Belongs to lib/libs/rvl_sdk_homebuttonmenulib_nw4hbm_ut_ut_charwriter_3.c, kept apart because its declarations differ from its neighbours'. */
/* 801DC728 size 0x360 likely: position in the library object order, behaviour and call structure */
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
    GX_TEVSTAGE1 = 1,
    GX_TEXMAP0 = 0,
    GX_TEXMAP_NULL = 255,
    GX_TEXCOORD_NULL = 255,
    GX_COLOR_NULL = 255,
    GX_TEVREG0 = 1,
    GX_TEVREG1 = 2,
    GX_TEVPREV = 0,
    GX_CC_C0 = 2,
    GX_CC_C1 = 4,
    GX_CC_TEXC = 8,
    GX_CC_ZERO = 15,
    GX_CC_RASC = 10,
    GX_CC_CPREV = 0,
    GX_CA_A0 = 1,
    GX_CA_A1 = 2,
    GX_CA_TEXA = 4,
    GX_CA_ZERO = 7,
    GX_CA_APREV = 0,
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
void GXSetTevColorIn(int stage, int a, int b, int c, int d);
void GXSetTevAlphaIn(int stage, int a, int b, int c, int d);
void GXSetTevColorOp(int stage, int op, int bias, int scale, u8 clamp, int output);
void GXSetTevAlphaOp(int stage, int op, int bias, int scale, u8 clamp, int output);
void GXSetTevColor(int reg, GXColor color);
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

class Font;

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

    static void SetupVertexFormat();
    static void SetupGXWithColorMapping(Color min, Color max);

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

/* Prepares the graphics chip for text whose colours are mapped: black of the font picture becomes
   min and white becomes max. The second stage then multiplies this with the text colour. */
void CharWriter::SetupGXWithColorMapping(Color min, Color max) {
    SetupGXCommon();

    GXSetNumTevStages(2);
    GXSetTevDirect(GX_TEVSTAGE0);
    GXSetTevDirect(GX_TEVSTAGE1);
    GXSetTevSwapMode(GX_TEVSTAGE0, GX_TEV_SWAP0, GX_TEV_SWAP0);
    GXSetTevSwapMode(GX_TEVSTAGE1, GX_TEV_SWAP0, GX_TEV_SWAP0);

    /* stage 0: blend from min to max by the brightness of the picture */
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    GXSetTevColor(GX_TEVREG0, min);
    GXSetTevColor(GX_TEVREG1, max);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_C0, GX_CC_C1, GX_CC_TEXC, GX_CC_ZERO);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_A0, GX_CA_A1, GX_CA_TEXA, GX_CA_ZERO);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);

    /* stage 1: multiply with the colour of the corner */
    GXSetTevOrder(GX_TEVSTAGE1, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetTevColorIn(GX_TEVSTAGE1, GX_CC_ZERO, GX_CC_CPREV, GX_CC_RASC, GX_CC_ZERO);
    GXSetTevAlphaIn(GX_TEVSTAGE1, GX_CA_ZERO, GX_CA_APREV, GX_CA_RASA, GX_CA_ZERO);
    GXSetTevColorOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
    GXSetTevAlphaOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);

    SetupVertexFormat();
}
} // namespace ut
} // namespace nw4hbm
