/* lib/libs/rvl_sdk_homebuttonmenulib_nw4hbm_lyt_lyt_pane__801D5B48.c: __ct__Q36nw4hbm3lyt4PaneFPCQ46nw4hbm3lyt3res4Pane. Belongs to lib/libs/rvl_sdk_homebuttonmenulib_nw4hbm_lyt_lyt_pane.c, kept apart because its declarations differ from its neighbours'. */
/* 801D5B48 size 0x128 likely: position in the library object order, behaviour and call structure */
#include "wb/libs.h"

/* wb-flags: -lang=c++ -ipa file -inline auto -fp_contract off -Cpp_exceptions off -use_lmw_stmw off -sdata 0 -sdata2 0 -DNDEBUG=1 -DTARGET_RVL -i src_hand -i libs/ipl/include/global -i libs/ipl/libs/NW4R/include -i libs/ipl/libs/RVL_SDK/include -i libs/ipl/libs/MSL/include */
#include "wb/hbm_lyt.h"
/* The compiler makes the table of virtual functions where the destructor is, and the constructor needs it. */
#include "801D5C70.c"

using namespace nw4hbm;
using namespace nw4hbm::lyt;

/* Fills in the values every new pane starts with. */
inline void Pane::Init() {
    mpParent = NULL;
    mpMaterial = NULL;
    mbUserAllocated = false;
}

/* Stores the name. A name that fills the whole field has no zero at its end. */
inline void Pane::SetName(const char *name) {
    strncpy(mName, name, sizeof(mName));
}

/* Stores the text that the maker of the layout attached to the pane. */
inline void Pane::SetUserData(const char *userData) {
    strncpy(mUserData, userData, sizeof(mUserData));
}

/* Creates a pane from its block in the layout file. */
Pane::Pane(const res::Pane *block) {
    Init();

    mBasePosition = block->basePosition;
    SetName(block->name);
    SetUserData(block->userData);

    mTranslate = block->translate;
    mRotate = block->rotate;
    mScale = block->scale;
    mSize = block->size;

    /* the parent has not been drawn yet, so the pane's own transparency is all there is */
    mAlpha = block->alpha;
    mGlbAlpha = mAlpha;

    mFlag = block->flag;
}
