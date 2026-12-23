/* lib/libs/nw4r_snd_snd_remotespeaker__80201688.c: Setup__Q34nw4r3snd13RemoteSpeakerFPFll_v. Belongs to lib/libs/nw4r_snd_snd_remotespeaker.c, kept apart because its declarations differ from its neighbours'. */
/* 80201688 size 0xC0 likely: WPAD speaker calls, WENC encode, object order */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

extern "C" void OSCancelAlarm(void* alarm);
struct Speaker : RemoteSpeaker {
    s64 continueAlarm[6]; // 0x40: limits the time of uninterrupted playing
    s64 intervalAlarm[6]; // 0x70: rings after a second of silence
};

/* Stops the output and both alarms. */
inline void ClearParam(Speaker* self) {
    self->mPlayFlag = false;
    self->mEnableFlag = false;
    OSCancelAlarm(self->continueAlarm);
    self->mContinueFlag = false;
    OSCancelAlarm(self->intervalAlarm);
    self->mIntervalFlag = false;
}
/* The state of a speaker that is allowed to play but has not played anything yet. */
inline void InitParam(Speaker* self) {
    ClearParam(self);
    self->mContinueFlag = false;
    self->mPlayFlag = false;
    self->mEnableFlag = true;
    self->mIntervalFlag = false;
}
/* Asks for the speaker of a Wii Remote to be switched on. The work is done later by an alarm; callback
 * is called when it is finished. A callback still waiting for an older request is called now with "no error". */
extern "C" bool Setup__Q34nw4r3snd13RemoteSpeakerFPFll_v(Speaker* self, WPADCallback callback) {
    ut::InterruptState lock = ut::LockInterrupts();
    InitParam(self);
    if (self->mWpadCallback != NULL) {
        self->mWpadCallback(self->mChannelIndex, 0);
        self->mValidCallbackFlag = false;
    }
    self->mWpadCallback = callback;
    self->mUserCommand = RemoteSpeaker::COMMAND_SPEAKER_ON;
    self->mInitFlag = true;
    lock.Unlock();
    return true;
}
