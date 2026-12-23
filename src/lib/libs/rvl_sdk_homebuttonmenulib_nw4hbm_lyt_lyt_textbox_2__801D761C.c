/* lib/libs/rvl_sdk_homebuttonmenulib_nw4hbm_lyt_lyt_textbox_2__801D761C.c: DrawSelf__Q36nw4hbm3lyt7TextBoxFRCQ36nw4hbm3lyt8DrawInfo. Belongs to lib/libs/rvl_sdk_homebuttonmenulib_nw4hbm_lyt_lyt_textbox_2.c, kept apart because its declarations differ from its neighbours'. */
/* 801D761C size 0x568 likely: position in the library object order, behaviour and call structure */
#include "wb/libs.h"

void MultipleAlpha__Q34nw4r3lyt6detailFQ34nw4r2ut5ColorUc(void *arg0, void *arg1, u32 arg2);
void * nw4hbm_ut_TextWriterBase_w_ctor(void *arg0);
/* wb-flags: -lang=c++ -ipa file -inline auto -fp_contract off -Cpp_exceptions off -use_lmw_stmw off -sdata 0 -sdata2 0 -DNDEBUG=1 -DTARGET_RVL -i src_hand -i libs/ipl/include/global -i libs/ipl/libs/NW4R/include -i libs/ipl/libs/RVL_SDK/include -i libs/ipl/libs/MSL/include */
#include "wb/hbm_lyt.h"
/* All functions of the original file share one table of constants. The destructor stands in front of
 * this function and puts its numbers there first, so it has to be in this file as well. */
#include "801D73B4.c"

using namespace nw4hbm;
using namespace nw4hbm::lyt;

#include "wb/hbm_text_box.h"

/* These library functions are listed under other names. The first one is the constructor of the
 * text writer; as a function that returns a new writer it can be used without its real name. */
extern "C" {
ut::WideTextWriter nw4hbm_ut_TextWriterBase_w_ctor();
f32 nw4hbm_ut_TextWriterBase_w_Print(ut::WideTextWriter *self, const wchar_t *text, int length);
f32 nw4hbm_ut_TextWriterBase_w_PrintString(ut::WideTextWriter *self, const wchar_t *text);
ut::Color MultipleAlpha__Q34nw4r3lyt6detailFQ34nw4r2ut5ColorUc(const ut::Color color, u8 alpha);
void SetGradationMode__Q34nw4r2ut10CharWriterFQ44nw4r2ut10CharWriter13GradationMode(
    ut::CharWriter *self, ut::CharWriter::GradationMode mode);
void SetTextColor__Q34nw4r2ut10CharWriterFQ34nw4r2ut5ColorQ34nw4r2ut5Color(
    ut::CharWriter *self, ut::Color start, ut::Color end);
}

namespace {
u8 ClampColor(s16 value);

/* The graphics chip can work with colours below 0 and above 255, the text writer cannot. */
ut::Color GetColor(const GXColorS10 &source) {
    GXColor color;
    color.r = ClampColor(source.r);
    color.g = ClampColor(source.g);
    color.b = ClampColor(source.b);
    color.a = ClampColor(source.a);
    return color;
}

/* Limits a colour value to the range of a byte. */
u8 ClampColor(s16 value) {
    return value < 0 ? 0 : (value > 255 ? 255 : value);
}
}

/* Draws the text line by line. Lines that are wider than the box are broken. */
void TextBox::DrawSelf(const DrawInfo &drawInfo) {
    if (mTextBuf == NULL || mpFont == NULL || mpMaterial == NULL) {
        return;
    }

    LoadMtx(drawInfo);

    ut::WideTextWriter writer = nw4hbm_ut_TextWriterBase_w_ctor();

    writer.SetFont(*mpFont);
    writer.SetFontSize(mFontSize.width, mFontSize.height);
    writer.SetLineSpace(mLineSpace);
    writer.SetCharSpace(mCharSpace);

    /* the colour runs from top to bottom only if the two are different */
    ut::Color top = MultipleAlpha__Q34nw4r3lyt6detailFQ34nw4r2ut5ColorUc(mTextColors[TEXTCOLOR_TOP], mGlbAlpha);
    ut::Color bottom = MultipleAlpha__Q34nw4r3lyt6detailFQ34nw4r2ut5ColorUc(mTextColors[TEXTCOLOR_BOTTOM], mGlbAlpha);
    SetGradationMode__Q34nw4r2ut10CharWriterFQ44nw4r2ut10CharWriter13GradationMode(
        &writer, top != bottom ? ut::CharWriter::GRADMODE_V : ut::CharWriter::GRADMODE_NONE);
    SetTextColor__Q34nw4r2ut10CharWriterFQ34nw4r2ut5ColorQ34nw4r2ut5Color(&writer, top, bottom);

    /* the material colours replace black and white of the font picture */
    ut::Color black = GetColor(mpMaterial->GetTevColor(TEVCOLOR_REG0));
    ut::Color white = GetColor(mpMaterial->GetTevColor(TEVCOLOR_REG1));
    writer.SetColorMapping(black, white);

    if (mpTagProcessor) {
        writer.SetTagProcessor(mpTagProcessor);
    }
    writer.SetupGX();

    ut::Rect textRect = GetTextDrawRect(&writer);
    f32 share = GetTextMagH();
    wchar_t *line = mTextBuf;
    f32 textWidth = textRect.GetWidth();
    writer.SetCursor(textRect.left, textRect.top);

    for (int remaining = mTextLen; remaining > 0;) {
        f32 lineWidth;
        bool isTooWide;
        int count = CalcLineLength(&lineWidth, &writer, line, remaining, mSize.width, &isTooWide);

        /* a short line is moved inside the text according to the alignment */
        f32 indent = share * (textWidth - lineWidth);
        writer.SetCursorX(textRect.left + indent);
        nw4hbm_ut_TextWriterBase_w_Print(&writer, line, count);

        if (isTooWide) {
            /* the text has no line break here, so one is added */
            nw4hbm_ut_TextWriterBase_w_PrintString(&writer, L"\n");
        }

        line += count;
        remaining -= count;
    }
}
