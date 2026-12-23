/* lib/libs/rvl_sdk_homebuttonmenulib_nw4hbm_lyt_lyt_layout__801D1D78.c: Build__Q36nw4hbm3lyt6LayoutFPCvPQ36nw4hbm3lyt16ResourceAccessor. Belongs to lib/libs/rvl_sdk_homebuttonmenulib_nw4hbm_lyt_lyt_layout.c, kept apart because its declarations differ from its neighbours'. */
/* 801D1D78 size 0x304 likely: position in the library object order, behaviour and call structure */
#include "wb/libs.h"

/* wb-flags: -lang=c++ -inline auto -ipa file -Cpp_exceptions off -fp_contract off -use_lmw_stmw off -sdata 0 -sdata2 0 -i libs/ipl/include/global -i libs/ipl/libs/Runtime/include -i libs/ipl/libs/MSL/include -i libs/ipl/libs/RVL_SDK/include -i libs/ipl/libs/NW4R/include */
/* Based on lyt_layout.cpp of the CC0 project wii-ipl (libs/ipl/libs/NW4R/src/lyt). */
#include "wb/nw4hbm_lyt.h"

namespace nw4hbm {
namespace lyt {

/* These functions are the same in the public library and are listed under its names (nw4r instead of nw4hbm). */
extern "C" {
bool TestFileHeader__Q34nw4r3lyt6detailFRCQ44nw4r3lyt3res16BinaryFileHeaderUl(const res::BinaryFileHeader& header, u32 signature);
void AppendChild__Q34nw4r3lyt4PaneFPQ34nw4r3lyt4Pane(Pane* self, Pane* pChild);
void AppendGroup__Q34nw4r3lyt14GroupContainerFPQ34nw4r3lyt5Group(GroupContainer* self, Group* pGroup);
}

/* Creates an object in the memory of the layout library; NULL when no memory is left. */
template <class T> static T* CreateObject() {
    void* pMemory = Layout::AllocMemory(sizeof(T));

    if (pMemory != NULL) {
        return new (pMemory) T();
    }

    return NULL;
}

/* Takes memory from the layout allocator and builds an object in it. NULL if there is no memory left. */
template <class T, typename Param1, typename Param2> static T* CreateObject(Param1 param1, Param2 param2) {
    void* pMemory = Layout::AllocMemory(sizeof(T));

    if (pMemory != NULL) {
        return new (pMemory) T(param1, param2);
    }

    return NULL;
}

/* Builds the panes and groups of a layout from a .brlyt file. The file is a header followed by blocks, each with a
 * four letter kind and its size. Returns false when it is not a layout file. */
bool Layout::Build(const void* pLayoutFile, ResourceAccessor* pAccessor) {
    const res::BinaryFileHeader* pHeader = static_cast<const res::BinaryFileHeader*>(pLayoutFile);

    if (!TestFileHeader__Q34nw4r3lyt6detailFRCQ44nw4r3lyt3res16BinaryFileHeaderUl(
            *pHeader, res::FILE_HEADER_SIGNATURE_LAYOUT)) {
        return false;
    }

    /* lists that the panes of the file share; the file has them in front of the panes */
    ResBlockSet lists = {};
    lists.pResAccessor = pAccessor;

    Pane* pParent = NULL;
    Pane* pLastPane = NULL;

    bool hasRootGroup = false;
    int groupDepth = 0;

    void* pData = reinterpret_cast<void*>(reinterpret_cast<u32>(pLayoutFile) + pHeader->headerSize);

    for (int i = 0; i < pHeader->dataBlocks; i++) {
        res::DataBlockHeader* pBlock = static_cast<res::DataBlockHeader*>(pData);

        switch (detail::GetSignatureInt(pBlock->kind)) {
        case res::OBJECT_SIGNATURE_LAYOUT: {
            res::Layout* pLayout = static_cast<res::Layout*>(pData);

            mOriginType = pLayout->originType != ORIGINTYPE_TOPLEFT;
            mLayoutSize = pLayout->layoutSize;
            break;
        }
        case res::OBJECT_SIGNATURE_TEXTURE_LIST:
            lists.pTextureList = static_cast<res::TextureList*>(pData);
            break;
        case res::OBJECT_SIGNATURE_FONT_LIST:
            lists.pFontList = static_cast<res::FontList*>(pData);
            break;
        case res::OBJECT_SIGNATURE_MATERIAL_LIST:
            lists.pMaterialList = static_cast<res::MaterialList*>(pData);
            break;

        case res::OBJECT_SIGNATURE_PANE:
        case res::OBJECT_SIGNATURE_BOUNDING:
        case res::OBJECT_SIGNATURE_PICTURE:
        case res::OBJECT_SIGNATURE_TEXT_BOX:
        case res::OBJECT_SIGNATURE_WINDOW: {
            Pane* pPane = BuildPaneObj(detail::GetSignatureInt(pBlock->kind), pData, lists);

            if (pPane != NULL) {
                /* the first pane is the root, all others hang below it */
                if (mpRootPane == NULL) {
                    mpRootPane = pPane;
                }

                if (pParent != NULL) {
                    AppendChild__Q34nw4r3lyt4PaneFPQ34nw4r3lyt4Pane(pParent, pPane);
                }

                pLastPane = pPane;
            }
            break;
        }

        /* the panes between these two marks are children of the pane before the first mark */
        case res::OBJECT_SIGNATURE_PANE_CHILD_START:
            pParent = pLastPane;
            break;
        case res::OBJECT_SIGNATURE_PANE_CHILD_END:
            pLastPane = pParent;
            pParent = pLastPane->GetParent();
            break;

        case res::OBJECT_SIGNATURE_GROUP:
            /* the first group stands for the container, the real groups are its children */
            if (!hasRootGroup) {
                hasRootGroup = true;
                mpGroupContainer = CreateObject<GroupContainer>();
            } else if (mpGroupContainer != NULL && groupDepth == 1) {
                Group* pGroup = CreateObject<Group>(reinterpret_cast<const res::Group*>(pBlock), mpRootPane);

                if (pGroup != NULL) {
                    AppendGroup__Q34nw4r3lyt14GroupContainerFPQ34nw4r3lyt5Group(mpGroupContainer, pGroup);
                }
            }
            break;
        case res::OBJECT_SIGNATURE_GROUP_CHILD_START:
            groupDepth++;
            break;
        case res::OBJECT_SIGNATURE_GROUP_CHILD_END:
            groupDepth--;
            break;
        }

        pData = reinterpret_cast<void*>(reinterpret_cast<u32>(pData) + pBlock->size);
    }

    return true;
}

} // namespace lyt
} // namespace nw4hbm
