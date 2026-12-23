/* lib/libs/nw4r_snd_snd_remotespeaker__80201F0C.c: IntervalAlarmHandler__Q34nw4r3snd13RemoteSpeakerFP7OSAlarmP9OSContext. Belongs to lib/libs/nw4r_snd_snd_remotespeaker.c, kept apart because its declarations differ from its neighbours'. */
/* 80201F0C size 0x70 likely: WPAD speaker calls, WENC encode, object order */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

extern "C" {
void* OSGetAlarmUserData(void* alarm);
void OSCancelAlarm(void* alarm);
}
/* The interval alarm rings one second after the last sound for a Wii Remote. If the speaker stayed silent until
 * then, the counting of its playing time starts from the beginning with the next sound. */
extern "C" void IntervalAlarmHandler__Q34nw4r3snd13RemoteSpeakerFP7OSAlarmP9OSContext(void* alarm, void* context) {
    ut::InterruptState lock = ut::LockInterrupts();
    RemoteSpeaker* speaker = static_cast<RemoteSpeaker*>(OSGetAlarmUserData(alarm));
    if (speaker->mIntervalFlag) {
        OSCancelAlarm(ut::AddOffsetToPtr(speaker, 0x40)); /* the alarm that limits the playing time */
        speaker->mContinueFlag = false;
    }
    speaker->mIntervalFlag = false;
    lock.Unlock();
}
