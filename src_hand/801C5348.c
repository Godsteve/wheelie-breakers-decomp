#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#define WB_R4H_HBM
#include "wb/lib_r4h.h"

using namespace homebutton;

extern "C" {
s32 WPADIsSpeakerEnabled(s32 chan);
s32 WPADControlSpeaker(s32 chan, u32 command, HBMWPADCallback callback);
void OSSetAlarmUserData(OSAlarm *alarm, void *userData);
void OSCancelAlarm(OSAlarm *alarm);
void OSSetAlarm(OSAlarm *alarm, s64 tick, HBMAlarmCallback callback);
}

inline void Controller::soundOff(s32 msec) {
    s32 chan = getChan();

    if (WPADIsSpeakerEnabled(chan)) {
        WPADControlSpeaker(chan, WPAD_SPEAKER_MUTE, NULL);
        OSSetAlarmUserData(&sAlarmSoundOff[chan], (void *)chan);
        OSCancelAlarm(&sAlarmSoundOff[chan]);
        OSSetAlarm(&sAlarmSoundOff[chan], OSMillisecondsToTicks(msec), soundOnCallback);
        mSoundOffFlag = true;
    }
}

/* Called when something is plugged into or out of a Wii Remote while the HOME menu is active. While an
 * extension starts up, sound is switched off for a time of 1000. Then the old extension callback of the game is
 * called. */
extern "C" void homebutton_Controller_wpadExtensionCallback(s32 chan, s32 result) {
    switch (result) {
    case REMOTE_ADDON_STARTING:
        Controller::sThis[chan]->soundOff(1000);
        break;
    }
    if (Controller::sThis[chan]->mOldExtensionCallback) {
        Controller::sThis[chan]->mOldExtensionCallback(chan, result);
    }
}

#pragma cplusplus reset
