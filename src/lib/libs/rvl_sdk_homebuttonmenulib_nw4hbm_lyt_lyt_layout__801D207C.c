/* lib/libs/rvl_sdk_homebuttonmenulib_nw4hbm_lyt_lyt_layout__801D207C.c: CreateAnimTransform__Q36nw4hbm3lyt6LayoutFPCvPQ36nw4hbm3lyt16ResourceAccessor. Belongs to lib/libs/rvl_sdk_homebuttonmenulib_nw4hbm_lyt_lyt_layout.c, kept apart because its declarations differ from its neighbours'. */
/* 801D207C size 0x188 likely: position in the library object order, behaviour and call structure */
#include "wb/libs.h"

/* wb-flags: -lang=c++ -inline auto -ipa file -Cpp_exceptions off -fp_contract off -use_lmw_stmw off -sdata 0 -sdata2 0 -i libs/ipl/include/global -i libs/ipl/libs/Runtime/include -i libs/ipl/libs/MSL/include -i libs/ipl/libs/RVL_SDK/include -i libs/ipl/libs/NW4R/include */
/* Based on lyt_layout.cpp of the CC0 project wii-ipl (libs/ipl/libs/NW4R/src/lyt). */
#include "wb/nw4hbm_lyt.h"

namespace nw4hbm {
namespace lyt {

/* These functions are the same in the public library and are listed under its names (nw4r instead of nw4hbm). */
extern "C" {
bool TestFileHeader__Q34nw4r3lyt6detailFRCQ44nw4r3lyt3res16BinaryFileHeader(const res::BinaryFileHeader& header);
}

/* Creates an animation from an animation file and adds it to the layout. The layout destroys it later.
 * Returns NULL when the file is not valid or no memory is left. */
AnimTransform* Layout::CreateAnimTransform(const void* pAnimFile, ResourceAccessor* pAccessor) {
    const res::BinaryFileHeader* pHeader = static_cast<const res::BinaryFileHeader*>(pAnimFile);

    if (!TestFileHeader__Q34nw4r3lyt6detailFRCQ44nw4r3lyt3res16BinaryFileHeader(*pHeader)) {
        return NULL;
    }

    const res::AnimationBlock* pAnimBlock = NULL;
    const res::DataBlockHeader* pBlock = detail::ConvertOffsToPtr<res::DataBlockHeader>(pHeader, pHeader->headerSize);
    AnimTransform* pResult = NULL;

    for (int i = 0; i < pHeader->dataBlocks; i++) {
        switch (detail::GetSignatureInt(pBlock->kind)) {
        case res::OBJECT_SIGNATURE_PANE_ANIM:
            /* either the common kind of file (RLAN), or a file that holds one sort of animation only */
            switch (detail::GetSignatureInt(pHeader->signature)) {
            case res::FILE_HEADER_SIGNATURE_ANIMATION:
            case res::AnimationInfo::ANIM_INFO_PANE_PAIN_SRT:
            case res::AnimationInfo::ANIM_INFO_PANE_VISIBILITY:
            case res::AnimationInfo::ANIM_INFO_PANE_VERTEX_COLOR:
            case res::AnimationInfo::ANIM_INFO_MATERIAL_COLOR:
            case res::AnimationInfo::ANIM_INFO_MATERIAL_TEXTURE_SRT:
            case res::AnimationInfo::ANIM_INFO_MATERIAL_TEXTURE_PATTERN: {
                void* pMemory = AllocMemory(sizeof(AnimTransformBasic));
                AnimTransformBasic* pAnim = pMemory != NULL ? new (pMemory) AnimTransformBasic() : NULL;

                if (pAnim != NULL) {
                    pAnimBlock = reinterpret_cast<const res::AnimationBlock*>(pBlock);

                    pAnim->SetResource(pAnimBlock, pAccessor);
                    pResult = pAnim;
                }
                break;
            }
            }

            if (pResult != NULL) {
                mAnimTransList.PushBack(pResult);
            }
            break;
        }

        pBlock = detail::ConvertOffsToPtr<res::DataBlockHeader>(pBlock, pBlock->size);
    }

    return pResult;
}

} // namespace lyt
} // namespace nw4hbm
