/* lib/libs/nw4r_snd_snd_remotespeaker__80201748.c: Shutdown__Q34nw4r3snd13RemoteSpeakerFPFll_v. Belongs to lib/libs/nw4r_snd_snd_remotespeaker.c, kept apart because its declarations differ from its neighbours'. */
/* 80201748 size 0xAC likely: WPAD speaker calls, WENC encode, object order */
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
/* Stops the output at once and asks for the speaker to be switched off. callback is called when that is done.
 * A callback still waiting for an older request is called now with "no error". */
extern "C" void Shutdown__Q34nw4r3snd13RemoteSpeakerFPFll_v(Speaker* self, WPADCallback callback) {
    ut::InterruptState lock = ut::LockInterrupts();
    ClearParam(self);
    if (self->mWpadCallback != NULL) {
        self->mWpadCallback(self->mChannelIndex, 0);
        self->mValidCallbackFlag = false;
    }
    self->mUserCommand = RemoteSpeaker::COMMAND_SPEAKER_OFF;
    self->mWpadCallback = callback;
    self->mInitFlag = false;
    lock.Unlock();
}
