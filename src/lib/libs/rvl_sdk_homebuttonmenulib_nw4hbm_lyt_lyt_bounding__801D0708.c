/* lib/libs/rvl_sdk_homebuttonmenulib_nw4hbm_lyt_lyt_bounding__801D0708.c: __ct__Q36nw4hbm3lyt8BoundingFPCQ46nw4hbm3lyt3res8BoundingRCQ36nw4hbm3lyt11ResBlockSet. Belongs to lib/libs/rvl_sdk_homebuttonmenulib_nw4hbm_lyt_lyt_bounding.c, kept apart because its declarations differ from its neighbours'. */
/* 801D0708 size 0x3C likely: position in the library object order, behaviour and call structure */
#include "wb/libs.h"

/* wb-flags: -lang=c++ -inline auto -ipa file -Cpp_exceptions off -fp_contract off -use_lmw_stmw off -sdata 0 -sdata2 0 -i libs/ipl/include/global -i libs/ipl/libs/Runtime/include -i libs/ipl/libs/MSL/include -i libs/ipl/libs/RVL_SDK/include -i libs/ipl/libs/NW4R/include */
/* Based on lyt_bounding.cpp of the CC0 project wii-ipl (libs/ipl/libs/NW4R/src/lyt). */
#include "wb/nw4hbm_lyt.h"

using namespace nw4hbm;
using namespace nw4hbm::lyt;

/* The table of virtual functions has a name of its own in the symbol list, so the constructor is written out
 * the way the compiler builds it: base class first, then the table. */
extern "C" {
extern void* nw4hbm_lyt_Bounding_vtable[];
Pane* __ct__Q36nw4hbm3lyt4PaneFPCQ46nw4hbm3lyt3res4Pane(Pane* self, const res::Pane* pBlock);
}

/* Creates a bounding pane from its block of the layout file. It has no material and no text,
 * so the lists of shared resources (the third argument) are not used. */
extern "C" Bounding* __ct__Q36nw4hbm3lyt8BoundingFPCQ46nw4hbm3lyt3res8BoundingRCQ36nw4hbm3lyt11ResBlockSet(
    Bounding* self, const res::Bounding* pBlock, const ResBlockSet* pResources) {
    __ct__Q36nw4hbm3lyt4PaneFPCQ46nw4hbm3lyt3res4Pane(self, pBlock);
    *reinterpret_cast<void***>(self) = nw4hbm_lyt_Bounding_vtable;
    return self;
}
