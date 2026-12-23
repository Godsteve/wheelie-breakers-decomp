/* lib/libs/rvl_sdk_homebuttonmenulib_nw4hbm_lyt_lyt_material__801D2A3C.c: __ct__Q36nw4hbm3lyt8MaterialFPCQ46nw4hbm3lyt3res8MaterialRCQ36nw4hbm3lyt11ResBlockSet. Belongs to lib/libs/rvl_sdk_homebuttonmenulib_nw4hbm_lyt_lyt_material.c, kept apart because its declarations differ from its neighbours'. */
/* 801D2A3C size 0x124C likely: position in the library object order, behaviour and call structure */
#include "wb/libs.h"

/* wb-flags: -lang=c++ -ipa file -inline auto -fp_contract off -Cpp_exceptions off -use_lmw_stmw off -sdata 0 -sdata2 0 -DNDEBUG=1 -DTARGET_RVL -i src_hand -i libs/ipl/include/global -i libs/ipl/libs/NW4R/include -i libs/ipl/libs/RVL_SDK/include -i libs/ipl/libs/MSL/include */
#include "wb/hbm_lyt.h"
/* The compiler makes the table of virtual functions where the destructor is, and the constructor needs it. */
#include "801D3C88.c"
#include <new>

using namespace nw4hbm;
using namespace nw4hbm::lyt;

#include "wb/hbm_material.h"

/* Default colours, and no optional drawing settings yet. */
inline void Material::Init() {
    mTevCols[TEVCOLOR_REG0] = sBlack;
    mTevCols[TEVCOLOR_REG1] = sWhite;
    mTevCols[TEVCOLOR_REG2] = sWhite;

    InitBitGXNums(&mGXMemCap);
    InitBitGXNums(&mGXMemNum);

    mbUserAllocated = false;
    mpGXMem = NULL;
}

/* Stores the name. A name that fills the whole field has no zero at its end. */
inline void Material::SetName(const char *name) {
    strncpy(mName, name, sizeof(mName));
}

/* The four functions below change how many entries of a kind are in use. New entries get starting values. */
inline void Material::SetTextureNum(u8 count) {
    if (count) {
        GXTexObj *textures = GetTexMapAry();
        for (u32 i = mGXMemNum.texMap; i < count; i++) {
            memset(&textures[i], 0, sizeof(*textures));
        }
        mGXMemNum.texMap = count;
    }
}

inline void Material::SetTexCoordGenNum(u8 count) {
    if (count) {
        TexCoordGen *const generators = GetTexCoordGenAry();
        for (u32 i = mGXMemNum.texCoordGen; i < count; i++) {
            generators[i] = TexCoordGen();
        }
        mGXMemNum.texCoordGen = count;
    }
}

inline void Material::SetTevStageNum(u8 count) {
    if (count) {
        TevStage *stages = GetTevStageAry();
        for (u32 i = mGXMemNum.tevStage; i < count; i++) {
            stages[i] = TevStage();
        }
        mGXMemNum.tevStage = count;
    }
}

inline void Material::SetIndStageNum(u8 count) {
    if (count) {
        IndirectStage *stages = GetIndirectStageAry();
        for (u32 i = mGXMemNum.indStage; i < count; i++) {
            stages[i] = IndirectStage();
        }
        mGXMemNum.indStage = count;
    }
}

/* Sets up one of the textures from a texture file. */
inline void Material::SetTexture(u8 index, TPLPalette *file) {
    GXTexObj *texture = &GetTexMapAry()[index];
    detail::InitGXTexObjFromTPL(texture, file, 0);
}

/* Creates a material from its block in the layout file. Behind the fixed part of the block stand the
 * optional settings, one kind after the other; 'offset' walks through them. The file may hold more
 * entries than the graphics chip can use: those are skipped, but still counted for the offset. */
