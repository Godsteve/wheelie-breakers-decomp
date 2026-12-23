/* lib/libs/nw4r_snd_snd_sound3dactor__802054F0.c: nw4r_snd_Sound3DActor_SetupSound. Belongs to lib/libs/nw4r_snd_snd_sound3dactor.c, kept apart because its declarations differ from its neighbours'. */
/* 802054F0 size 0x178 likely: vtable 802A3278, object order */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

extern "C" {
Sound3DParam* __ct__Q34nw4r3snd12Sound3DParamFv(Sound3DParam* self);
const SoundArchive* nw4r_snd_SoundArchivePlayer_GetSoundArchive(const SoundArchivePlayer* self);
}
extern "C" SoundStartable::StartResult detail_SetupSoundWithAmbientInfo__Q34nw4r3snd10SoundActorFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfoPQ54nw4r3snd6detail10BasicSound11AmbientInfoPv(
    SoundActor* self, SoundHandle* handle, u32 soundId, bool holdFlag, BasicSound::AmbientInfo* ambientInfo, const SoundStartable::StartInfo* startInfo);
/* conversion of an object to its second base class: NULL stays NULL */
inline const void* GetSecondBase(const void* object, u32 offset) {
    if (object != NULL) {
        object = ut::AddOffsetToPtr(object, offset);
    }
    return object;
}
/* Prepares a sound at the position of this actor. Collects position, speed and the 3D settings of the sound and
 * passes them on with the callbacks that keep them up to date. */
extern "C" SoundStartable::StartResult nw4r_snd_Sound3DActor_SetupSound(Sound3DActor* self, SoundHandle* handle, u32 soundId, bool holdFlag,
                                                                       const SoundStartable::StartInfo* startInfo) {
    Sound3DParam actorParam;
    __ct__Q34nw4r3snd12Sound3DParamFv(&actorParam);
    /* where the actor is and how it moves */
    actorParam.position = self->mPosition;
    actorParam.velocity = self->mVelocity;
    actorParam.userParam = self->mUserParam;

    if (self->mSoundArchivePlayer3D != NULL) {
        const SoundArchive& archive = *nw4r_snd_SoundArchivePlayer_GetSoundArchive(self->mSoundArchivePlayer3D);
        SoundArchive::Sound3DParam param;
        /* how fast the sound gets quieter and how strong the Doppler effect is */
        if (archive.detail_ReadSound3DParam(soundId, &param)) {
            actorParam.controlBits = param.flags;
            actorParam.decayCurve = param.decayCurve;
            actorParam.decayRatio = param.decayRatio;
            actorParam.dopplerAmount = param.dopplerAmount;
        }
        actorParam.soundUserParam = archive.GetSoundUserParam(soundId);
    }

    /* callbacks: update of the sound, update of the position, memory */
    BasicSound::AmbientInfo ambientInfo = {
        (BasicSound::AmbientParamUpdateCallback*)&self->mManager,
        (BasicSound::AmbientArgUpdateCallback*)GetSecondBase(self, offsetof(Sound3DActor, vtable2)),
        (BasicSound::AmbientArgAllocaterCallback*)GetSecondBase(&self->mManager, offsetof(Sound3DManager, vtable2)),
        &actorParam,
        sizeof(Sound3DParam),
    };
    SoundStartable::StartResult result =
        detail_SetupSoundWithAmbientInfo__Q34nw4r3snd10SoundActorFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfoPQ54nw4r3snd6detail10BasicSound11AmbientInfoPv(
            self, handle, soundId, holdFlag, &ambientInfo, startInfo);
    /* 3D sounds use pan curve number 3 */
    if (handle->mSound != NULL) {
        SetPanCurve__Q44nw4r3snd6detail10BasicSoundFQ34nw4r3snd8PanCurve(handle->mSound, (PanCurve)3);
    }
    return result;
}
