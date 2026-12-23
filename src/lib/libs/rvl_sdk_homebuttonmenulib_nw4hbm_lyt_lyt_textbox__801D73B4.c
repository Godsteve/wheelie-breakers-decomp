/* lib/libs/rvl_sdk_homebuttonmenulib_nw4hbm_lyt_lyt_textbox__801D73B4.c: __dt__Q36nw4hbm3lyt7TextBoxFv. Belongs to lib/libs/rvl_sdk_homebuttonmenulib_nw4hbm_lyt_lyt_textbox.c, kept apart because its declarations differ from its neighbours'. */
/* 801D73B4 size 0x190 likely: position in the library object order, behaviour and call structure */
#include "wb/libs.h"

/* wb-flags: -lang=c++ -ipa file -inline auto -fp_contract off -Cpp_exceptions off -use_lmw_stmw off -sdata 0 -sdata2 0 -DNDEBUG=1 -DTARGET_RVL -i libs/ipl/include/global -i libs/ipl/libs/NW4R/include -i libs/ipl/libs/RVL_SDK/include -i libs/ipl/libs/MSL/include */
#include "wb/hbm_lyt.h"

using namespace nw4hbm;
using namespace nw4hbm::lyt;

/* Sets the font. A font the text box created itself is destroyed first. */
inline void TextBox::SetFont(const ut::Font *font) {
    if (mTextBoxFlag.allocFont) {
        mpFont->~Font();
        Layout::FreeMemory(const_cast<ut::Font *>(mpFont));
        mTextBoxFlag.allocFont = false;
    }

    mpFont = font;

    if (mpFont) {
        SetFontSize(Size(mpFont->GetWidth(), mpFont->GetHeight()));
    } else {
        SetFontSize(Size(0.0f, 0.0f));
    }
}

/* Lets go of font, material and text; ~Pane does the rest. The material pointer is
 * cleared so that ~Pane does not free it a second time. */
TextBox::~TextBox() {
    SetFont(NULL);

    if (mpMaterial != NULL && !mpMaterial->IsUserAllocated()) {
        mpMaterial->~Material();
        Layout::FreeMemory(mpMaterial);
        mpMaterial = NULL;
    }

    FreeStringBuffer();
}
