/* lib/libs/rvl_sdk_homebuttonmenulib_nw4hbm_lyt_lyt_animation_2__801CF7E0/lyt_animation.cpp. Whole file, kept in src_hand/units/lyt_animation.cpp */
/* wb-unit: 801CF7E0 801D0058 */
/* wb-flags: -lang=c++ -inline auto -ipa file -Cpp_exceptions off -fp_contract off -use_lmw_stmw off -sdata 0 -sdata2 0 -i libs/ipl/include/global -i libs/ipl/libs/Runtime/include -i libs/ipl/libs/MSL/include -i libs/ipl/libs/RVL_SDK/include -i libs/ipl/libs/NW4R/include */
/* wb-raw: whole library file, needs nothing in front of it */
/* Animations of the Home Button menu's layouts (nw4hbm::lyt::AnimTransform and AnimTransformBasic).
 * Based on lyt_animation.cpp of the CC0 projects wii-ipl (libs/ipl/libs/NW4R/src/lyt) and ogws (libs/ogws/src/nw4r/lyt).
 *
 * An animation file is a list of "contents", one for each animated pane or material. A content holds blocks for the
 * kinds of animation (position, colour, texture, ...), a block holds targets (one number that changes, for example the
 * x position), and a target holds the curve: key frames with a value each. All of them refer to each other by offsets.
 *
 * The table of virtual functions has a name of its own in the symbol list. The library's class would ask for the
 * compiler's name, so its declaration is set aside and the class is declared here with the table as a plain member. */
#define AnimTransformBasic LibraryAnimTransformBasic
#include "wb/nw4hbm_lyt.h"
#undef AnimTransformBasic

using namespace nw4hbm;
using namespace nw4hbm::lyt;

/* These functions are the same in the public library and are listed under its names (nw4r instead of nw4hbm). */
extern "C" {
extern void* nw4hbm_lyt_AnimTransformBasic_vtable[];
bool EqualsMaterialName__Q34nw4r3lyt6detailFPCcPCc(const char* pName1, const char* pName2);
void AddAnimationLink__Q34nw4r3lyt4PaneFPQ34nw4r3lyt13AnimationLink(Pane* self, AnimationLink* pLink);
void AddAnimationLink__Q34nw4r3lyt8MaterialFPQ34nw4r3lyt13AnimationLink(Material* self, AnimationLink* pLink);
void SetColorElement__Q34nw4r3lyt8MaterialFUls(Material* self, u32 element, s16 value);
void SetTextureNoWrap__Q34nw4r3lyt8MaterialFUcP10TPLPalette(Material* self, u8 index, TPLPalette* pPalette);
}

/* ---------- curves ---------- */

