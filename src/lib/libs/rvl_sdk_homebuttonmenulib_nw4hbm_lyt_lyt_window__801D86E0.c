/* lib/libs/rvl_sdk_homebuttonmenulib_nw4hbm_lyt_lyt_window__801D86E0.c: __ct__Q36nw4hbm3lyt6WindowFPCQ46nw4hbm3lyt3res6WindowRCQ36nw4hbm3lyt11ResBlockSet. Belongs to lib/libs/rvl_sdk_homebuttonmenulib_nw4hbm_lyt_lyt_window.c, kept apart because its declarations differ from its neighbours'. */
/* 801D86E0 size 0x210 likely: position in the library object order, behaviour and call structure */
#include "wb/libs.h"

/* wb-flags: -lang=c++ -ipa file -inline auto -fp_contract off -Cpp_exceptions off -use_lmw_stmw off -sdata 0 -sdata2 0 -DNDEBUG=1 -DTARGET_RVL -i src_hand -i libs/ipl/include/global -i libs/ipl/libs/NW4R/include -i libs/ipl/libs/RVL_SDK/include -i libs/ipl/libs/MSL/include */
#include "wb/hbm_lyt.h"
/* The compiler makes the table of virtual functions where the destructor is, and the constructor needs it. */
#include "801D88F0.c"
#include <new>

using namespace nw4hbm;
using namespace nw4hbm::lyt;

/* Creates a window from its block in the layout file. A window has a middle part (the content) and
 * a frame made of one, four or eight parts, each with a material of its own. */
Window::Window(const res::Window *block, const ResBlockSet &resources) : Pane(block) {
    mContentInflation = block->inflation;

    /* the material list starts with a table of offsets, counted from the list's own start */
    const u32 *const materialOffsets =
        detail::ConvertOffsToPtr<u32>(resources.pMaterialList, sizeof(*resources.pMaterialList));

    /* the content: corner colours, texture coordinates (directly behind its block) and material */
    {
        const res::WindowContent *content = detail::ConvertOffsToPtr<res::WindowContent>(block, block->contentOffset);

        for (int i = 0; i < (int)ARRAY_LENGTH(mContent.vtxColors); i++) {
            mContent.vtxColors[i] = content->vtxCols[i];
        }

        if (content->texCoordNum) {
            u8 count = ut::Min<u8>(content->texCoordNum, GX_MAX_TEXCOORD);
            mContent.texCoordAry.Reserve(count);
            if (!mContent.texCoordAry.IsEmpty()) {
                mContent.texCoordAry.Copy(&content[1], count);
            }
        }

        void *memory = Layout::AllocMemory(sizeof(Material));
        if (memory != NULL) {
            const res::Material *material =
                detail::ConvertOffsToPtr<res::Material>(resources.pMaterialList, materialOffsets[content->materialIdx]);
            mpMaterial = new (memory) Material(material, resources);
        }
    }

    /* the frame; without memory for it the window has none */
    mFrameNum = 0;
    mFrames = NULL;
    if (block->frameNum) {
        mFrames = static_cast<Frame *>(Layout::AllocMemory(sizeof(*mFrames) * block->frameNum));
        if (mFrames != NULL) {
            mFrameNum = block->frameNum;
            const u32 *frameOffsets = detail::ConvertOffsToPtr<u32>(block, block->frameOffsetTableOffset);

            for (int i = 0; i < mFrameNum; i++) {
                const res::WindowFrame *frame = detail::ConvertOffsToPtr<res::WindowFrame>(block, frameOffsets[i]);
                mFrames[i].textureFlip = frame->textureFlip;
                mFrames[i].pMaterial = NULL;

                if (void *memory = Layout::AllocMemory(sizeof(Material))) {
                    const res::Material *material = detail::ConvertOffsToPtr<res::Material>(
                        resources.pMaterialList, materialOffsets[frame->materialIdx]);
                    mFrames[i].pMaterial = new (memory) Material(material, resources);
                }
            }
        }
    }
}
