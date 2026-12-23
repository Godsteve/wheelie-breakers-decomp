/* lib/libs/nw4r_snd_snd_basicsound__801FBC1C.c: nw4r_snd_BasicSound_Update. Belongs to lib/libs/nw4r_snd_snd_basicsound.c, kept apart because its declarations differ from its neighbours'. */
/* 801FBC1C size 0x604 likely: vtable 802A2E60, object order, behaviour */
#include "wb/libs.h"

/* wb-flags: -inline auto -ipa file -fp_contract off -Cpp_exceptions off */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* the last two virtual functions, which the shared class does not declare as virtual */
class BasicSoundBase : public BasicSound {
public:
    virtual void UpdateMoveValue(); // 0x30
    virtual void UpdateParam();     // 0x34

    void Stop() { /* Stop(0) */
        BasicPlayer& player = GetBasicPlayer();
        Shutdown();
    }
};

/* what the ambient callback calculates: values for the sound and for each of its voices */
struct AmbientSoundParam : public SoundParam { /* size 0x7C */
    VoiceOutParam voiceOutParam[BasicSound::VOICE_OUT_COUNT_MAX]; // 0x1C
};

struct SoundActorData : public SoundActor {
    ActorValues actorValues_; // 0x48
};

/* once per sound frame */
extern "C" void nw4r_snd_BasicSound_Update(BasicSoundBase* self) {
    BasicPlayer& player = self->GetBasicPlayer();

    if (self->mAutoStopFlag && player.IsActive()) {
        if (self->mAutoStopCounter == 0) {
            if (self->pausePhase_ == BasicSound::PAUSE_NONE || self->pausePhase_ == BasicSound::PAUSE_FADING_IN) {
                self->Stop();
                return;
            }
        } else {
            self->mAutoStopCounter--;
        }
    }

    bool startPlayer = false;
    if (!self->mStartedFlag) {
        if (!self->mStartFlag) {
            return;
        }
        if (!self->IsPrepared()) {
            return;
        }
        startPlayer = true;
    }

    if (player.IsStarted() && self->mUpdateCounter < 0xFFFFFFFF) {
        self->mUpdateCounter++;
    }
    if (!player.IsActive()) {
        self->Shutdown();
        return;
    }

    if (self->pausePhase_ == BasicSound::PAUSE_FADING_OUT || self->pausePhase_ == BasicSound::PAUSE_FADING_IN) {
        self->mPauseFadeVolume.Update();
    } else if (self->pausePhase_ == BasicSound::PAUSE_NONE) {
        self->UpdateMoveValue();
    }

    if (self->ambient_.argUpdateCallback != NULL) {
        self->ambient_.argUpdateCallback->detail_UpdateAmbientArg(self->ambient_.arg, self);
    }
    if (self->ambient_.paramUpdateCallback != NULL) {
        AmbientSoundParam param;
        self->ambient_.paramUpdateCallback->detail_UpdateAmbientParam(self->ambient_.arg, self->mId, self->mVoiceOutCount, &param);
        self->mAmbientParam = param;
        for (int i = 0; i < self->mVoiceOutCount; i++) {
            player.mTrackParam[i] = param.voiceOutParam[i];
        }
    }
    if (self->actor_ != NULL) {
        self->actorValues_ = static_cast<SoundActorData*>(self->actor_)->actorValues_;
    }
    self->UpdateParam();

    if (self->mFadeOutFlag && self->mFadeVolume.IsFinished()) {
        self->mFadeOutFlag = false;
        self->Shutdown();
        return;
    }

    if (startPlayer) {
        if (player.Start()) {
            self->mStartedFlag = true;
            self->mStartFlag = false;
        } else {
            self->Shutdown();
            return;
        }
    }

    if (self->pausePhase_ == BasicSound::PAUSE_FADING_OUT) {
        if (self->mPauseFadeVolume.IsFinished()) {
            player.Pause(true);
            self->pausePhase_ = BasicSound::PAUSE_HOLDING;
        }
    } else if (self->pausePhase_ == BasicSound::PAUSE_FADING_IN) {
        if (self->mPauseFadeVolume.IsFinished()) {
            self->pausePhase_ = BasicSound::PAUSE_NONE;
        }
    }

    if (self->resumePending_) {
        player.Pause(false);
        self->resumePending_ = false;
    }
}