namespace {

inline bool IsAlmostEqual(f32 a, f32 b, f32 tolerance) {
    f32 difference = a - b;
    return -tolerance < difference && difference < tolerance;
}

/* Value of a step curve: each value holds until the next key frame. */
u16 GetStepCurveValue(f32 frame, const res::StepKey* pKeys, u32 keyNum) {
    /* before the first or after the last key the outer value stays */
    if (keyNum == 1 || frame <= pKeys[0].frame) {
        return pKeys[0].value;
    }

    if (frame >= pKeys[keyNum - 1].frame) {
        return pKeys[keyNum - 1].value;
    }

    /* halve the range until the frame lies between two neighbouring keys */
    int left = 0;
    int right = keyNum - 1;

    while (left != right - 1 && left != right) {
        int center = (left + right) / 2;
        const res::StepKey& centerKey = pKeys[center];

        if (frame < centerKey.frame) {
            right = center;
        } else {
            left = center;
        }
    }

    /* frame numbers are not always exact: a frame just before the next key already belongs to it */
    if (IsAlmostEqual(frame, pKeys[right].frame, 0.001f)) {
        return pKeys[right].value;
    }

    return pKeys[left].value;
}

/* Value of a smooth curve. Each key has a value and a slope, a cubic curve connects two neighbours. */
f32 GetHermiteCurveValue(f32 frame, const res::HermiteKey* pKeys, u32 keyNum) {
    if (keyNum == 1 || frame <= pKeys[0].frame) {
        return pKeys[0].value;
    }

    if (frame >= pKeys[keyNum - 1].frame) {
        return pKeys[keyNum - 1].value;
    }

    int left = 0;
    int right = keyNum - 1;

    while (left != right - 1 && left != right) {
        int center = (left + right) / 2;

        if (frame <= pKeys[center].frame) {
            right = center;
        } else {
            left = center;
        }
    }

    const res::HermiteKey& leftKey = pKeys[left];
    const res::HermiteKey& rightKey = pKeys[right];

    if (IsAlmostEqual(frame, rightKey.frame, 0.001f)) {
        /* two keys on one frame make a jump, the second one counts */
        if (right < keyNum - 1 && rightKey.frame == pKeys[right + 1].frame) {
            return pKeys[right + 1].value;
        }

        return rightKey.value;
    }

    f32 time = frame - leftKey.frame;
    f32 invLength = 1.0f / (rightKey.frame - leftKey.frame);

    f32 value0 = leftKey.value;
    f32 value1 = rightKey.value;
    f32 slope0 = leftKey.slope;
    f32 slope1 = rightKey.slope;

    /* with s = time / length these are: s^2 * length, s^2, s^3 * length and s^3 */
    f32 squareScaled = time * time * invLength;
    f32 square = squareScaled * invLength;
    f32 cubeScaled = time * square;
    f32 cube = cubeScaled * invLength;

    /* the four Hermite basis functions */
    return value0 * (2.0f * cube - 3.0f * square + 1.0f) + value1 * (-2.0f * cube + 3.0f * square) +
           slope0 * (cubeScaled - 2.0f * squareScaled + time) + slope1 * (cubeScaled - squareScaled);
}

/* ---------- one kind of animation each: work out all targets and hand the values over ---------- */

/* position, rotation, scale and size of a pane */
void AnimatePaneSRT(Pane* pPane, const res::AnimationInfo* pInfo, const u32* pTargetOffsets, f32 frame) {
    for (int i = 0; i < pInfo->num; i++) {
        const res::AnimationTarget* pTarget = detail::ConvertOffsToPtr<res::AnimationTarget>(pInfo, pTargetOffsets[i]);
        const res::HermiteKey* pKeys = detail::ConvertOffsToPtr<res::HermiteKey>(pTarget, pTarget->keysOffset);

        pPane->SetSRTElement(pTarget->target, GetHermiteCurveValue(frame, pKeys, pTarget->keyNum));
    }
}

void AnimateVisibility(Pane* pPane, const res::AnimationInfo* pInfo, const u32* pTargetOffsets, f32 frame) {
    for (int i = 0; i < pInfo->num; i++) {
        const res::AnimationTarget* pTarget = detail::ConvertOffsToPtr<res::AnimationTarget>(pInfo, pTargetOffsets[i]);
        const res::StepKey* pKeys = detail::ConvertOffsToPtr<res::StepKey>(pTarget, pTarget->keysOffset);

        pPane->SetVisible(GetStepCurveValue(frame, pKeys, pTarget->keyNum) != 0);
    }
}

void AnimateVertexColor(Pane* pPane, const res::AnimationInfo* pInfo, const u32* pTargetOffsets, f32 frame) {
    for (int i = 0; i < pInfo->num; i++) {
        const res::AnimationTarget* pTarget = detail::ConvertOffsToPtr<res::AnimationTarget>(pInfo, pTargetOffsets[i]);
        const res::HermiteKey* pKeys = detail::ConvertOffsToPtr<res::HermiteKey>(pTarget, pTarget->keysOffset);

        f32 value = GetHermiteCurveValue(frame, pKeys, pTarget->keyNum);
        value += 0.5f; /* the conversion cuts the fraction off, this makes it round */

        u8 color;
        OSf32tou8(&value, &color);

        pPane->SetColorElement(pTarget->target, color);
    }
}

void AnimateMaterialColor(Material* pMaterial, const res::AnimationInfo* pInfo, const u32* pTargetOffsets, f32 frame) {
    for (int i = 0; i < pInfo->num; i++) {
        const res::AnimationTarget* pTarget = detail::ConvertOffsToPtr<res::AnimationTarget>(pInfo, pTargetOffsets[i]);
        const res::HermiteKey* pKeys = detail::ConvertOffsToPtr<res::HermiteKey>(pTarget, pTarget->keysOffset);

        f32 value = GetHermiteCurveValue(frame, pKeys, pTarget->keyNum);
        value += 0.5f;

        s16 color;
        OSf32tos16(&value, &color);

        /* the colour registers of the graphics chip hold 11 bits with a sign */
        color = ut::Min<s16>(ut::Max<s16>(color, -1024), 1023);

        SetColorElement__Q34nw4r3lyt8MaterialFUls(pMaterial, pTarget->target, color);
    }
}

/* position, rotation and scale of a texture; targets for texture matrices the material does not have are left out */
void AnimateTextureSRT(Material* pMaterial, const res::AnimationInfo* pInfo, const u32* pTargetOffsets, f32 frame) {
    for (int i = 0; i < pInfo->num; i++) {
        const res::AnimationTarget* pTarget = detail::ConvertOffsToPtr<res::AnimationTarget>(pInfo, pTargetOffsets[i]);

        if (pTarget->id < pMaterial->GetTexSRTCap()) {
            const res::HermiteKey* pKeys = detail::ConvertOffsToPtr<res::HermiteKey>(pTarget, pTarget->keysOffset);

            pMaterial->SetTexSRTElement(pTarget->id, pTarget->target, GetHermiteCurveValue(frame, pKeys, pTarget->keyNum));
        }
    }
}

/* swaps the texture; the curve gives the number of the texture in the animation's own list */
void AnimateTexturePattern(Material* pMaterial, const res::AnimationInfo* pInfo, const u32* pTargetOffsets, f32 frame,
                           void** ppTextures) {
    for (int i = 0; i < pInfo->num; i++) {
        const res::AnimationTarget* pTarget = detail::ConvertOffsToPtr<res::AnimationTarget>(pInfo, pTargetOffsets[i]);

        if (pTarget->id < pMaterial->GetTextureNum() && pTarget->target == ANIMTARGET_TEXPATTURN_IMAGE) {
            const res::StepKey* pKeys = detail::ConvertOffsToPtr<res::StepKey>(pTarget, pTarget->keysOffset);
            u16 texture = GetStepCurveValue(frame, pKeys, pTarget->keyNum);

            SetTextureNoWrap__Q34nw4r3lyt8MaterialFUcP10TPLPalette(
                pMaterial, pTarget->id, static_cast<TPLPalette*>(ppTextures[texture]));
        }
    }
}

/* the same as AnimateTextureSRT for the matrices of indirect textures */
void AnimateIndTexSRT(Material* pMaterial, const res::AnimationInfo* pInfo, const u32* pTargetOffsets, f32 frame) {
    for (int i = 0; i < pInfo->num; i++) {
        const res::AnimationTarget* pTarget = detail::ConvertOffsToPtr<res::AnimationTarget>(pInfo, pTargetOffsets[i]);

        if (pTarget->id < pMaterial->GetIndTexSRTCap()) {
            const res::HermiteKey* pKeys = detail::ConvertOffsToPtr<res::HermiteKey>(pTarget, pTarget->keysOffset);

            pMaterial->SetIndTexSRTElement(pTarget->id, pTarget->target, GetHermiteCurveValue(frame, pKeys, pTarget->keyNum));
        }
    }
}

} // namespace

