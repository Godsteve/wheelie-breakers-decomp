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
