/* lib/libs/rvl_sdk_homebuttonmenulib_nw4hbm_lyt_lyt_window_3__801DAB7C/lyt_window.cpp: __sinit_\lyt_window_cpp. Belongs to lib/libs/rvl_sdk_homebuttonmenulib_nw4hbm_lyt_lyt_window_3.c, kept apart because its declarations differ from its neighbours'. */
/* 801DAB7C size 0x14 proven: listed in the .ctors table at 80243414; static initialiser */
#include "wb/libs.h"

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
