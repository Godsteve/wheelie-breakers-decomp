/* lib/libs/rvl_sdk_homebuttonmenulib_nw4hbm_lyt_lyt_layout__801D1A68/lyt_layout.cpp. Whole file, kept in src_hand/units/lyt_layout.cpp */
/* wb-unit: 801D1A68 801D1A68 */
/* wb-flags: -lang=c++ -inline auto -ipa file -Cpp_exceptions off -fp_contract off -use_lmw_stmw off -sdata 0 -sdata2 0 -i libs/ipl/include/global -i libs/ipl/libs/Runtime/include -i libs/ipl/libs/MSL/include -i libs/ipl/libs/RVL_SDK/include -i libs/ipl/libs/NW4R/include */
/* wb-raw: library file, needs nothing in front of it */
/* Helper of nw4hbm::lyt::Layout in the Home Button menu, the first function of lyt_layout.cpp.
 * Based on that file of the CC0 project wii-ipl (libs/ipl/libs/NW4R/src/lyt).
 *
 * It stands alone here because the compiler puts the name of the file into the names of file-local functions.
 * "force_export" keeps it although its caller, Layout::SetTagProcessor (801D2350), is not in this file. */
#include "wb/nw4hbm_lyt.h"

namespace {

using namespace nw4hbm;
using namespace nw4hbm::lyt;

/* Gives every text box below a pane, and the pane itself if it is one, the object that carries out the control codes
 * in its text (line breaks, tabs and the like). */
__declspec(force_export) void SetTagProcessorImpl(Pane* pPane, ut::WideTagProcessor* pTagProcessor) {
    TextBox* pTextBox = ut::DynamicCast<TextBox*>(pPane);

    if (pTextBox != NULL) {
        pTextBox->SetTagProcessor(pTagProcessor);
    }

    for (PaneList::Iterator it = pPane->GetChildList().GetBeginIter(); it != pPane->GetChildList().GetEndIter(); it++) {
        SetTagProcessorImpl(&*it, pTagProcessor);
    }
}

} // namespace
