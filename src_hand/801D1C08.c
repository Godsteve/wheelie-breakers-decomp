/* wb-flags: -lang=c++ -inline auto -ipa file -Cpp_exceptions off -fp_contract off -use_lmw_stmw off -sdata 0 -sdata2 0 -i libs/ipl/include/global -i libs/ipl/libs/Runtime/include -i libs/ipl/libs/MSL/include -i libs/ipl/libs/RVL_SDK/include -i libs/ipl/libs/NW4R/include */
/* Based on lyt_layout.cpp of the CC0 project wii-ipl (libs/ipl/libs/NW4R/src/lyt). */
/* The table of virtual functions has a name of its own in the symbol list. The library's class would ask for the
 * compiler's name, so its declaration is set aside and the class is declared here with the table as a plain member. */
#define Layout LibraryLayout
#include "wb/nw4hbm_lyt.h"
#undef Layout

extern "C" void* nw4hbm_lyt_Layout_vtable[];

namespace nw4hbm {
namespace lyt {

class Layout {
public:
    Layout();

    /* 0x00 */ void** mpVirtualTable;
    /* 0x04 */ AnimTransformList mAnimTransList;
    /* 0x10 */ Pane* mpRootPane;
    /* 0x14 */ GroupContainer* mpGroupContainer;
    /* 0x18 */ Size mLayoutSize;
    /* 0x20 */ u8 mOriginType;
};

/* An empty layout: no animations, no panes, no groups, size 0, origin at the top left. */
Layout::Layout()
    : mpVirtualTable(nw4hbm_lyt_Layout_vtable), mpRootPane(NULL), mpGroupContainer(NULL), mLayoutSize(0.0f, 0.0f), mOriginType(0) {}

} // namespace lyt
} // namespace nw4hbm
