/* lib/libs/rvl_sdk_homebuttonmenulib_nw4hbm_lyt_lyt_picture__801D6BE4.c: __dt__Q36nw4hbm3lyt7PictureFv. Belongs to lib/libs/rvl_sdk_homebuttonmenulib_nw4hbm_lyt_lyt_picture.c, kept apart because its declarations differ from its neighbours'. */
/* 801D6BE4 size 0xD0 likely: position in the library object order, behaviour and call structure */
#include "wb/libs.h"

/* wb-flags: -lang=c++ -ipa file -inline auto -fp_contract off -Cpp_exceptions off -use_lmw_stmw off -sdata 0 -sdata2 0 -DNDEBUG=1 -DTARGET_RVL -i libs/ipl/include/global -i libs/ipl/libs/NW4R/include -i libs/ipl/libs/RVL_SDK/include -i libs/ipl/libs/MSL/include */
#include "wb/hbm_lyt.h"

using namespace nw4hbm;
using namespace nw4hbm::lyt;

/* Frees the material and the texture coordinates; ~Pane does the rest. The material pointer
 * is cleared so that ~Pane does not free it a second time. */
Picture::~Picture() {
    if (mpMaterial != NULL && !mpMaterial->IsUserAllocated()) {
        mpMaterial->~Material();
        Layout::FreeMemory(mpMaterial);
        mpMaterial = NULL;
    }
    mTexCoordAry.Free();
}
