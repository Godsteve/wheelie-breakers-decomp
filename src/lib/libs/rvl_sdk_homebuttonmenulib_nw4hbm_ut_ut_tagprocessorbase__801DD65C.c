/* lib/libs/rvl_sdk_homebuttonmenulib_nw4hbm_ut_ut_tagprocessorbase__801DD65C.c: __ct__Q36nw4hbm2ut19TagProcessorBase<c>Fv. Belongs to lib/libs/rvl_sdk_homebuttonmenulib_nw4hbm_ut_ut_tagprocessorbase.c, kept apart because its declarations differ from its neighbours'. */
/* 801DD65C size 0x10 likely: char version */
#include "wb/libs.h"

/* wb-flags: -lang=c++ -inline auto -ipa file -Cpp_exceptions off -fp_contract off -use_lmw_stmw off -sdata 0 -sdata2 0 */
extern "C" void* const nw4hbm_ut_TagProcessorBase_c_vtable[];

namespace nw4hbm {
namespace ut {
/* Handles control codes inside a text, such as a new line or a tab. Games can derive their own from it. */
template <typename T>
class TagProcessorBase {
public:
    TagProcessorBase();

    void* const* mVtable;
};

/* There is nothing to set up but the table of virtual functions. */
template <>
/* Constructor of the tag processor for normal strings: it only sets the function table. */
TagProcessorBase<char>::TagProcessorBase() : mVtable(nw4hbm_ut_TagProcessorBase_c_vtable) {
}
} // namespace ut
} // namespace nw4hbm
