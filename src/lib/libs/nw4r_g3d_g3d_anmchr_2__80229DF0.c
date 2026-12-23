/* lib/libs/nw4r_g3d_g3d_anmchr_2__80229DF0.c: GetResult__Q34nw4r3g3d14AnmObjChrBlendFPQ34nw4r3g3d12ChrAnmResultUl. Belongs to lib/libs/nw4r_g3d_g3d_anmchr_2.c, kept apart because its declarations differ from its neighbours'. */
/* 80229DF0 size 0x640 likely: type string AnmObjChrBlend, vtable 802A3EA0 slot order */
#include "wb/libs.h"

void C_QUATSlerp(void *arg0, void *arg1, void *arg2, f32 farg0);
/* wb-flags: -lang=c++ -inline auto -ipa file -Cpp_exceptions off -fp_contract off -use_lmw_stmw off -DREVOLUTION -DNDEBUG -DNW4R_BIG_ENDIAN -DNW4R_PRODUCT -DRP_PRODUCT -DNW4R_VERSION=20070608 -DBUILD_VERSION=1 -DVERSION_RSPE01_01 -i . -i include/wb/nw4r_layout -i libs/ogws/include -i libs/ogws/include/MSL -i libs/ogws/include/MSL/internal -i libs/ogws/include/nw4r */
#include "wb/ogws_g3d.h"

