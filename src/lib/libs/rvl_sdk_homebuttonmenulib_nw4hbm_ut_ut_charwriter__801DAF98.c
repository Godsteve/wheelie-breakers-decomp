/* lib/libs/rvl_sdk_homebuttonmenulib_nw4hbm_ut_ut_charwriter__801DAF98.c: __ct__Q36nw4hbm2ut10CharWriterFv. Belongs to lib/libs/rvl_sdk_homebuttonmenulib_nw4hbm_ut_ut_charwriter.c, kept apart because its declarations differ from its neighbours'. */
/* 801DAF98 size 0x22C likely: position in the library object order, behaviour and call structure */
#include "wb/libs.h"

/* wb-flags: -lang=c++ -inline auto -ipa file -Cpp_exceptions off -fp_contract off -use_lmw_stmw off -sdata 0 -sdata2 0 */
struct GXColor {
    u8 r, g, b, a;
};

/* Values of the GX graphics library that are needed here. */
enum {
    GX_LINEAR = 1,
    GX_NEAR = 0,
    GX_TEXMAP_NULL = 255,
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

    CharWriter();

    void SetColorMapping(Color min, Color max);
    void SetTextColor(Color color);
    void SetGradationMode(int mode);
    void SetScale(f32 horizontal, f32 vertical);
    void SetCursor(f32 x, f32 y, f32 z);
    void EnableLinearFilter(bool atSmall, bool atLarge);
    void ResetColorMapping();
    void UpdateVertexColor();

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

/* Works out the colours of the four corners from the text colour and the gradation direction. */
inline void CharWriter::UpdateVertexColor() {
    mVertexColor.lu = mTextColor.start;
    mVertexColor.ru = mTextColor.gradationMode != GRADMODE_H ? mTextColor.start : mTextColor.end;
    mVertexColor.ld = mTextColor.gradationMode != GRADMODE_V ? mTextColor.start : mTextColor.end;
    mVertexColor.rd = mTextColor.gradationMode == GRADMODE_NONE ? mTextColor.start : mTextColor.end;

    /* the transparency of the whole writer is mixed in last */
    mVertexColor.lu.a = mVertexColor.lu.a * mAlpha / 255;
    mVertexColor.ru.a = mVertexColor.ru.a * mAlpha / 255;
    mVertexColor.ld.a = mVertexColor.ld.a * mAlpha / 255;
    mVertexColor.rd.a = mVertexColor.rd.a * mAlpha / 255;
}

inline void CharWriter::ResetColorMapping() {
    SetColorMapping(0x00000000, 0xFFFFFFFF);
}

inline void CharWriter::SetGradationMode(int mode) {
    mTextColor.gradationMode = mode;
    UpdateVertexColor();
}

inline void CharWriter::SetScale(f32 horizontal, f32 vertical) {
    mScale.x = horizontal;
    mScale.y = vertical;
}

inline void CharWriter::SetCursor(f32 x, f32 y, f32 z) {
    mCursorPos.x = x;
    mCursorPos.y = y;
    mCursorPos.z = z;
}

/* Smooth or hard edges when the text is drawn smaller or larger than the font picture. */
inline void CharWriter::EnableLinearFilter(bool atSmall, bool atLarge) {
    mFilter.atSmall = atSmall ? GX_LINEAR : GX_NEAR;
    mFilter.atLarge = atLarge ? GX_LINEAR : GX_NEAR;
}

/* A new writer: opaque white text at the origin in original size, without a font.
   The texture cache is shared by all writers, so it is cleared as well. */
CharWriter::CharWriter() : mAlpha(255), mIsWidthFixed(false), mFixedWidth(0.0f), mFont(NULL) {
    mLoadingTexture.Reset();
    ResetColorMapping();
    SetGradationMode(GRADMODE_NONE);
    SetTextColor(0xFFFFFFFF);
    SetScale(1.0f, 1.0f);
    SetCursor(0.0f, 0.0f, 0.0f);
    EnableLinearFilter(true, true);
}
} // namespace ut
} // namespace nw4hbm
