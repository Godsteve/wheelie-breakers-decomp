/* lib/libs/nw4r_g3d_res_g3d_resanmchr__80221A1C/g3d_resanmchr.cpp. Whole file, kept in src_hand/units/g3d_resanmchr.cpp */
/* wb-unit: 80221A1C 802231E0 */
/* wb-flags: -lang=c++ -inline auto -ipa file -Cpp_exceptions off -fp_contract off -use_lmw_stmw off -DREVOLUTION -DNDEBUG -DNW4R_BIG_ENDIAN -DNW4R_PRODUCT -DRP_PRODUCT -DNW4R_VERSION=20070608 -DBUILD_VERSION=1 -DVERSION_RSPE01_01 -i . -i include/wb/nw4r_layout -i libs/ogws/include -i libs/ogws/include/MSL -i libs/ogws/include/MSL/internal -i libs/ogws/include/nw4r */
/* wb-raw: its helper functions have names that contain the name of this file, so they belong together */

/* Bone animation: works out scale, rotation and translation of one bone at a given time.
 * Adapted from libs/ogws (doldecomp/ogws, CC0). */

/* The original file was built with combined multiply-and-add instructions, unlike the rest of the library. */
#pragma fp_contract on

#include "libs/ogws/include/types.h"
#include <nw4r/g3d.h>

