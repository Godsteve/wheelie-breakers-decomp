/* lib/libs/rvl_sdk_homebuttonmenulib_nw4hbm_lyt_lyt_material__801D3D38.c: ReserveGXMem__Q36nw4hbm3lyt8MaterialFUcUcUcUcbUcUcbbbb. Belongs to lib/libs/rvl_sdk_homebuttonmenulib_nw4hbm_lyt_lyt_material.c, kept apart because its declarations differ from its neighbours'. */
/* 801D3D38 size 0x778 likely: position in the library object order, behaviour and call structure */
#include "wb/libs.h"

/* wb-flags: -lang=c++ -ipa file -inline auto -fp_contract off -Cpp_exceptions off -use_lmw_stmw off -sdata 0 -sdata2 0 -DNDEBUG=1 -DTARGET_RVL -i libs/ipl/include/global -i libs/ipl/libs/NW4R/include -i libs/ipl/libs/RVL_SDK/include -i libs/ipl/libs/MSL/include */
#include "wb/hbm_lyt.h"

using namespace nw4hbm;
using namespace nw4hbm::lyt;

#include "wb/hbm_material.h"

/* Starting values for texture transforms: no movement, no rotation, original size. */
static void ResetTransforms(TexSRT *transforms, u32 count) {
    for (u32 i = 0; i < count; i++) {
        transforms[i].translate = math::VEC2(0.0f, 0.0f);
        transforms[i].rotate = 0.0f;
        transforms[i].scale = math::VEC2(1.0f, 1.0f);
    }
}

/* Gets memory for the given numbers of drawing settings and fills in starting values.
 * Memory that is already large enough is kept. Otherwise it is replaced, and the old settings are lost. */
void Material::ReserveGXMem(u8 textureCount, u8 transformCount, u8 texCoordGenCount, u8 tevStageCount,
                            bool useTevSwap, u8 indirectStageCount, u8 indirectTransformCount, bool useChanCtrl,
                            bool useMatColor, bool useAlphaCompare, bool useBlendMode) {
    int tevSwapCount = useTevSwap ? 1 : 0;
    int chanCtrlCount = useChanCtrl ? 1 : 0;
    int matColorCount = useMatColor ? 1 : 0;
    int alphaCompareCount = useAlphaCompare ? 1 : 0;
    int blendModeCount = useBlendMode ? 1 : 0;

    if (mGXMemCap.texMap >= textureCount && mGXMemCap.texSRT >= transformCount &&
        mGXMemCap.texCoordGen >= texCoordGenCount && mGXMemCap.tevStage >= tevStageCount &&
        mGXMemCap.tevSwap >= tevSwapCount && mGXMemCap.indStage >= indirectStageCount &&
        mGXMemCap.indSRT >= indirectTransformCount && mGXMemCap.chanCtrl >= chanCtrlCount &&
        mGXMemCap.matCol >= matColorCount && mGXMemCap.alpComp >= alphaCompareCount &&
        mGXMemCap.blendMode >= blendModeCount) {
        return;
    }

    if (mpGXMem != NULL) {
        Layout::FreeMemory(mpGXMem);
        mpGXMem = NULL;
        InitBitGXNums(&mGXMemCap);
        InitBitGXNums(&mGXMemNum);
    }

    /* the first group are the settings of four bytes each */
    mpGXMem = Layout::AllocMemory(4 * (matColorCount + chanCtrlCount + texCoordGenCount + tevSwapCount +
                                       alphaCompareCount + blendModeCount + indirectStageCount) +
                                  ((int)sizeof(TexSRT) * transformCount) + ((int)sizeof(GXTexObj) * textureCount) +
                                  ((int)sizeof(TexSRT) * indirectTransformCount) +
                                  ((int)sizeof(TevStage) * tevStageCount));
    if (mpGXMem == NULL) {
        return;
    }

    mGXMemCap.texMap = textureCount;
    mGXMemCap.texSRT = transformCount;
    mGXMemCap.texCoordGen = texCoordGenCount;
    mGXMemCap.indSRT = indirectTransformCount;
    mGXMemCap.indStage = indirectStageCount;
    mGXMemCap.tevSwap = tevSwapCount;
    mGXMemCap.tevStage = tevStageCount;
    mGXMemCap.chanCtrl = chanCtrlCount;
    mGXMemCap.matCol = matColorCount;
    mGXMemCap.alpComp = alphaCompareCount;
    mGXMemCap.blendMode = blendModeCount;

    /* Textures, coordinates and stages are added later, one by one. Everything else is in use from the start. */
    mGXMemNum.texSRT = mGXMemCap.texSRT;
    ResetTransforms(GetTexSRTAry(), mGXMemNum.texSRT);

    mGXMemNum.indSRT = mGXMemCap.indSRT;
    ResetTransforms(GetIndTexSRTAry(), mGXMemNum.indSRT);

    mGXMemNum.chanCtrl = mGXMemCap.chanCtrl;
    if (mGXMemNum.chanCtrl) {
        *GetChanCtrlAry() = ChanCtrl();
    }

    mGXMemNum.matCol = mGXMemCap.matCol;
    if (mGXMemNum.matCol) {
        *GetMatColAry() = ut::Color::WHITE;
    }

    /* the first table leaves the colours alone, the others spread one channel over all three */
    mGXMemNum.tevSwap = mGXMemCap.tevSwap;
    if (mGXMemNum.tevSwap) {
        TevSwapMode *tables = GetTevSwapAry();
        tables[GX_TEV_SWAP0].Set(GX_CH_RED, GX_CH_GREEN, GX_CH_BLUE, GX_CH_ALPHA);
        tables[GX_TEV_SWAP1].Set(GX_CH_RED, GX_CH_RED, GX_CH_RED, GX_CH_ALPHA);
        tables[GX_TEV_SWAP2].Set(GX_CH_GREEN, GX_CH_GREEN, GX_CH_GREEN, GX_CH_ALPHA);
        tables[GX_TEV_SWAP3].Set(GX_CH_BLUE, GX_CH_BLUE, GX_CH_BLUE, GX_CH_ALPHA);
    }

    mGXMemNum.alpComp = mGXMemCap.alpComp;
    if (mGXMemNum.alpComp) {
        *GetAlphaComparePtr() = AlphaCompare();
    }

    mGXMemNum.blendMode = mGXMemCap.blendMode;
    if (mGXMemNum.blendMode) {
        *GetBlendModePtr() = BlendMode();
    }
}
