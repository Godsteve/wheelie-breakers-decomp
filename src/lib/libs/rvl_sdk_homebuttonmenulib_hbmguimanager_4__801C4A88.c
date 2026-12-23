/* lib/libs/rvl_sdk_homebuttonmenulib_hbmguimanager_4__801C4A88.c: GetRuntimeTypeInfo__Q36nw4hbm3lyt4PaneCFv. Belongs to lib/libs/rvl_sdk_homebuttonmenulib_hbmguimanager_4.c, kept apart because its declarations differ from its neighbours'. */
/* 801C4A88 size 0xC likely: vtable slot */
#include "wb/libs.h"

/* wb-flags: -ipa file -inline auto -fp_contract off -Cpp_exceptions off -use_lmw_stmw off -sdata 0 -sdata2 0 */
typedef struct TypeInfo {
    const struct TypeInfo *parent;
} TypeInfo;

extern const TypeInfo typeInfo__Q36nw4hbm3lyt4Pane;

/* Names the class of a layout pane. DynamicCast walks from here up through the
   parents to find out whether an object is of the wanted type. */
const TypeInfo *GetRuntimeTypeInfo__Q36nw4hbm3lyt4PaneCFv(void) {
    return &typeInfo__Q36nw4hbm3lyt4Pane;
}