namespace nw4r {
namespace g3d {
namespace {

/******************************************************************************
 *
 * Utility functions
 *
 * Smooth curve through two keys with values v0 and v1 and slopes t0 and t1.
 * s runs from 0 to 1 between the keys, d is the time since the first one.
 *
 ******************************************************************************/
inline f32 HermiteInterpolation(f32 v0, f32 t0, f32 v1, f32 t1, f32 s, f32 d) {
    f32 s_1 = s - 1.0f;

    return v0 + s * (s * ((2.0f * s - 3.0f) * (v0 - v1))) +
           d * s_1 * (s_1 * t0 + s * t1);
}

/******************************************************************************
 *
 * Animation keyframe
 *
 * A key has a time, a value and the slope of the curve there. To save memory there
 * are three sizes. In 4 bytes: whole frames, 12 bits of value, 12 bits of slope.
 * In 6 bytes: 16 bits each. In 12 bytes: plain floats. The small formats store
 * the value as a part of the range between the lowest and the highest one, so scale
 * and offset of the curve turn it back.
 *
 ******************************************************************************/
template <typename TData, typename TDerived> class CResAnmChrFrmBase {
protected:
    const TData* mPtr;

public:
    CResAnmChrFrmBase(const TData* pPtr) : mPtr(pPtr) {}

    void operator++(int) {
        mPtr++;
    }
    void operator--(int) {
        mPtr--;
    }

    TDerived operator+(int n) {
        return TDerived(mPtr + n);
    }
};

template <typename T>
class CResAnmChrFrm : public CResAnmChrFrmBase<T, CResAnmChrFrm<T> > {};

template <>
class CResAnmChrFrm<ResAnmChrFrm32Data>
    : public CResAnmChrFrmBase<ResAnmChrFrm32Data,
                               CResAnmChrFrm<ResAnmChrFrm32Data> > {
public:
    CResAnmChrFrm(const ResAnmChrFrm32Data* pPtr) : CResAnmChrFrmBase(pPtr) {}

    u8 GetFrame() const {
        return mPtr->fvs.frame;
    }

    f32 GetFrameF32() const {
        return fastcast::U8_0ToF32(&mPtr->fvs.frame);
    }

    f32 GetValue(const ResAnmChrFVSData* pFVSData) const {
        u16 value = (mPtr->fvsU32 & 0x00FFF000) >> 12;
        return pFVSData->fvs32.scale * fastcast::U16_0ToF32(&value) +
               pFVSData->fvs48.offset;
    }

    f32 GetSlope() const {
        // Shift up and down again to extend the sign of the 12 bits.
        s16 slope = static_cast<s32>((mPtr->fvsU32 & 0x00000FFF) << 20) >> 20;
        return fastcast::S10_5ToF32(&slope);
    }
};

template <>
class CResAnmChrFrm<ResAnmChrFrm48Data>
    : public CResAnmChrFrmBase<ResAnmChrFrm48Data,
                               CResAnmChrFrm<ResAnmChrFrm48Data> > {
public:
    CResAnmChrFrm(const ResAnmChrFrm48Data* pPtr) : CResAnmChrFrmBase(pPtr) {}

    s16 GetFrame() const {
        return mPtr->frame;
    }

    f32 GetFrameF32() const {
        return fastcast::S10_5ToF32(&mPtr->frame);
    }

    f32 GetValue(const ResAnmChrFVSData* pFVSData) const {
        return pFVSData->fvs48.scale * fastcast::U16_0ToF32(&mPtr->value) +
               pFVSData->fvs48.offset;
    }

    f32 GetSlope() const {
        return fastcast::S7_8ToF32(&mPtr->slope);
    }
};

template <>
class CResAnmChrFrm<ResAnmChrFrm96Data>
    : public CResAnmChrFrmBase<ResAnmChrFrm96Data,
                               CResAnmChrFrm<ResAnmChrFrm96Data> > {
public:
    CResAnmChrFrm(const ResAnmChrFrm96Data* pPtr) : CResAnmChrFrmBase(pPtr) {}

    f32 GetFrame() const {
        return mPtr->frame;
    }

    f32 GetFrameF32() const {
        return mPtr->frame;
    }

    f32 GetValue(const ResAnmChrFVSData* /* pFVSData */) const {
        return mPtr->value;
    }

    f32 GetSlope() const {
        return mPtr->slope;
    }
};

/******************************************************************************
 *
 * Animation traits
 *
 * One class for each storage format, so that the functions below have to be written
 * only once. FVS = keys with frame, value and slope; CV = one value for every frame.
 *
 ******************************************************************************/
template <typename T> class CAnmFmtTraits {};

template <> class CAnmFmtTraits<ResAnmChrFVS32Data> {
public:
    typedef ResAnmChrFrm32Data TFrmData;
    typedef u8 TFrame;

public:
    static CResAnmChrFrm<TFrmData> GetKeyFrame(const ResAnmChrFVSData* pFVSData,
                                               int index) {
        return CResAnmChrFrm<TFrmData>(&pFVSData->fvs32.frameValues[index]);
    }

    static TFrame QuantizeFrame(f32 frame) {
        return fastcast::F32ToU8_0(frame);
    }
};

template <> class CAnmFmtTraits<ResAnmChrFVS48Data> {
public:
    typedef ResAnmChrFrm48Data TFrmData;
    typedef s16 TFrame;

public:
    static CResAnmChrFrm<TFrmData> GetKeyFrame(const ResAnmChrFVSData* pFVSData,
                                               int index) {
        return CResAnmChrFrm<TFrmData>(&pFVSData->fvs48.frameValues[index]);
    }

    static TFrame QuantizeFrame(f32 frame) {
        return fastcast::F32ToS10_5(frame);
    }
};

template <> class CAnmFmtTraits<ResAnmChrFVS96Data> {
public:
    typedef ResAnmChrFrm96Data TFrmData;
    typedef f32 TFrame;

public:
    static CResAnmChrFrm<TFrmData> GetKeyFrame(const ResAnmChrFVSData* pFVSData,
                                               int index) {
        return CResAnmChrFrm<TFrmData>(&pFVSData->fvs96.frameValues[index]);
    }

    static TFrame QuantizeFrame(f32 frame) {
        return frame;
    }
};

template <> class CAnmFmtTraits<ResAnmChrCV8Data> {
public:
    static f32 GetAt(const ResAnmChrCVData* pCVData, u16 idx) {
        const ResAnmChrCV8Data& rCV8 = pCVData->cv8;
        return rCV8.values[idx] * rCV8.scale + rCV8.offset;
    }
};

template <> class CAnmFmtTraits<ResAnmChrCV16Data> {
public:
    static f32 GetAt(const ResAnmChrCVData* pCVData, u16 idx) {
        const ResAnmChrCV16Data& rCV16 = pCVData->cv16;
        return rCV16.values[idx] * rCV16.scale + rCV16.offset;
    }
};

template <> class CAnmFmtTraits<ResAnmChrCV32Data> {
public:
    static f32 GetAt(const ResAnmChrCVData* pCVData, u16 idx) {
        const ResAnmChrCV32Data& rCV32 = pCVData->cv32;
        return rCV32.values[idx];
    }
};

/******************************************************************************
 *
 * Frame values (FVS) implementation
 *
 * Value of a curve made of keys at the given time. Outside the keys the first or
 * last value holds.
 *
 ******************************************************************************/
template <typename TTraits>
f32 CalcAnimationFVS(const ResAnmChrFVSData* pFVSData, f32 frame) {
    CResAnmChrFrm<typename TTraits::TFrmData> first =
        TTraits::GetKeyFrame(pFVSData, 0);
    CResAnmChrFrm<typename TTraits::TFrmData> last =
        TTraits::GetKeyFrame(pFVSData, pFVSData->numFrameValues - 1);

    if (frame <= first.GetFrameF32()) {
        return first.GetValue(pFVSData);
    }

    if (last.GetFrameF32() <= frame) {
        return last.GetValue(pFVSData);
    }

    // If the keys were spread evenly the wanted one would be here; walk on from there.
    f32 frameOffset = frame - first.GetFrameF32();
    f32 numKeyFrame = math::U16ToF32(pFVSData->numFrameValues);

    f32 f_estimatePos = frameOffset * numKeyFrame * pFVSData->invKeyFrameRange;
    u16 i_estimatePos = math::F32ToU16(f_estimatePos);

    CResAnmChrFrm<typename TTraits::TFrmData> left =
        TTraits::GetKeyFrame(pFVSData, i_estimatePos);

    // Comparing in the format of the keys needs no conversion for each key.
    const typename TTraits::TFrame quantized = TTraits::QuantizeFrame(frame);

    if (quantized < left.GetFrame()) {
        do {
            left--;
        } while (quantized < left.GetFrame());
    } else {
        do {
            left++;
        } while (left.GetFrame() <= quantized);

        left--;
    }

    if (frame == left.GetFrameF32()) {
        return left.GetValue(pFVSData);
    }

    CResAnmChrFrm<typename TTraits::TFrmData> right = left + 1;

    f32 v0 = left.GetValue(pFVSData);
    f32 t0 = left.GetSlope();
    f32 v1 = right.GetValue(pFVSData);
    f32 t1 = right.GetSlope();

    f32 f0 = left.GetFrameF32();
    f32 f1 = right.GetFrameF32();

    f32 frameDelta = frame - f0;
    f32 keyFrameDelta = f1 - f0;
    f32 keyFrameDeltaInv = math::FInv(keyFrameDelta);

    return HermiteInterpolation(v0, t0, v1, t1, frameDelta * keyFrameDeltaInv,
                                frameDelta);
}

/******************************************************************************
 *
 * Const value (CV) implementation
 *
 * Value of a curve that has a number for every frame: a straight line between the two
 * nearest ones.
 *
 ******************************************************************************/
template <typename TTraits>
f32 CalcAnimationCV(const ResAnmChrCVData* pCVData, u16 numFrame, f32 frame) {
    u16 frame_i = math::F32ToU16(frame);

    if (frame <= 0.0f) {
        return TTraits::GetAt(pCVData, 0);
    }

    if (numFrame <= frame_i) {
        return TTraits::GetAt(pCVData, numFrame);
    }

    // How far the time lies between two frames.
    f32 r = frame - static_cast<f32>(frame_i);

    f32 v0 = TTraits::GetAt(pCVData, frame_i);
    if (r == 0.0f) {
        return v0;
    }

    f32 v1 = TTraits::GetAt(pCVData, frame_i + 1);
    return r * (v1 - v0) + v0;
}

/******************************************************************************
 *
 * Calculate frame values (FVS) result
 *
 * A curve that never changes is stored as a single number in place of the offset to
 * its keys.
 *
 ******************************************************************************/
template <typename T>
f32 CalcResultFVS(const ResAnmChrNodeData* pNodeData,
                  const ResAnmChrNodeData::AnmData* pAnmData, f32 frame,
                  bool constant) {
    if (constant) {
        return pAnmData->constValue;
    }

    const ResAnmChrAnmData* pFVSAnmData =
        reinterpret_cast<const ResAnmChrAnmData*>(
            ut::AddOffsetToPtr(pNodeData, pAnmData->toResAnmChrAnmData));

    return CalcAnimationFVS<CAnmFmtTraits<T> >(&pFVSAnmData->fvs, frame);
}

inline f32 CalcResult32(const ResAnmChrNodeData* pNodeData,
                        const ResAnmChrNodeData::AnmData* pAnmData, f32 frame,
                        bool constant) {
    return CalcResultFVS<ResAnmChrFVS32Data>(pNodeData, pAnmData, frame,
                                             constant);
}
inline f32 CalcResult48(const ResAnmChrNodeData* pNodeData,
                        const ResAnmChrNodeData::AnmData* pAnmData, f32 frame,
                        bool constant) {
    return CalcResultFVS<ResAnmChrFVS48Data>(pNodeData, pAnmData, frame,
                                             constant);
}
inline f32 CalcResult96(const ResAnmChrNodeData* pNodeData,
                        const ResAnmChrNodeData::AnmData* pAnmData, f32 frame,
                        bool constant) {
    return CalcResultFVS<ResAnmChrFVS96Data>(pNodeData, pAnmData, frame,
                                             constant);
}

/******************************************************************************
 *
 * Calculate const value (CV) result
 *
 * The same for curves with a value for every frame.
 *
 ******************************************************************************/
template <typename T>
f32 CalcResultCV(const ResAnmChrNodeData* pNodeData,
                 const ResAnmChrNodeData::AnmData* pAnmData, u16 numFrame,
                 f32 frame, bool constant) {

    if (constant) {
        return pAnmData->constValue;
    }

    const ResAnmChrAnmData* pCVAnmData =
        reinterpret_cast<const ResAnmChrAnmData*>(
            ut::AddOffsetToPtr(pNodeData, pAnmData->toResAnmChrAnmData));

    return CalcAnimationCV<CAnmFmtTraits<T> >(&pCVAnmData->cv, numFrame, frame);
}

inline f32 CalcResultFrm8(const ResAnmChrNodeData* pNodeData,
                          const ResAnmChrNodeData::AnmData* pAnmData,
                          u16 numFrame, f32 frame, bool constant) {
    return CalcResultCV<ResAnmChrCV8Data>(pNodeData, pAnmData, numFrame, frame,
                                          constant);
}
inline f32 CalcResultFrm16(const ResAnmChrNodeData* pNodeData,
                           const ResAnmChrNodeData::AnmData* pAnmData,
                           u16 numFrame, f32 frame, bool constant) {
    return CalcResultCV<ResAnmChrCV16Data>(pNodeData, pAnmData, numFrame, frame,
                                           constant);
}
inline f32 CalcResultFrm32(const ResAnmChrNodeData* pNodeData,
                           const ResAnmChrNodeData::AnmData* pAnmData,
                           u16 numFrame, f32 frame, bool constant) {
    return CalcResultCV<ResAnmChrCV32Data>(pNodeData, pAnmData, numFrame, frame,
                                           constant);
}

/******************************************************************************
 *
 * Get animation component
 *
 * Each of the next three functions reads the three curves for scale, rotation or
 * translation of a bone. The entries stand behind each other without gaps, so the
 * functions return the place where the next part begins.
 *
 ******************************************************************************/
const ResAnmChrNodeData::AnmData*
GetAnmScale(math::VEC3* pResult, const ResAnmChrNodeData* pNodeData,
            const ResAnmChrNodeData::AnmData* pAnmData, f32 frame) {

    u32 flags = pNodeData->flags;
    f32 x, y, z;

    switch (flags & ResAnmChrNodeData::FLAG_SCALE_FMT_MASK) {
    case 0: {
        x = pAnmData++->constValue;

        if (flags & ResAnmChrNodeData::FLAG_SCALE_UNIFORM) {
            y = x;
            z = x;
        } else {
            y = pAnmData++->constValue;
            z = pAnmData++->constValue;
        }

        break;
    }

    case ResAnmChrNodeData::FLAG_SCALE_FVS32_FMT: {
        x = CalcResult32(pNodeData, pAnmData++, frame,
                         flags & ResAnmChrNodeData::FLAG_SCALE_X_CONST);

        if (flags & ResAnmChrNodeData::FLAG_SCALE_UNIFORM) {
            y = x;
            z = x;
        } else {
            y = CalcResult32(pNodeData, pAnmData++, frame,
                             flags & ResAnmChrNodeData::FLAG_SCALE_Y_CONST);
            z = CalcResult32(pNodeData, pAnmData++, frame,
                             flags & ResAnmChrNodeData::FLAG_SCALE_Z_CONST);
        }

        break;
    }

    case ResAnmChrNodeData::FLAG_SCALE_FVS48_FMT: {
        x = CalcResult48(pNodeData, pAnmData++, frame,
                         flags & ResAnmChrNodeData::FLAG_SCALE_X_CONST);

        if (flags & ResAnmChrNodeData::FLAG_SCALE_UNIFORM) {
            y = x;
            z = x;
        } else {
            y = CalcResult48(pNodeData, pAnmData++, frame,
                             flags & ResAnmChrNodeData::FLAG_SCALE_Y_CONST);
            z = CalcResult48(pNodeData, pAnmData++, frame,
                             flags & ResAnmChrNodeData::FLAG_SCALE_Z_CONST);
        }

        break;
    }

    case ResAnmChrNodeData::FLAG_SCALE_FVS96_FMT: {
        x = CalcResult96(pNodeData, pAnmData++, frame,
                         flags & ResAnmChrNodeData::FLAG_SCALE_X_CONST);

        if (flags & ResAnmChrNodeData::FLAG_SCALE_UNIFORM) {
            y = x;
            z = x;
        } else {
            y = CalcResult96(pNodeData, pAnmData++, frame,
                             flags & ResAnmChrNodeData::FLAG_SCALE_Y_CONST);
            z = CalcResult96(pNodeData, pAnmData++, frame,
                             flags & ResAnmChrNodeData::FLAG_SCALE_Z_CONST);
        }

        break;
    }

    default: {
        x = 0.0f;
        y = 0.0f;
        z = 0.0f;
        break;
    }
    }

    pResult->x = x;
    pResult->y = y;
    pResult->z = z;

    return pAnmData;
}

const ResAnmChrNodeData::AnmData*
GetAnmRotation(math::MTX34* pResult, math::VEC3* pRawResult,
               const ResAnmChrInfoData& rInfoData,
               const ResAnmChrNodeData* pNodeData,
               const ResAnmChrNodeData::AnmData* pAnmData, f32 frame) {

    u32 flags = pNodeData->flags;
    f32 x, y, z;

    switch (flags & ResAnmChrNodeData::FLAG_ROT_FMT_MASK) {
    case 0: {
        x = pAnmData++->constValue;
        y = pAnmData++->constValue;
        z = pAnmData++->constValue;
        break;
    }

    case ResAnmChrNodeData::FLAG_ROT_FVS32_FMT: {
        x = CalcResult32(pNodeData, pAnmData++, frame,
                         flags & ResAnmChrNodeData::FLAG_ROT_X_CONST);
        y = CalcResult32(pNodeData, pAnmData++, frame,
                         flags & ResAnmChrNodeData::FLAG_ROT_Y_CONST);
        z = CalcResult32(pNodeData, pAnmData++, frame,
                         flags & ResAnmChrNodeData::FLAG_ROT_Z_CONST);
        break;
    }

    case ResAnmChrNodeData::FLAG_ROT_FVS48_FMT: {
        x = CalcResult48(pNodeData, pAnmData++, frame,
                         flags & ResAnmChrNodeData::FLAG_ROT_X_CONST);
        y = CalcResult48(pNodeData, pAnmData++, frame,
                         flags & ResAnmChrNodeData::FLAG_ROT_Y_CONST);
        z = CalcResult48(pNodeData, pAnmData++, frame,
                         flags & ResAnmChrNodeData::FLAG_ROT_Z_CONST);
        break;
    }

    case ResAnmChrNodeData::FLAG_ROT_FVS96_FMT: {
        x = CalcResult96(pNodeData, pAnmData++, frame,
                         flags & ResAnmChrNodeData::FLAG_ROT_X_CONST);
        y = CalcResult96(pNodeData, pAnmData++, frame,
                         flags & ResAnmChrNodeData::FLAG_ROT_Y_CONST);
        z = CalcResult96(pNodeData, pAnmData++, frame,
                         flags & ResAnmChrNodeData::FLAG_ROT_Z_CONST);
        break;
    }

    case ResAnmChrNodeData::FLAG_ROT_CV8_FMT: {
        x = CalcResultFrm8(pNodeData, pAnmData++, rInfoData.numFrame, frame,
                           flags & ResAnmChrNodeData::FLAG_ROT_X_CONST);
        y = CalcResultFrm8(pNodeData, pAnmData++, rInfoData.numFrame, frame,
                           flags & ResAnmChrNodeData::FLAG_ROT_Y_CONST);
        z = CalcResultFrm8(pNodeData, pAnmData++, rInfoData.numFrame, frame,
                           flags & ResAnmChrNodeData::FLAG_ROT_Z_CONST);
        break;
    }

    case ResAnmChrNodeData::FLAG_ROT_CV16_FMT: {
        x = CalcResultFrm16(pNodeData, pAnmData++, rInfoData.numFrame, frame,
                            flags & ResAnmChrNodeData::FLAG_ROT_X_CONST);
        y = CalcResultFrm16(pNodeData, pAnmData++, rInfoData.numFrame, frame,
                            flags & ResAnmChrNodeData::FLAG_ROT_Y_CONST);
        z = CalcResultFrm16(pNodeData, pAnmData++, rInfoData.numFrame, frame,
                            flags & ResAnmChrNodeData::FLAG_ROT_Z_CONST);
        break;
    }

    case ResAnmChrNodeData::FLAG_ROT_CV32_FMT: {
        x = CalcResultFrm32(pNodeData, pAnmData++, rInfoData.numFrame, frame,
                            flags & ResAnmChrNodeData::FLAG_ROT_X_CONST);
        y = CalcResultFrm32(pNodeData, pAnmData++, rInfoData.numFrame, frame,
                            flags & ResAnmChrNodeData::FLAG_ROT_Y_CONST);
        z = CalcResultFrm32(pNodeData, pAnmData++, rInfoData.numFrame, frame,
                            flags & ResAnmChrNodeData::FLAG_ROT_Z_CONST);
        break;
    }

    default: {
        x = 0.0f;
        y = 0.0f;
        z = 0.0f;
    }
    }

    // The angles are kept next to the matrix: blending and callbacks work with them.
    math::MTX34RotXYZDeg(pResult, x, y, z);

    pRawResult->x = x;
    pRawResult->y = y;
    pRawResult->z = z;

    return pAnmData;
}

const ResAnmChrNodeData::AnmData*
GetAnmTranslation(math::VEC3* pTrans, const ResAnmChrNodeData* pNodeData,
                  const ResAnmChrNodeData::AnmData* pAnmData, f32 frame) {

    u32 flags = pNodeData->flags;
    f32 x, y, z;

    switch (flags & ResAnmChrNodeData::FLAG_TRANS_FMT_MASK) {
    case 0: {
        x = pAnmData++->constValue;
        y = pAnmData++->constValue;
        z = pAnmData++->constValue;
        break;
    }

    case ResAnmChrNodeData::FLAG_TRANS_FVS32_FMT: {
        x = CalcResult32(pNodeData, pAnmData++, frame,
                         flags & ResAnmChrNodeData::FLAG_TRANS_X_CONST);
        y = CalcResult32(pNodeData, pAnmData++, frame,
                         flags & ResAnmChrNodeData::FLAG_TRANS_Y_CONST);
        z = CalcResult32(pNodeData, pAnmData++, frame,
                         flags & ResAnmChrNodeData::FLAG_TRANS_Z_CONST);
        break;
    }

    case ResAnmChrNodeData::FLAG_TRANS_FVS48_FMT: {
        x = CalcResult48(pNodeData, pAnmData++, frame,
                         flags & ResAnmChrNodeData::FLAG_TRANS_X_CONST);
        y = CalcResult48(pNodeData, pAnmData++, frame,
                         flags & ResAnmChrNodeData::FLAG_TRANS_Y_CONST);
        z = CalcResult48(pNodeData, pAnmData++, frame,
                         flags & ResAnmChrNodeData::FLAG_TRANS_Z_CONST);
        break;
    }

    case ResAnmChrNodeData::FLAG_TRANS_FVS96_FMT: {
        x = CalcResult96(pNodeData, pAnmData++, frame,
                         flags & ResAnmChrNodeData::FLAG_TRANS_X_CONST);
        y = CalcResult96(pNodeData, pAnmData++, frame,
                         flags & ResAnmChrNodeData::FLAG_TRANS_Y_CONST);
        z = CalcResult96(pNodeData, pAnmData++, frame,
                         flags & ResAnmChrNodeData::FLAG_TRANS_Z_CONST);
        break;
    }

    default: {
        x = 0.0f;
        y = 0.0f;
        z = 0.0f;
    }
    }

    pTrans->x = x;
    pTrans->y = y;
    pTrans->z = z;

    return pAnmData;
}

/******************************************************************************
 *
 * Get animation result
 *
 * One function for each combination of the parts that an animation can contain:
 * S = scale, R = rotation, T = translation. Parts without animation become neutral.
 *
 ******************************************************************************/
void GetAnmResult_(ChrAnmResult* pResult, const ResAnmChrInfoData& rInfoData,
                   const ResAnmChrNodeData* pNodeData, f32 frame);
void GetAnmResult_S(ChrAnmResult* pResult, const ResAnmChrInfoData& rInfoData,
                    const ResAnmChrNodeData* pNodeData, f32 frame);
void GetAnmResult_R(ChrAnmResult* pResult, const ResAnmChrInfoData& rInfoData,
                    const ResAnmChrNodeData* pNodeData, f32 frame);
void GetAnmResult_SR(ChrAnmResult* pResult, const ResAnmChrInfoData& rInfoData,
                     const ResAnmChrNodeData* pNodeData, f32 frame);
void GetAnmResult_T(ChrAnmResult* pResult, const ResAnmChrInfoData& rInfoData,
                    const ResAnmChrNodeData* pNodeData, f32 frame);
void GetAnmResult_ST(ChrAnmResult* pResult, const ResAnmChrInfoData& rInfoData,
                     const ResAnmChrNodeData* pNodeData, f32 frame);
void GetAnmResult_RT(ChrAnmResult* pResult, const ResAnmChrInfoData& rInfoData,
                     const ResAnmChrNodeData* pNodeData, f32 frame);
void GetAnmResult_SRT(ChrAnmResult* pResult, const ResAnmChrInfoData& rInfoData,
                      const ResAnmChrNodeData* pNodeData, f32 frame);

typedef void (*GetAnmResultFunc)(ChrAnmResult* pResult,
                                 const ResAnmChrInfoData& rInfoData,
                                 const ResAnmChrNodeData* pNodeData, f32 frame);

// The index has one bit for each part: translation, rotation, scale
const GetAnmResultFunc gGetAnmResultTable[] = {
    GetAnmResult_,   // 0 0 0
    GetAnmResult_S,  // 0 0 1
    GetAnmResult_R,  // 0 1 0
    GetAnmResult_SR, // 0 1 1
    GetAnmResult_T,  // 1 0 0
    GetAnmResult_ST, // 1 0 1
    GetAnmResult_RT, // 1 1 0
    GetAnmResult_SRT // 1 1 1
};

void GetAnmResult_(ChrAnmResult* pResult, const ResAnmChrInfoData& rInfoData,
                   const ResAnmChrNodeData* pNodeData, f32 frame) {
#pragma unused(rInfoData)
#pragma unused(pNodeData)
#pragma unused(frame)

    pResult->s.x = 1.0f;
    pResult->s.y = 1.0f;
    pResult->s.z = 1.0f;
    math::MTX34Identity(&pResult->rt);
}

void GetAnmResult_T(ChrAnmResult* pResult, const ResAnmChrInfoData& rInfoData,
                    const ResAnmChrNodeData* pNodeData, f32 frame) {
#pragma unused(rInfoData)

    const ResAnmChrNodeData::AnmData* pAnmData = pNodeData->anms;
    math::VEC3 t;

    pResult->s.x = 1.0f;
    pResult->s.y = 1.0f;
    pResult->s.z = 1.0f;
    math::MTX34Identity(&pResult->rt);

    GetAnmTranslation(&t, pNodeData, pAnmData, frame);
    pResult->rt._03 = t.x;
    pResult->rt._13 = t.y;
    pResult->rt._23 = t.z;
}

void GetAnmResult_R(ChrAnmResult* pResult, const ResAnmChrInfoData& rInfoData,
                    const ResAnmChrNodeData* pNodeData, f32 frame) {

    const ResAnmChrNodeData::AnmData* pAnmData = pNodeData->anms;

    pResult->s.x = 1.0f;
    pResult->s.y = 1.0f;
    pResult->s.z = 1.0f;

    GetAnmRotation(&pResult->rt, &pResult->rawR, rInfoData, pNodeData, pAnmData,
                   frame);

    pResult->flags |= ChrAnmResult::FLAG_ROT_RAW_FMT;

    pResult->rt._03 = 0.0f;
    pResult->rt._13 = 0.0f;
    pResult->rt._23 = 0.0f;
}

void GetAnmResult_S(ChrAnmResult* pResult, const ResAnmChrInfoData& rInfoData,
                    const ResAnmChrNodeData* pNodeData, f32 frame) {
#pragma unused(rInfoData)

    const ResAnmChrNodeData::AnmData* pAnmData = pNodeData->anms;

    GetAnmScale(&pResult->s, pNodeData, pAnmData, frame);
    math::MTX34Identity(&pResult->rt);
}

void GetAnmResult_RT(ChrAnmResult* pResult, const ResAnmChrInfoData& rInfoData,
                     const ResAnmChrNodeData* pNodeData, f32 frame) {

    const ResAnmChrNodeData::AnmData* pAnmData = pNodeData->anms;
    math::VEC3 t;

    pResult->s.x = 1.0f;
    pResult->s.y = 1.0f;
    pResult->s.z = 1.0f;

    pAnmData = GetAnmRotation(&pResult->rt, &pResult->rawR, rInfoData,
                              pNodeData, pAnmData, frame);

    pResult->flags |= ChrAnmResult::FLAG_ROT_RAW_FMT;

    GetAnmTranslation(&t, pNodeData, pAnmData, frame);
    pResult->rt._03 = t.x;
    pResult->rt._13 = t.y;
    pResult->rt._23 = t.z;
}

void GetAnmResult_SR(ChrAnmResult* pResult, const ResAnmChrInfoData& rInfoData,
                     const ResAnmChrNodeData* pNodeData, f32 frame) {

    const ResAnmChrNodeData::AnmData* pAnmData = pNodeData->anms;

    pAnmData = GetAnmScale(&pResult->s, pNodeData, pAnmData, frame);

    GetAnmRotation(&pResult->rt, &pResult->rawR, rInfoData, pNodeData, pAnmData,
                   frame);

    pResult->flags |= ChrAnmResult::FLAG_ROT_RAW_FMT;

    pResult->rt._03 = 0.0f;
    pResult->rt._13 = 0.0f;
    pResult->rt._23 = 0.0f;
}

void GetAnmResult_ST(ChrAnmResult* pResult, const ResAnmChrInfoData& rInfoData,
                     const ResAnmChrNodeData* pNodeData, f32 frame) {
#pragma unused(rInfoData)

    const ResAnmChrNodeData::AnmData* pAnmData = pNodeData->anms;
    math::VEC3 t;

    pAnmData = GetAnmScale(&pResult->s, pNodeData, pAnmData, frame);
    math::MTX34Identity(&pResult->rt);

    GetAnmTranslation(&t, pNodeData, pAnmData, frame);
    pResult->rt._03 = t.x;
    pResult->rt._13 = t.y;
    pResult->rt._23 = t.z;
}

void GetAnmResult_SRT(ChrAnmResult* pResult, const ResAnmChrInfoData& rInfoData,
                      const ResAnmChrNodeData* pNodeData, f32 frame) {

    const ResAnmChrNodeData::AnmData* pAnmData = pNodeData->anms;
    math::VEC3 t;

    pAnmData = GetAnmScale(&pResult->s, pNodeData, pAnmData, frame);
    pAnmData = GetAnmRotation(&pResult->rt, &pResult->rawR, rInfoData,
                              pNodeData, pAnmData, frame);
    pAnmData = GetAnmTranslation(&t, pNodeData, pAnmData, frame);

    pResult->flags |= ChrAnmResult::FLAG_ROT_RAW_FMT;

    pResult->rt._03 = t.x;
    pResult->rt._13 = t.y;
    pResult->rt._23 = t.z;
}

} // namespace

/******************************************************************************
 *
 * ResAnmChr
 *
 * Bone animation as it is stored in the file.
 *
 ******************************************************************************/
void ResAnmChr::GetAnmResult(ChrAnmResult* pResult, u32 idx, f32 frame) const {
    const ResAnmChrNodeData* pNodeData = GetNodeAnm(idx);

    u32 flags = pNodeData->flags;

    pResult->flags =
        flags &
        (ChrAnmResult::FLAG_ANM_EXISTS | ChrAnmResult::FLAG_MTX_IDENT |
         ChrAnmResult::FLAG_ROT_TRANS_ZERO | ChrAnmResult::FLAG_SCALE_ONE |
         ChrAnmResult::FLAG_SCALE_UNIFORM | ChrAnmResult::FLAG_ROT_ZERO |
         ChrAnmResult::FLAG_TRANS_ZERO | ChrAnmResult::FLAG_PATCH_SCALE |
         ChrAnmResult::FLAG_PATCH_ROT | ChrAnmResult::FLAG_PATCH_TRANS |
         ChrAnmResult::FLAG_SSC_APPLY | ChrAnmResult::FLAG_SSC_PARENT |
         ChrAnmResult::FLAG_XSI_SCALING);

    // The three flags that say which parts exist are the index of the function.
    u32 index = (flags & ResAnmChrNodeData::FLAG_HAS_SRT_MASK) >> 22;
    gGetAnmResultTable[index](pResult, ref().info, pNodeData, frame);
}

} // namespace g3d
} // namespace nw4r
