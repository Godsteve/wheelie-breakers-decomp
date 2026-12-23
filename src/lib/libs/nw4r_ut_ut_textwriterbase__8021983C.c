/* lib/libs/nw4r_ut_ut_textwriterbase__8021983C.c: GetLineHeight__Q34nw4r2ut17TextWriterBase<c>CFv. Belongs to lib/libs/nw4r_ut_ut_textwriterbase.c, kept apart because its declarations differ from its neighbours'. */
/* 8021983C size 0x7C likely: font GetLineFeed plus line space */
#include "wb/libs.h"

/* wb-flags: -inline auto -ipa file -fp_contract off */
#pragma cplusplus on
#include "types.h"

namespace nw4r {
namespace ut {

class Font { /* only the virtual functions up to GetLineFeed */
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
};

class CharWriter { /* size 0x4C */
public:
    const Font *GetFont() const { return font; }
    f32 GetScaleV() const { return scaleY; }

    /* 0x00 */ u8 unk00[0x24];
    /* 0x24 */ f32 scaleX;
    /* 0x28 */ f32 scaleY;
    /* 0x2C */ u8 unk2C[0x1C];
    /* 0x48 */ const Font *font;
};

template <typename T> class TextWriterBase : public CharWriter { /* size 0x64 */
public:
    f32 GetLineHeight() const;

    /* 0x4C */ f32 widthLimit;
    /* 0x50 */ f32 charSpace;
    /* 0x54 */ f32 lineSpace;
    /* 0x58 */ s32 tabWidth;
    /* 0x5C */ u32 drawFlag;
    /* 0x60 */ void *tagProcessor;
};

/* Height of one line of text: the line distance of the font at the current scale plus the extra space set by
 * the user. Without a font only the extra space counts. */
template <typename T> f32 TextWriterBase<T>::GetLineHeight() const {
    const Font *font = GetFont();
    int lineFeed = font != NULL ? font->GetLineFeed() : 0;
    return lineSpace + GetScaleV() * lineFeed;
}

/* This file holds the version for texts with 8-bit characters. */
template f32 TextWriterBase<char>::GetLineHeight() const;

}
}

#pragma cplusplus reset
