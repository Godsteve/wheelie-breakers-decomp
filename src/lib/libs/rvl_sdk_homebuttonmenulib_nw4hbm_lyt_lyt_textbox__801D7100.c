/* lib/libs/rvl_sdk_homebuttonmenulib_nw4hbm_lyt_lyt_textbox__801D7100.c: __ct__Q36nw4hbm3lyt7TextBoxFPCQ46nw4hbm3lyt3res7TextBoxRCQ36nw4hbm3lyt11ResBlockSet. Belongs to lib/libs/rvl_sdk_homebuttonmenulib_nw4hbm_lyt_lyt_textbox.c, kept apart because its declarations differ from its neighbours'. */
/* 801D7100 size 0x2B4 likely: position in the library object order, behaviour and call structure */
#include "wb/libs.h"

s32 ** __ct__Q34nw4r2ut7ResFontFv(s32 **arg0);
/* wb-flags: -lang=c++ -ipa file -inline auto -fp_contract off -Cpp_exceptions off -use_lmw_stmw off -sdata 0 -sdata2 0 -DNDEBUG=1 -DTARGET_RVL -i src_hand -i libs/ipl/include/global -i libs/ipl/libs/NW4R/include -i libs/ipl/libs/RVL_SDK/include -i libs/ipl/libs/MSL/include */
#include "wb/hbm_lyt.h"
/* The compiler makes the table of virtual functions where the destructor is, and the constructor needs it. */
#include "801D73B4.c"
#include <new>

using namespace nw4hbm;
using namespace nw4hbm::lyt;

/* These functions of the font class are listed under their nw4r names. */
extern "C" {
ut::ResFont *__ct__Q34nw4r2ut7ResFontFv(void *memory);
bool SetResource__Q34nw4r2ut7ResFontFPv(ut::ResFont *self, void *file);
}

/* Creates a font object in memory that was already taken from the allocator. */
static inline ut::ResFont *ConstructFont(void *memory) {
    ut::ResFont *font = static_cast<ut::ResFont *>(memory);
    if (font != NULL) {
        font = __ct__Q34nw4r2ut7ResFontFv(font);
    }
    return font;
}

/* Fills in the values every new text box starts with and makes room for the text. */
inline void TextBox::Init(u16 textLength) {
    mTextBuf = NULL;
    mTextBufBytes = 0;
    mTextLen = 0;

    mpFont = NULL;
    mFontSize = Size(0.0f, 0.0f);

    SetTextPositionH(HORIZONTALPOSITION_CENTER);
    SetTextPositionV(VERTICALPOSITION_CENTER);

    mLineSpace = 0.0f;
    mCharSpace = 0.0f;
    mpTagProcessor = NULL;

    memset(&mTextBoxFlag, 0, sizeof(mTextBoxFlag));

    if (textLength != 0) {
        AllocStringBuffer(textLength);
    }
}

/* Creates a text box from its block in the layout file: text, colours, font and material. */
TextBox::TextBox(const res::TextBox *block, const ResBlockSet &resources) : Pane(block) {
    /* the sizes in the file are in bytes and count the end mark */
    u16 bufferLength = block->textBufBytes / sizeof(wchar_t);
    if (bufferLength) {
        bufferLength = bufferLength - 1;
    }
    Init(bufferLength);

    if (block->textStrBytes >= 2 && mTextBuf != NULL) {
        const wchar_t *text = detail::ConvertOffsToPtr<wchar_t>(block, block->textStrOffset);
        const u16 length = block->textStrBytes / sizeof(wchar_t) - 1;
        SetString(text, 0, length);
    }

    for (int i = 0; i < (int)ARRAY_LENGTH(mTextColors); i++) {
        mTextColors[i] = block->textCols[i];
    }

    mFontSize = block->fontSize;
    mTextPosition = block->textPosition;
    mCharSpace = block->charSpace;
    mLineSpace = block->lineSpace;

    /* A font that is already loaded is shared. Otherwise the text box makes one from the font file
     * and remembers that it has to destroy it. */
    const res::Font *fonts = detail::ConvertOffsToPtr<res::Font>(resources.pFontList, sizeof(*resources.pFontList));
    const char *fontName = detail::ConvertOffsToPtr<char>(fonts, fonts[block->fontIdx].nameStrOffset);

    if (ut::Font *font = resources.pResAccessor->GetFont(fontName)) {
        mpFont = font;
    } else if (void *fontFile = resources.pResAccessor->GetResource('font', fontName, NULL)) {
        if (void *memory = Layout::AllocMemory(sizeof(ut::ResFont))) {
            ut::ResFont *newFont = ConstructFont(memory);
            bool isLoaded = SetResource__Q34nw4r2ut7ResFontFPv(newFont, fontFile);

            mpFont = newFont;
            mTextBoxFlag.allocFont = true;
        }
    }

    if (void *memory = Layout::AllocMemory(sizeof(Material))) {
        /* the material list starts with a table of offsets, counted from the list's own start */
        const u32 *offsets = detail::ConvertOffsToPtr<u32>(resources.pMaterialList, sizeof(*resources.pMaterialList));
        const res::Material *material =
            detail::ConvertOffsToPtr<res::Material>(resources.pMaterialList, offsets[block->materialIdx]);

        mpMaterial = new (memory) Material(material, resources);
    }
}
