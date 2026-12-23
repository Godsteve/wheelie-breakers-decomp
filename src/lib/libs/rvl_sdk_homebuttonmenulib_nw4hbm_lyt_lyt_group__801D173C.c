/* lib/libs/rvl_sdk_homebuttonmenulib_nw4hbm_lyt_lyt_group__801D173C.c: __ct__Q36nw4hbm3lyt5GroupFPCQ46nw4hbm3lyt3res5GroupPQ36nw4hbm3lyt4Pane. Belongs to lib/libs/rvl_sdk_homebuttonmenulib_nw4hbm_lyt_lyt_group.c, kept apart because its declarations differ from its neighbours'. */
/* 801D173C size 0x10C likely: copies name, links panes */
#include "wb/libs.h"

void memcpy(u32 arg0, u32 arg1, s32 arg2);
/* wb-flags: -lang=c++ -inline auto -ipa file -Cpp_exceptions off -fp_contract off -use_lmw_stmw off -sdata 0 -sdata2 0 -i libs/ipl/include/global -i libs/ipl/libs/Runtime/include -i libs/ipl/libs/MSL/include -i libs/ipl/libs/RVL_SDK/include -i libs/ipl/libs/NW4R/include */
/* Based on lyt_group.cpp of the CC0 project wii-ipl (libs/ipl/libs/NW4R/src/lyt). */
/* The table of virtual functions has a name of its own in the symbol list. The library's class would ask for the
 * compiler's name, so its declaration is set aside and the class is declared here with the table as a plain member. */
#define Group LibraryGroup
#include "wb/nw4hbm_lyt.h"
#undef Group

extern "C" void* nw4hbm_lyt_Group_vtable[];

namespace nw4hbm {
namespace lyt {

namespace res {
/* the header of the group in the layout file, the names of the panes follow it */
struct Group : public LibraryGroup {};
} // namespace res

class Group {
public:
    Group(const res::Group* pBlock, Pane* pRootPane);
    void AppendPane(Pane* pPane);

    /* 0x00 */ void** mpVirtualTable;
    /* 0x04 */ ut::LinkListNode mLink;
    /* 0x0C */ PaneLinkList mPaneLinkList;
    /* 0x18 */ char mName[16];
    /* 0x28 */ bool mbUserAllocated;
};

/* Adds one pane to the group. The link lies in the memory of the layout library; without memory the pane is left out. */
inline void Group::AppendPane(Pane* pPane) {
    void* pMemory = Layout::AllocMemory(sizeof(detail::PaneLink));

    if (pMemory != NULL) {
        detail::PaneLink* pLink = new (pMemory) detail::PaneLink();

        pLink->mTarget = pPane;
        mPaneLinkList.PushBack(pLink);
    }
}

/* Reads a pane group from the layout file: the name of the group, followed by the names of its panes.
 * Every pane that really exists in the layout is linked to the group. */
Group::Group(const res::Group* pBlock, Pane* pRootPane) : mpVirtualTable(nw4hbm_lyt_Group_vtable) {
    mbUserAllocated = false;

    /* names have a fixed length of 16 characters and no closing zero */
    std::memcpy(mName, pBlock->name, sizeof(mName));

    const char* pPaneNames = detail::ConvertOffsToPtr<char>(pBlock, sizeof(*pBlock));

    for (int i = 0; i < pBlock->paneNum; i++) {
        Pane* pPane = pRootPane->FindPaneByName(pPaneNames + i * (int)sizeof(pBlock->name), true);

        if (pPane != NULL) {
            AppendPane(pPane);
        }
    }
}

} // namespace lyt
} // namespace nw4hbm
