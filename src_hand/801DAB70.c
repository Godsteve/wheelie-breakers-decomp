/* wb-flags: -lang=c++ -inline auto -ipa file -Cpp_exceptions off -fp_contract off -use_lmw_stmw off -sdata 0 -sdata2 0 */
namespace nw4hbm {
namespace ut {
namespace detail {
/* Run-time type record of a class: it only points to the record of the parent class. */
struct RuntimeTypeInfo {
    const RuntimeTypeInfo* mParentTypeInfo;
};
} // namespace detail
} // namespace ut

namespace lyt {
class Window {
public:
    const ut::detail::RuntimeTypeInfo* GetRuntimeTypeInfo() const;

    static ut::detail::RuntimeTypeInfo typeInfo;
};

/* Tells which class this pane belongs to. DynamicCast compares the returned address. */
const ut::detail::RuntimeTypeInfo* Window::GetRuntimeTypeInfo() const {
    return &typeInfo;
}
} // namespace lyt
} // namespace nw4hbm
