/* lib/libs/rvl_sdk_homebuttonmenulib_nw4hbm_lyt_lyt_pane_6__801D689C.c: LoadMtx__Q36nw4hbm3lyt4PaneFRCQ36nw4hbm3lyt8DrawInfo. Belongs to lib/libs/rvl_sdk_homebuttonmenulib_nw4hbm_lyt_lyt_pane_6.c, kept apart because its declarations differ from its neighbours'. */
/* 801D689C size 0x108 likely: position in the library object order, behaviour and call structure */
#include "wb/libs.h"

/* wb-flags: -lang=c++ -ipa file -inline auto -fp_contract off -Cpp_exceptions off -use_lmw_stmw off -sdata 0 -sdata2 0 -DNDEBUG=1 -DTARGET_RVL -i libs/ipl/include/global -i libs/ipl/libs/NW4R/include -i libs/ipl/libs/RVL_SDK/include -i libs/ipl/libs/MSL/include */
#include "wb/hbm_lyt.h"

using namespace nw4hbm;
using namespace nw4hbm::lyt;

/* Turns the y axis of a matrix over by changing the sign of its second column. */
static void ReverseYAxis(math::MTX34 *mtx) {
    mtx->m[0][1] = -mtx->m[0][1];
    mtx->m[1][1] = -mtx->m[1][1];
    mtx->m[2][1] = -mtx->m[2][1];
}

/* Gives the graphics chip the pane's position matrix. */
void Pane::LoadMtx(const DrawInfo &drawInfo) {
    math::MTX34 changed;
    MtxPtr mtx = NULL;

    if (drawInfo.IsMultipleViewMtxOnDraw()) {
        /* the camera was left out in CalculateMtx, so it is added here */
        math::MTX34Mult(&changed, &drawInfo.GetViewMtx(), &mGlbMtx);
        if (drawInfo.IsYAxisUp()) {
            ReverseYAxis(&changed);
        }
        mtx = changed;
    } else if (drawInfo.IsYAxisUp()) {
        /* work on a copy: the pane's own matrix must stay as it is */
        math::MTX34Copy(&changed, &mGlbMtx);
        ReverseYAxis(&changed);
        mtx = changed;
    } else {
        mtx = mGlbMtx;
    }

    GXLoadPosMtxImm(mtx, 0);
    GXSetCurrentMtx(0);
}
