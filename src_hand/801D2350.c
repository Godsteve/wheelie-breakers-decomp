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