Material::Material(const res::Material *block, const ResBlockSet &resources) : mAnimList() {
    Init();
    SetName(block->name);

    for (int i = 0; i < (int)ARRAY_LENGTH(mTevCols); i++) {
        mTevCols[i] = block->tevCols[i];
    }
    for (int i = 0; i < (int)ARRAY_LENGTH(mTevKCols); i++) {
        mTevKCols[i] = block->tevKCols[i];
    }

    u32 offset = sizeof(res::Material);

    const res::TexMap *const textureEntries = detail::ConvertOffsToPtr<res::TexMap>(block, offset);
    offset += block->resNum.GetTexMapNum() * sizeof(res::TexMap);

    const TexSRT *const fileTransforms = detail::ConvertOffsToPtr<TexSRT>(block, offset);
    offset += block->resNum.GetTexSRTNum() * sizeof(TexSRT);

    const TexCoordGen *const fileGenerators = detail::ConvertOffsToPtr<TexCoordGen>(block, offset);
    offset += block->resNum.GetTexCoordGenNum() * sizeof(TexCoordGen);

    u8 textureCount = ut::Min<u8>(block->resNum.GetTexMapNum(), GX_MAX_TEXMAP);
    u8 transformCount = ut::Min<u8>(block->resNum.GetTexSRTNum(), MAX_TEX_SRT);
    u8 generatorCount = ut::Min<u8>(block->resNum.GetTexCoordGenNum(), GX_MAX_TEXCOORD);

    bool hasChanCtrl = block->resNum.GetChanCtrlNum() != 0;
    bool hasMatColor = block->resNum.GetMatColNum() != 0;
    bool hasTevSwap = block->resNum.HasTevSwapTable();
    bool hasAlphaCompare = block->resNum.HasAlphaCompare();
    bool hasBlendMode = block->resNum.HasBlendMode();

    u8 indirectTransformCount = ut::Min<u8>(block->resNum.GetIndTexSRTNum(), MAX_IND_SRT);
    u8 indirectStageCount = ut::Min<u8>(block->resNum.GetIndTexStageNum(), GX_MAX_INDTEXSTAGE);
    u8 tevStageCount = ut::Min<u8>(block->resNum.GetTevStageNum(), GX_MAX_TEVSTAGE);

    ReserveGXMem(textureCount, transformCount, generatorCount, tevStageCount, hasTevSwap, indirectStageCount,
                 indirectTransformCount, hasChanCtrl, hasMatColor, hasAlphaCompare, hasBlendMode);

    /* without memory the material stays empty, but it can be used */
    if (mpGXMem != NULL) {
        SetTextureNum(textureCount);
        if (textureCount) {
            /* the names stand behind the list; their offsets count from the first entry */
            const res::Texture *const names =
                detail::ConvertOffsToPtr<res::Texture>(resources.pTextureList, sizeof(*resources.pTextureList));
            GXTexObj *const textures = GetTexMapAry();

            for (u8 i = 0; i < mGXMemNum.texMap; i++) {
                const char *fileName =
                    detail::ConvertOffsToPtr<char>(names, names[textureEntries[i].texIdx].nameStrOffset);
                void *file = resources.pResAccessor->GetResource(RESOURCE_TYPE_TEXTURE, fileName, NULL);

                SetTexture(i, static_cast<TPLPalette *>(file));
                /* the layout decides about repeating the texture, not the texture file */
                GXInitTexObjWrapMode(&textures[i], static_cast<GXTexWrapMode>(textureEntries[i].wrapS),
                                     static_cast<GXTexWrapMode>(textureEntries[i].wrapT));
            }
        }

        TexSRT *transforms = GetTexSRTAry();
        for (int i = 0; i < transformCount; i++) {
            transforms[i].translate = fileTransforms[i].translate;
            transforms[i].rotate = fileTransforms[i].rotate;
            transforms[i].scale = fileTransforms[i].scale;
        }

        TexCoordGen *generators = GetTexCoordGenAry();
        SetTexCoordGenNum(generatorCount);
        for (int i = 0; i < mGXMemNum.texCoordGen; i++) {
            generators[i] = fileGenerators[i];
        }

        if (hasChanCtrl) {
            const ChanCtrl *source = detail::ConvertOffsToPtr<ChanCtrl>(block, offset);
            *GetChanCtrlAry() = *source;
            offset += sizeof(ChanCtrl);
        }

        if (hasMatColor) {
            const ut::Color *source = detail::ConvertOffsToPtr<ut::Color>(block, offset);
            *GetMatColAry() = *source;
            offset += sizeof(ut::Color);
        }

        if (hasTevSwap) {
            const TevSwapMode *source = detail::ConvertOffsToPtr<TevSwapMode>(block, offset);
            TevSwapMode *tables = GetTevSwapAry();
            for (int i = 0; i < GX_MAX_TEVSWAP; i++) {
                tables[i] = source[i];
            }
            offset += GX_MAX_TEVSWAP * sizeof(TevSwapMode);
        }

        if (indirectTransformCount) {
            TexSRT *indirectTransforms = GetIndTexSRTAry();
            const TexSRT *source = detail::ConvertOffsToPtr<TexSRT>(block, offset);
            for (int i = 0; i < indirectTransformCount; i++) {
                indirectTransforms[i] = source[i];
            }
        }
        offset += sizeof(TexSRT) * block->resNum.GetIndTexSRTNum();

        if (indirectStageCount) {
            SetIndStageNum(indirectStageCount);

            IndirectStage *stages = GetIndirectStageAry();
            const IndirectStage *source = detail::ConvertOffsToPtr<IndirectStage>(block, offset);
            for (int i = 0; i < indirectStageCount; i++) {
                stages[i] = source[i];
            }
        }
        offset += sizeof(IndirectStage) * block->resNum.GetIndTexStageNum();

        if (tevStageCount) {
            SetTevStageNum(tevStageCount);

            TevStage *stages = GetTevStageAry();
            const TevStage *source = detail::ConvertOffsToPtr<TevStage>(block, offset);
            for (int i = 0; i < tevStageCount; i++) {
                stages[i] = source[i];
            }
        }
        offset += sizeof(TevStage) * block->resNum.GetTevStageNum();

        if (hasAlphaCompare) {
            const AlphaCompare *source = detail::ConvertOffsToPtr<AlphaCompare>(block, offset);
            *GetAlphaComparePtr() = *source;
            offset += sizeof(AlphaCompare);
        }

        if (hasBlendMode) {
            const BlendMode *source = detail::ConvertOffsToPtr<BlendMode>(block, offset);
            *GetBlendModePtr() = *source;
            offset += sizeof(BlendMode);
        }
    }
}
