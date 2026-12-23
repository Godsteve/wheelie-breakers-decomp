/* lib/libs/rvl_sdk_homebuttonmenulib_nw4hbm_lyt_lyt_pane_4__801D6094.c: CalculateMtx__Q36nw4hbm3lyt4PaneFRCQ36nw4hbm3lyt8DrawInfo. Belongs to lib/libs/rvl_sdk_homebuttonmenulib_nw4hbm_lyt_lyt_pane_4.c, kept apart because its declarations differ from its neighbours'. */
/* 801D6094 size 0x300 likely: position in the library object order, behaviour and call structure */
#include "wb/libs.h"

/* wb-flags: -lang=c++ -ipa file -inline auto -fp_contract off -Cpp_exceptions off -use_lmw_stmw off -sdata 0 -sdata2 0 -DNDEBUG=1 -DTARGET_RVL -i src_hand -i libs/ipl/include/global -i libs/ipl/libs/NW4R/include -i libs/ipl/libs/RVL_SDK/include -i libs/ipl/libs/MSL/include */
#include "wb/hbm_lyt.h"
/* All functions of the original file share one table of constants. GetPaneRect stands in front of
 * this function and puts its 0.0 there first, so it has to be in this file as well. */
#include "801D5DF4.c"

using namespace nw4hbm;
using namespace nw4hbm::lyt;

/* Passes the call on to all child panes. */
inline void Pane::CalculateMtxChild(const DrawInfo &drawInfo) {
    PaneList::Iterator child = mChildList.GetBeginIter();
    for (; child != mChildList.GetEndIter(); child++) {
        child->CalculateMtx(drawInfo);
    }
}

/* Works out where the pane stands on the screen and how transparent it is, then does the same
 * for its children, which move and fade together with it. */
void Pane::CalculateMtx(const DrawInfo &drawInfo) {
    const f32 alphaToFraction = 1.0f / 255.0f;

    if (!IsVisible() && !drawInfo.IsInvisiblePaneCalculateMtx()) {
        return;
    }

    /* own matrix: scale first, then rotate around x, y and z, then move */
    {
        math::MTX34 result;
        math::MTX34 step;
        math::MTX34 rotation;

        {
            math::VEC2 scale(mScale);
            if (drawInfo.IsLocationAdjust() && IsLocationAdjust()) {
                /* evens out the different width of 4:3 and 16:9 screens */
                scale.x *= drawInfo.GetLocationAdjustScale().x;
                scale.y *= drawInfo.GetLocationAdjustScale().y;
            }
            MTXScale(step, scale.x, scale.y, 1.0f);
        }

        MTXRotRad(rotation, 'x', MTXDegToRad(mRotate.x));
        MTXConcat(rotation, step, result);

        MTXRotRad(rotation, 'y', MTXDegToRad(mRotate.y));
        MTXConcat(rotation, result, step);

        MTXRotRad(rotation, 'z', MTXDegToRad(mRotate.z));
        MTXConcat(rotation, step, result);

        MTXTransApply(result, mMtx, mTranslate.x, mTranslate.y, mTranslate.z);
    }

    /* add the parent; the root pane takes the camera instead, unless LoadMtx does that later */
    if (mpParent != NULL) {
        math::MTX34Mult(&mGlbMtx, &mpParent->mGlbMtx, &mMtx);
    } else if (drawInfo.IsMultipleViewMtxOnDraw()) {
        mGlbMtx = mMtx;
    } else {
        math::MTX34Mult(&mGlbMtx, &drawInfo.GetViewMtx(), &mMtx);
    }

    if (drawInfo.IsInfluencedAlpha() && mpParent != NULL) {
        mGlbAlpha = mAlpha * drawInfo.GetGlobalAlpha();
    } else {
        mGlbAlpha = mAlpha;
    }

    /* If the children fade with this pane, its transparency is multiplied into the
     * drawing state for them and taken out again afterwards. */
    f32 oldAlpha = drawInfo.GetGlobalAlpha();
    bool wasInfluenced = drawInfo.IsInfluencedAlpha();
    bool passAlphaOn = IsInfluencedAlpha() && mAlpha != 0xFF;

    if (passAlphaOn) {
        DrawInfo &state = const_cast<DrawInfo &>(drawInfo);
        state.SetGlobalAlpha(oldAlpha * mAlpha * alphaToFraction);
        state.SetInfluencedAlpha(true);
    }

    CalculateMtxChild(drawInfo);

    if (passAlphaOn) {
        DrawInfo &state = const_cast<DrawInfo &>(drawInfo);
        state.SetGlobalAlpha(oldAlpha);
        state.SetInfluencedAlpha(wasInfluenced);
    }
}
