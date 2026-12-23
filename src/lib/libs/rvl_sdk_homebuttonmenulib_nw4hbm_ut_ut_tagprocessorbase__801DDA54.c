/* lib/libs/rvl_sdk_homebuttonmenulib_nw4hbm_ut_ut_tagprocessorbase__801DDA54.c: __dt__Q36nw4hbm2ut19TagProcessorBase<w>Fv. Belongs to lib/libs/rvl_sdk_homebuttonmenulib_nw4hbm_ut_ut_tagprocessorbase.c, kept apart because its declarations differ from its neighbours'. */
/* 801DDA54 size 0x40 likely: position in the library object order, behaviour and call structure */
#include "wb/libs.h"

/* wb-flags: -lang=c++ -inline auto -ipa file -Cpp_exceptions off -fp_contract off -use_lmw_stmw off -sdata 0 -sdata2 0 */
namespace nw4hbm {
namespace ut {
/* Handles control codes inside a text, such as a new line or a tab. Games can derive their own from it. */
template <typename T>
class TagProcessorBase {
public:
    ~TagProcessorBase();

    void* const* mVtable;
};

/* Nothing to clean up. The compiler adds the test that frees the memory after a "delete". */
template <>
/* Destructor of the tag processor for wide strings; there is nothing to clean up. */
TagProcessorBase<wchar_t>::~TagProcessorBase() {
}
} // namespace ut
} // namespace nw4hbm
