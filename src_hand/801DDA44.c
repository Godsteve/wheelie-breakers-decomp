/* wb-flags: -lang=c++ -inline auto -ipa file -Cpp_exceptions off -fp_contract off -use_lmw_stmw off -sdata 0 -sdata2 0 */
extern "C" void* const nw4hbm_ut_TagProcessorBase_w_vtable[];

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
/* Constructor of the tag processor for wide strings: it only sets the function table. */
TagProcessorBase<wchar_t>::TagProcessorBase() : mVtable(nw4hbm_ut_TagProcessorBase_w_vtable) {
}
} // namespace ut
} // namespace nw4hbm
