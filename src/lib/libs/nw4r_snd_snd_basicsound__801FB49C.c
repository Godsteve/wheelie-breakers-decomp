/* lib/libs/nw4r_snd_snd_basicsound__801FB49C.c: nw4r_snd_BasicSound_ctor. Belongs to lib/libs/nw4r_snd_snd_basicsound.c, kept apart because its declarations differ from its neighbours'. */
/* 801FB49C size 0xD4 likely: vtable 802A2E60, object order, behaviour */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Constructor of BasicSound, the parent of all sound kinds. Clears the links to players and handles and sets
 * neutral start values. */
extern "C" BasicSound* nw4r_snd_BasicSound_ctor(BasicSound* self, int priority, int ambientPriority) {
    SetVtable(self, nw4r_snd_BasicSound_vtable);
    /* not connected to any player or handle yet */
    self->mHeap = NULL;
    self->mGeneralHandle = NULL;
    self->mTempGeneralHandle = NULL;
    self->mSoundPlayer = NULL;
    self->actor_ = NULL;
    self->mExtSoundPlayer = NULL;
    /* values from the 3D position */
    self->mAmbientParam.volume = 1.0f;
    self->mAmbientParam.pitch = 1.0f;
    self->mAmbientParam.pan = 0.0f;
    self->mAmbientParam.surroundPan = 0.0f;
    self->mAmbientParam.fxSend = 0.0f;
    self->mAmbientParam.lpf = 0.0f;
    /* values from the sound actor */
    self->actorValues_.volume = 1.0f;
    self->actorValues_.pitch = 1.0f;
    self->actorValues_.pan = 0.0f;
    self->mFadeVolume.InitValue(0.0f);
    self->mPauseFadeVolume.InitValue(0.0f);
    /* -1: no sound */
    self->mId = -1;
    self->mExtMoveVolume.InitValue(0.0f);
    /* list nodes that are in no list yet */
    InitNode(self->mNodePrio);
    InitNode(self->mNodePlayerPlay);
    InitNode(self->mNodePlayerPrio);
    InitNode(self->mNodeExtPlay);
    /* callbacks for 3D sound */
    self->ambient_.paramUpdateCallback = NULL;
    self->ambient_.argUpdateCallback = NULL;
    self->ambient_.argAllocaterCallback = NULL;
    self->ambient_.arg = NULL;
    self->ambient_.argSize = 0;
    self->mVoiceOutCount = 1;
    self->mPriority = priority;
    self->mAmbientParam.priority = ambientPriority;
    return self;
}