namespace nw4hbm {
namespace lyt {

/* length of the animation in frames */
u16 AnimTransform::GetFrameSize() const {
    return mpRes->frameSize;
}

/* ---------- AnimTransformBasic ---------- */

class AnimTransformBasic {
public:
    AnimTransformBasic();
    ~AnimTransformBasic();

    void SetResource(const res::AnimationBlock* pBlock, ResourceAccessor* pAccessor);
    void Animate(u32 index, Pane* pPane);
    void Animate(u32 index, Material* pMaterial);

    /* 0x00 */ void** mpVirtualTable;
    /* 0x04 */ ut::LinkListNode mLink;         /* place in the list of the layout */
    /* 0x0C */ const res::AnimationBlock* mpRes;
    /* 0x10 */ f32 mFrame;
    /* 0x14 */ void** mpFileResAry;            /* textures for the texture pattern animation */
    /* 0x18 */ AnimationLink* mAnimLinkAry;    /* one link for each content, tied to its pane or material */
    /* 0x1C */ u16 mAnimLinkNum;
};

/* An animation without data: it is in no list, plays nothing and has no links yet. */
AnimTransformBasic::AnimTransformBasic() : mpRes(NULL), mFrame(0.0f) {
    mpVirtualTable = nw4hbm_lyt_AnimTransformBasic_vtable;

    mpFileResAry = NULL;
    mAnimLinkAry = NULL;
    mAnimLinkNum = 0;
}

AnimTransformBasic::~AnimTransformBasic() {
    mpVirtualTable = nw4hbm_lyt_AnimTransformBasic_vtable;

    if (mAnimLinkAry != NULL) {
        Layout::FreeMemory(mAnimLinkAry);
    }

    if (mpFileResAry != NULL) {
        Layout::FreeMemory(mpFileResAry);
    }
}

/* Takes the animation data over: looks up the textures it names and makes room for the links to the panes. */
void AnimTransformBasic::SetResource(const res::AnimationBlock* pBlock, ResourceAccessor* pAccessor) {
    mpRes = pBlock;
    mpFileResAry = NULL;

    if (pBlock->fileNum != 0) {
        mpFileResAry = static_cast<void**>(Layout::AllocMemory(sizeof(*mpFileResAry) * pBlock->fileNum));

        if (mpFileResAry != NULL) {
            const u32* pNameOffsets = detail::ConvertOffsToPtr<u32>(mpRes, sizeof(*mpRes));

            for (int i = 0; i < mpRes->fileNum; i++) {
                mpFileResAry[i] = pAccessor->GetResource(RESOURCE_TYPE_TEXTURE, detail::GetStrTableStr(pNameOffsets, i), NULL);
            }
        }
    }

    mAnimLinkAry = static_cast<AnimationLink*>(Layout::AllocMemory(sizeof(*mAnimLinkAry) * pBlock->animContNum));

    if (mAnimLinkAry != NULL) {
        mAnimLinkNum = pBlock->animContNum;
        std::memset(mAnimLinkAry, 0, sizeof(*mAnimLinkAry) * pBlock->animContNum);

        for (u16 i = 0; i < pBlock->animContNum; i++) {
            new (&mAnimLinkAry[i]) AnimationLink();
        }
    }
}

/* Bind(Pane*, bool): ties every content to the pane or material it names, looking below "pPane".
 * Contents without a partner stay unused. */
extern "C" void Bind__Q34nw4r3lyt18AnimTransformBasicFPQ34nw4r3lyt4Paneb(AnimTransformBasic* self, Pane* pPane, bool recursive) {
    const u32* pOffsets = detail::ConvertOffsToPtr<u32>(self->mpRes, self->mpRes->animContOffsetsOffset);

    for (u16 i = 0; i < self->mpRes->animContNum; i++) {
        const res::AnimationContent* pContent = detail::ConvertOffsToPtr<res::AnimationContent>(self->mpRes, pOffsets[i]);

        if (pContent->type == res::AnimationContent::ANIMTYPE_PANE) {
            Pane* pFound = pPane->FindPaneByName(pContent->name, recursive);

            if (pFound != NULL) {
                self->mAnimLinkAry[i].SetAnimTransform(reinterpret_cast<AnimTransform*>(self), i);
                AddAnimationLink__Q34nw4r3lyt4PaneFPQ34nw4r3lyt13AnimationLink(pFound, &self->mAnimLinkAry[i]);
            }
        } else {
            Material* pFound = pPane->FindMaterialByName(pContent->name, recursive);

            if (pFound != NULL) {
                self->mAnimLinkAry[i].SetAnimTransform(reinterpret_cast<AnimTransform*>(self), i);
                AddAnimationLink__Q34nw4r3lyt8MaterialFPQ34nw4r3lyt13AnimationLink(pFound, &self->mAnimLinkAry[i]);
            }
        }
    }
}

/* Bind(Material*): ties the contents with the name of this material to it. */
extern "C" void Bind__Q34nw4r3lyt18AnimTransformBasicFPQ34nw4r3lyt8Material(AnimTransformBasic* self, Material* pMaterial) {
    const u32* pOffsets = detail::ConvertOffsToPtr<u32>(self->mpRes, self->mpRes->animContOffsetsOffset);

    for (u16 i = 0; i < self->mpRes->animContNum; i++) {
        const res::AnimationContent* pContent = detail::ConvertOffsToPtr<res::AnimationContent>(self->mpRes, pOffsets[i]);

        if (pContent->type != res::AnimationContent::ANIMTYPE_MATERIAL) {
            continue;
        }

        if (EqualsMaterialName__Q34nw4r3lyt6detailFPCcPCc(pMaterial->GetName(), pContent->name)) {
            self->mAnimLinkAry[i].SetAnimTransform(reinterpret_cast<AnimTransform*>(self), i);
            AddAnimationLink__Q34nw4r3lyt8MaterialFPQ34nw4r3lyt13AnimationLink(pMaterial, &self->mAnimLinkAry[i]);
        }
    }
}

/* Brings a pane to the current frame. "index" is the number of the content tied to it. */
void AnimTransformBasic::Animate(u32 index, Pane* pPane) {
    u32 contentOffset = detail::ConvertOffsToPtr<u32>(mpRes, mpRes->animContOffsetsOffset)[index];
    const res::AnimationContent* pContent = detail::ConvertOffsToPtr<res::AnimationContent>(mpRes, contentOffset);
    const u32* pInfoOffsets = detail::ConvertOffsToPtr<u32>(pContent, sizeof(*pContent));

    for (int i = 0; i < pContent->num; i++) {
        const res::AnimationInfo* pInfo = detail::ConvertOffsToPtr<res::AnimationInfo>(pContent, pInfoOffsets[i]);
        const u32* pTargetOffsets = detail::ConvertOffsToPtr<u32>(pInfo, sizeof(*pInfo));

        switch (pInfo->kind) {
        case res::AnimationInfo::ANIM_INFO_PANE_PAIN_SRT:
            AnimatePaneSRT(pPane, pInfo, pTargetOffsets, mFrame);
            break;
        case res::AnimationInfo::ANIM_INFO_PANE_VISIBILITY:
            AnimateVisibility(pPane, pInfo, pTargetOffsets, mFrame);
            break;
        case res::AnimationInfo::ANIM_INFO_PANE_VERTEX_COLOR:
            AnimateVertexColor(pPane, pInfo, pTargetOffsets, mFrame);
            break;
        }
    }
}

/* Brings a material to the current frame. */
void AnimTransformBasic::Animate(u32 index, Material* pMaterial) {
    u32 contentOffset = detail::ConvertOffsToPtr<u32>(mpRes, mpRes->animContOffsetsOffset)[index];
    const res::AnimationContent* pContent = detail::ConvertOffsToPtr<res::AnimationContent>(mpRes, contentOffset);
    const u32* pInfoOffsets = detail::ConvertOffsToPtr<u32>(pContent, sizeof(*pContent));

    for (int i = 0; i < pContent->num; i++) {
        const res::AnimationInfo* pInfo = detail::ConvertOffsToPtr<res::AnimationInfo>(pContent, pInfoOffsets[i]);
        const u32* pTargetOffsets = detail::ConvertOffsToPtr<u32>(pInfo, sizeof(*pInfo));

        switch (pInfo->kind) {
        case res::AnimationInfo::ANIM_INFO_MATERIAL_COLOR:
            AnimateMaterialColor(pMaterial, pInfo, pTargetOffsets, mFrame);
            break;
        case res::AnimationInfo::ANIM_INFO_MATERIAL_TEXTURE_SRT:
            AnimateTextureSRT(pMaterial, pInfo, pTargetOffsets, mFrame);
            break;
        case res::AnimationInfo::ANIM_INFO_MATERIAL_TEXTURE_PATTERN:
            /* without memory for the texture list the texture just stays as it is */
            if (mpFileResAry != NULL) {
                AnimateTexturePattern(pMaterial, pInfo, pTargetOffsets, mFrame, mpFileResAry);
            }
            break;
        case res::AnimationInfo::ANIM_INFO_MATERIAL_IND_TEX_SRT:
            AnimateIndTexSRT(pMaterial, pInfo, pTargetOffsets, mFrame);
            break;
        }
    }
}

} // namespace lyt
} // namespace nw4hbm