namespace nw4r {
namespace g3d {

/* Tells whether the animation moves the bone with the given number. */
inline bool AnmObjChr::TestExistence(u32 idx) const {
    return !(mpBinding[idx] & (BINDING_UNDEFINED | BINDING_INVALID));
}

/* Mixes the running animations for one bone. Every animation has a weight; the results are added up in proportion
 * to it. Scale can be mixed by its logarithm, and rotation as quaternions; both are optional because they cost
 * more time. Otherwise the numbers of the rotation matrix are mixed, and the axes are made straight afterwards. */
const ChrAnmResult* AnmObjChrBlend::GetResult(ChrAnmResult* pResult, u32 idx) {
    AnmObjChrRes* pFirstChild = NULL;
    int blendNum = 0;
    f32 weightSum = 0.0f;

    // Count the animations that take part, and add up their weights.
    for (u32 i = 0; static_cast<int>(i) < mChildrenArraySize; i++) {
        f32 weight = mpWeightArray[i];
        AnmObjChrRes* pChild = mpChildrenArray[i];

        if (pChild == NULL) {
            continue;
        }

        if (weight == 0.0f || !pChild->TestExistence(idx)) {
            continue;
        }

        blendNum++;
        weightSum += weight;

        if (pFirstChild == NULL) {
            pFirstChild = pChild;
        }
    }

    if (blendNum == 0) {
        pResult->flags = 0;
        return pResult;
    }

    // Nothing to mix.
    if (blendNum == 1) {
        return pFirstChild->GetResult(pResult, idx);
    }

    bool useQuat = TestAnmFlag(FLAG_USE_QUATERNION_ROTATION_BLEND);
    bool useAccScale = TestAnmFlag(FLAG_USE_ACCURATE_SCALE_BLEND);

    f32 esx = 0.0f;
    f32 esy = 0.0f;
    f32 esz = 0.0f;
    math::QUAT rot(0.0f, 0.0f, 0.0f, 1.0f);

    f32 addedWeight = 0.0f;
    math::MTX33 firstRot;
    f32 invWeightSum = math::FInv(weightSum);

    // A simplification (no scaling, no rotation, ...) holds only if all animations have it.
    pResult->flags = 0xFFFFFFFF;
    pResult->s.x = 0.0f;
    pResult->s.y = 0.0f;
    pResult->s.z = 0.0f;
    math::MTX34Zero(&pResult->rt);

    for (int i = 0; i < mChildrenArraySize; i++) {
        ChrAnmResult resultBuf;

        AnmObjChrRes* pChild = mpChildrenArray[i];
        f32 weight = mpWeightArray[i];

        if (pChild == NULL || weight == 0.0f || !pChild->TestExistence(idx)) {
            continue;
        }

        const ChrAnmResult* pMyResult = pChild->GetResult(&resultBuf, idx);

        f32 ratio = weight * invWeightSum;
        u32 flags = pMyResult->flags;

        if (useAccScale) {
            if (!(flags & ChrAnmResult::FLAG_SCALE_ONE)) {
                // Weighted geometric mean: logarithms are added here, the exponent is taken at the
                // end.
                esx += ratio * math::FLog(pMyResult->s.x);
                esy += ratio * math::FLog(pMyResult->s.y);
                esz += ratio * math::FLog(pMyResult->s.z);
            }
        } else if (!(flags & ChrAnmResult::FLAG_SCALE_ONE)) {
            pResult->s.x += pMyResult->s.x * ratio;
            pResult->s.y += pMyResult->s.y * ratio;
            pResult->s.z += pMyResult->s.z * ratio;
        } else {
            pResult->s.x += ratio;
            pResult->s.y += ratio;
            pResult->s.z += ratio;
        }

        if (useQuat) {
            math::QUAT q;

            if (!(flags & ChrAnmResult::FLAG_ROT_ZERO)) {
                math::MTX34ToQUAT(&q, &pMyResult->rt);
            } else {
                q.x = 0.0f;
                q.y = 0.0f;
                q.z = 0.0f;
                q.w = 1.0f;
            }

            // Turn the mixture so far towards the new rotation, by the share that this one has.
            addedWeight += weight;
            f32 invAddedWeight = math::FInv(addedWeight);

            f32 t = weight * invAddedWeight;
            math::C_QUATSlerp(&rot, &rot, &q, t);
        } else if (!(flags & ChrAnmResult::FLAG_ROT_ZERO)) {
            if (i == 0) {
                // Keep the rotation of child 0 in case the mixture turns out to be useless.
                firstRot._00 = pMyResult->rt._00;
                firstRot._01 = pMyResult->rt._01;
                firstRot._02 = pMyResult->rt._02;

                firstRot._10 = pMyResult->rt._10;
                firstRot._11 = pMyResult->rt._11;
                firstRot._12 = pMyResult->rt._12;

                firstRot._20 = pMyResult->rt._20;
                firstRot._21 = pMyResult->rt._21;
                firstRot._22 = pMyResult->rt._22;
            }

            pResult->rt._00 += pMyResult->rt._00 * ratio;
            pResult->rt._01 += pMyResult->rt._01 * ratio;
            pResult->rt._02 += pMyResult->rt._02 * ratio;

            pResult->rt._10 += pMyResult->rt._10 * ratio;
            pResult->rt._11 += pMyResult->rt._11 * ratio;
            pResult->rt._12 += pMyResult->rt._12 * ratio;
        } else {
            if (i == 0) {
                math::MTX33Identity(&firstRot);
            }

            pResult->rt._00 += ratio;
            pResult->rt._11 += ratio;
        }

        if (!(flags & ChrAnmResult::FLAG_TRANS_ZERO)) {
            pResult->rt._03 += pMyResult->rt._03 * ratio;
            pResult->rt._13 += pMyResult->rt._13 * ratio;
            pResult->rt._23 += pMyResult->rt._23 * ratio;
        }

        pResult->flags &= flags;
    }

    if (useAccScale) {
        pResult->s.x = math::FExp(esx);
        pResult->s.y = math::FExp(esy);
        pResult->s.z = math::FExp(esz);
    }

    if (useQuat) {
        Vec t;
        t.x = pResult->rt._03;
        t.y = pResult->rt._13;
        t.z = pResult->rt._23;

        math::QUATToMTX34(&pResult->rt, &rot);

        pResult->rt._03 = t.x;
        pResult->rt._13 = t.y;
        pResult->rt._23 = t.z;
    } else {
        math::VEC3* pV0 = reinterpret_cast<math::VEC3*>(&pResult->rt._00);
        math::VEC3* pV1 = reinterpret_cast<math::VEC3*>(&pResult->rt._10);
        math::VEC3* pV2 = reinterpret_cast<math::VEC3*>(&pResult->rt._20);
        math::VEC3Cross(pV2, pV0, pV1);

        if (math::VEC3LenSq(pV0) == 0.0f || math::VEC3LenSq(pV2) == 0.0f) {
            // The rotations have cancelled each other out: take that of child 0 instead. It is only set
            // if child 0 takes part.
            pResult->rt._00 = firstRot._00;
            pResult->rt._01 = firstRot._01;
            pResult->rt._02 = firstRot._02;

            pResult->rt._10 = firstRot._10;
            pResult->rt._11 = firstRot._11;
            pResult->rt._12 = firstRot._12;

            pResult->rt._20 = firstRot._20;
            pResult->rt._21 = firstRot._21;
            pResult->rt._22 = firstRot._22;
        } else {
            math::VEC3Normalize(pV0, pV0);
            math::VEC3Normalize(pV2, pV2);
            math::VEC3Cross(pV1, pV2, pV0);
        }
    }

    pResult->flags &= ~ChrAnmResult::FLAG_ROT_RAW_FMT;
    return pResult;
}

} // namespace g3d
} // namespace nw4r
