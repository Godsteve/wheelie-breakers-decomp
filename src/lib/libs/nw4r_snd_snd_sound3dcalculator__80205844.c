/* lib/libs/nw4r_snd_snd_sound3dcalculator__80205844.c: CalcPan__Q34nw4r3snd17Sound3DCalculatorFRCQ34nw4r3snd14Sound3DManagerRCQ34nw4r3snd15Sound3DListenerRCQ34nw4r3snd12Sound3DParamRCQ44nw4r3snd17Sound3DCalculator12CalcPanParamPfPf. Belongs to lib/libs/nw4r_snd_snd_sound3dcalculator.c, kept apart because its declarations differ from its neighbours'. */
/* 80205844 size 0x164 likely: called by UpdateAmbientParam with listener and ambient arg */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

extern "C" {
void PSMTXMultVec(const f32 matrix[3][4], const math::VEC3* in, math::VEC3* out);
f32 PSVECMag(const math::VEC3* vector);
OutputMode GetOutputMode__Q44nw4r3snd6detail9AxManagerFv(AxManager* self);
void CalcPanDpl2__Q34nw4r3snd17Sound3DCalculatorFRCQ34nw4r4math4VEC3ffffffPfPf(
    const math::VEC3& position, f32 interiorSize, f32 distance, f32 panRange, f32 frontAngle, f32 rearAngle, f32 initPan, f32* pan, f32* surroundPan);
void CalcPanStereo__Q34nw4r3snd17Sound3DCalculatorFRCQ34nw4r4math4VEC3ffffPfPf(
    const math::VEC3& position, f32 interiorSize, f32 distance, f32 panRange, f32 speakerAngle, f32* pan, f32* surroundPan);
}
/* Calculates from which side a sound is heard. The position is first turned into the view of the listener; the rest
 * depends on the speakers of the player: two, surround, or a single one, for which there is no direction. */
extern "C" void CalcPan__Q34nw4r3snd17Sound3DCalculatorFRCQ34nw4r3snd14Sound3DManagerRCQ34nw4r3snd15Sound3DListenerRCQ34nw4r3snd12Sound3DParamRCQ44nw4r3snd17Sound3DCalculator12CalcPanParamPfPf(
    const Sound3DManager& manager, const Sound3DListener& listener, const Sound3DParam& param, const Sound3DCalculator::CalcPanParam& panParam, f32* pan,
    f32* surroundPan) {
    math::VEC3 relativePosition;
    PSMTXMultVec(listener.mMatrix, &param.position, &relativePosition);

    f32 stereoAngle, frontAngle, rearAngle, initPan, panRange, interiorSize, distance;
    distance = PSVECMag(&relativePosition);
    panRange = manager.mPanRange;
    interiorSize = listener.mInteriorSize;
    initPan = panParam.initPan;
    rearAngle = panParam.rearSpeakerAngle;
    frontAngle = panParam.frontSpeakerAngle;
    stereoAngle = panParam.stereoSpeakerAngle;

    switch (GetOutputMode__Q44nw4r3snd6detail9AxManagerFv(&AxManager::GetInstance())) {
    case OUTPUT_MODE_SURROUND:
    case OUTPUT_MODE_DPL2:
        CalcPanDpl2__Q34nw4r3snd17Sound3DCalculatorFRCQ34nw4r4math4VEC3ffffffPfPf(relativePosition, interiorSize, distance, panRange, frontAngle, rearAngle, initPan,
                                                                                pan, surroundPan);
        break;
    case OUTPUT_MODE_STEREO:
        CalcPanStereo__Q34nw4r3snd17Sound3DCalculatorFRCQ34nw4r4math4VEC3ffffPfPf(relativePosition, interiorSize, distance, panRange, stereoAngle, pan, surroundPan);
        break;
    case OUTPUT_MODE_MONO:
    default:
        *pan = 0.0f;
        *surroundPan = 0.0f;
        break;
    }
}
