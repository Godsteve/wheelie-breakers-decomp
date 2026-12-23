/* lib/libs/rvl_sdk_homebuttonmenulib_nw4hbm_lyt_lyt_layout__801D2350.c: SetTagProcessor__Q36nw4hbm3lyt6LayoutFPQ36nw4hbm2ut19TagProcessorBase<w>. Belongs to lib/libs/rvl_sdk_homebuttonmenulib_nw4hbm_lyt_lyt_layout.c, kept apart because its declarations differ from its neighbours'. */
/* 801D2350 size 0x1A4 likely: position in the library object order, behaviour and call structure */
#include "wb/libs.h"

/* wb-flags: -lang=c++ -ipa file -inline auto -fp_contract off -Cpp_exceptions off -use_lmw_stmw off -sdata 0 -sdata2 0 -DNDEBUG=1 -DTARGET_RVL -i libs/ipl/include/global -i libs/ipl/libs/NW4R/include -i libs/ipl/libs/RVL_SDK/include -i libs/ipl/libs/MSL/include */
#include "wb/hbm_lyt.h"

using namespace nw4hbm;
using namespace nw4hbm::lyt;

/* Hands the tag processor to every text box below a pane. The compiler unrolls the
 * recursion a few levels deep, which is why the machine code looks much longer. */
static void SetTagProcessorBelow(Pane *pane, ut::WideTagProcessor *tagProcessor) {
    TextBox *textBox = ut::DynamicCast<TextBox *>(pane);
    if (textBox != NULL) {
        textBox->SetTagProcessor(tagProcessor);
    }

    PaneList::Iterator child = pane->GetChildList().GetBeginIter();
    for (; child != pane->GetChildList().GetEndIter(); child++) {
        SetTagProcessorBelow(&*child, tagProcessor);
    }
}

/* Sets the object that interprets control codes in the text of this layout. */
void Layout::SetTagProcessor(ut::WideTagProcessor *tagProcessor) {
    SetTagProcessorBelow(mpRootPane, tagProcessor);
}
