/* lib/libs/sound_sdy_3d__801E41D8.c: Sdy_Sound3DEngine_UpdateAmbientParam. Belongs to lib/libs/sound_sdy_3d.c, kept apart because its declarations differ from its neighbours'. */
/* 801E41D8 size 0x3D8 likely: slot of vtable 802A1E88, calls Sound3DCalculator functions */
#include "wb/libs.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;

extern "C" {
s32 Sdy_GetSoundIdClass(u32 soundId);
void Panic__Q24nw4r2dbFPCciPCce(const char *file, int line, const char *format, ...);
extern const char lbl_80262BE8[]; /* string pool of this file: file name first */
extern char lbl_802A1EC4[]; /* "NW4R:Pointer must not be NULL (p)" of LinkList.h */
extern char lbl_802A1EE8[]; /* "LinkList.h" */
extern char lbl_802A1EF4[]; /* the same two strings of another inline function */
extern char lbl_802A1F18[];
}

extern SoundAmbientParam lbl_8030BB80; /* the result of the last 3D calculation */

static inline const Sound3DListener &Listener_FromNode(const ut::LinkListNode *node) {
    if (node == NULL) {
        Panic__Q24nw4r2dbFPCciPCce(lbl_802A1EE8, 0x242, lbl_802A1EC4);
    }
    const Sound3DListener *listener = (const Sound3DListener *) ((const u8 *) node - 0x5C);
    if (listener == NULL) {
        Panic__Q24nw4r2dbFPCciPCce(lbl_802A1F18, 0x1BF, lbl_802A1EF4);
    }
    return *listener;
}

/* the checked *it of a debug build of LinkList.h */
static inline const Sound3DListener &Listener_FromIter(const Sound3DListenerList::ConstIterator &it) {
    return Listener_FromNode(it.mIterator.operator->());
}

/* Works out how a 3D sound is heard by all listeners: volume, priority, pan, front or back, and pitch. This
 * replaces the calculation of the sound library. updateFlag says which values are needed; the result goes into
 * ambientParam. */
extern "C" void Sdy_Sound3DEngine_UpdateAmbientParam(Sound3DEngine *self, const Sound3DManager *manager, const Sound3DParam *param, u32 soundId, u32 updateFlag, SoundAmbientParam *ambientParam) {
    if (manager == NULL) {
        Panic__Q24nw4r2dbFPCciPCce(lbl_80262BE8, 0x1A0, lbl_80262BE8 + 9);
    }
    if (param == NULL) {
        Panic__Q24nw4r2dbFPCciPCce(lbl_80262BE8, 0x1A1, lbl_80262BE8 + 0x31);
    }
    if (ambientParam == NULL) {
        Panic__Q24nw4r2dbFPCciPCce(lbl_80262BE8, 0x1A2, lbl_80262BE8 + 0x5C);
    }
    /* start with the lowest priority, the best listener counts */
    if (updateFlag & Sound3DEngine::CALC_PRIORITY) {
        ambientParam->priority = -manager->mMaxPriorityReduction;
    }
    const Sound3DListenerList &listeners2 = manager->Listeners();
    u32 listenerCount = listeners2.GetSize();
    f32 total = 0.0f;
    f32 loudest = 0.0f;
    s32 voice = 0;
    for (Sound3DListenerList::ConstIterator it = listeners2.GetBeginIter(); it != listeners2.GetEndIter(); it++, voice++) {
        const Sound3DListener &listener = Listener_FromIter(it);
        VoiceOutParam &out = ambientParam->voiceOutParam[voice];

        if (updateFlag & (Sound3DEngine::CALC_VOLUME | Sound3DEngine::CALC_PRIORITY)) {
            f32 volume;
            int priority;
            Sound3DCalculator::CalcVolumeAndPriority(*manager, listener, *param, &volume, &priority);
            /* voices are half as loud again, but never above 0.5 */
            if ((u8) Sdy_GetSoundIdClass(soundId) == 2) {
                volume *= 1.5f;
                if (volume > 0.5f) {
                    volume = 0.5f;
                }
            }
            if (updateFlag & Sound3DEngine::CALC_VOLUME) {
                out.volume = volume;
            }
            if (updateFlag & Sound3DEngine::CALC_PRIORITY) {
                ambientParam->priority = ut::Max(priority, (int) ambientParam->priority);
            }
        }
        total += out.volume;
        /* loudest listener and sum, for the common volume at the end */
        loudest = ut::Max(out.volume, loudest);
        if (updateFlag & (Sound3DEngine::CALC_PAN | Sound3DEngine::CALC_FRONT_BACK)) {
            f32 pan;
            f32 surroundPan;
            Sound3DCalculator::CalcPanParam panParam;
            /* speaker angles: 45, 30 and 120 degrees */
            panParam.stereoSpeakerAngle = 0.7853982f;
            panParam.frontSpeakerAngle = 0.5235988f;
            panParam.rearSpeakerAngle = 2.0943951f;
            panParam.initPan = 0.0f;
            Sound3DCalculator::CalcPan(*manager, listener, *param, panParam, &pan, &surroundPan);
            /* split screen: a player is heard only on one side, by turns left (-1) and right (1) */
            if (listenerCount != 1) {
                pan = (voice & 1) * 2 - 1;
            }
            if (updateFlag & Sound3DEngine::CALC_PAN) {
                out.pan = pan;
            }
            if (updateFlag & Sound3DEngine::CALC_FRONT_BACK) {
                out.surroundPan = surroundPan;
            }
        }
        if (updateFlag & Sound3DEngine::CALC_PITCH) {
            f32 pitch;
            Sound3DCalculator::CalcPitch(*manager, listener, *param, &pitch);
            /* keep the change of pitch by the speed of the sound in bounds */
            if (pitch > 3.0f) {
                pitch = 3.0f;
            } else if (pitch < 0.5f) {
                pitch = 0.5f;
            }
            out.pitch = pitch;
        }
    }
    /* several listeners together shall not be louder than the best one alone */
    if (total != 0.0f) {
        ambientParam->volume = loudest / total;
    }
    /* a copy of the last result */
    lbl_8030BB80 = *ambientParam;
}
