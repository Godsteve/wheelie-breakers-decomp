/* lib/libs/rvl_sdk_homebuttonmenulib_nw4hbm_lyt_lyt_picture_3__801D6FD4.c: GetRuntimeTypeInfo__Q36nw4hbm3lyt7PictureCFv. Belongs to lib/libs/rvl_sdk_homebuttonmenulib_nw4hbm_lyt_lyt_picture_3.c, kept apart because its declarations differ from its neighbours'. */
/* 801D6FD4 size 0xC likely: position in the library object order, behaviour and call structure */
#include "wb/libs.h"

/* wb-flags: -lang=c++ -ipa file -inline auto -fp_contract off -Cpp_exceptions off -use_lmw_stmw off -sdata 0 -sdata2 0 */
namespace nw4hbm {
namespace ut {
namespace detail {
struct RuntimeTypeInfo {
    /* 0x0 */ const RuntimeTypeInfo *parent;      /* the class this one is built on */
};
}
}

namespace lyt {
/* only the part of the class that is needed here */
class Picture {
public:
    const ut::detail::RuntimeTypeInfo *GetRuntimeTypeInfo() const;
    static const ut::detail::RuntimeTypeInfo typeInfo;
};

/* Tells which kind of pane this is. The library compares these addresses to find out
 * whether a pane may be treated as a Picture. */
const ut::detail::RuntimeTypeInfo *Picture::GetRuntimeTypeInfo() const {
    return &typeInfo;
}
}
}
