/* wb-flags: -lang=c++ -ipa file -inline auto -fp_contract off -Cpp_exceptions off -use_lmw_stmw off -sdata 0 -sdata2 0 -DNDEBUG=1 -DTARGET_RVL -i libs/ipl/include/global -i libs/ipl/libs/NW4R/include -i libs/ipl/libs/RVL_SDK/include -i libs/ipl/libs/MSL/include */
#include "wb/hbm_lyt.h"

using namespace nw4hbm;
using namespace nw4hbm::lyt;

#include <new>
#include <nw4r/lyt/bounding.h>

/* Takes memory from the layout allocator and builds an object in it.
 * Gives NULL when there is no memory left. */
template <class T, typename Block>
static T *CreateObject(Block block) {
    void *memory = Layout::AllocMemory(sizeof(T));
    if (memory) {
        return new (memory) T(block);
    } else {
        return NULL;
    }
}

template <class T, typename Block, typename Resources>
static T *CreateObject(Block block, Resources resources) {
    void *memory = Layout::AllocMemory(sizeof(T));
    if (memory) {
        return new (memory) T(block, resources);
    } else {
        return NULL;
    }
}

/* Creates the pane that a block of a layout file describes. The four letters of the block
 * ('pan1', 'pic1', 'txt1', 'wnd1', 'bnd1') choose the class. Other blocks are not panes and give NULL. */
Pane *Layout::BuildPaneObj(s32 kind, const void *data, const ResBlockSet &resources) {
    switch (kind) {
    case res::OBJECT_SIGNATURE_PANE: {
        const res::Pane *block = static_cast<const res::Pane *>(data);
        return CreateObject<Pane>(block);
    }
    case res::OBJECT_SIGNATURE_PICTURE: {
        const res::Picture *block = static_cast<const res::Picture *>(data);
        return CreateObject<Picture>(block, resources);
    }
    case res::OBJECT_SIGNATURE_TEXT_BOX: {
        const res::TextBox *block = static_cast<const res::TextBox *>(data);
        return CreateObject<TextBox>(block, resources);
    }
    case res::OBJECT_SIGNATURE_WINDOW: {
        const res::Window *block = static_cast<const res::Window *>(data);
        return CreateObject<Window>(block, resources);
    }
    case res::OBJECT_SIGNATURE_BOUNDING: {
        const res::Bounding *block = static_cast<const res::Bounding *>(data);
        return CreateObject<Bounding>(block, resources);
    }
    default:
        return NULL;
    }
}
