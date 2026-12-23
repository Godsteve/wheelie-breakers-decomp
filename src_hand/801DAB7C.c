/* wb-flags: -lang=c++ -inline auto -ipa file -Cpp_exceptions off -fp_contract off -use_lmw_stmw off -sdata 0 -sdata2 0 */
namespace nw4hbm {
namespace ut {
namespace detail {
/* Run-time type record of a class: it only points to the record of the parent class. */
struct RuntimeTypeInfo {
    explicit RuntimeTypeInfo(const RuntimeTypeInfo* parent) : mParentTypeInfo(parent) {}

    const RuntimeTypeInfo* mParentTypeInfo;
};
} // namespace detail
} // namespace ut

namespace lyt {
class Pane {
public:
    static ut::detail::RuntimeTypeInfo typeInfo;
};

class Window : public Pane {
public:
    static ut::detail::RuntimeTypeInfo typeInfo;
};

/* A Window is a Pane. The record is filled in when the program starts;
   the compiler makes the start-up function from this definition. */
ut::detail::RuntimeTypeInfo Window::typeInfo(&Pane::typeInfo);
} // namespace lyt
} // namespace nw4hbm
