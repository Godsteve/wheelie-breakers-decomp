/* lib/libs/rvl_sdk_homebuttonmenulib_hbmcontroller.c  0x801C5234-0x801C5458. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"


/* 801C5234 size 0x114 likely: position in the library object order, behaviour and call structure */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#define WB_R4H_HBM
#include "wb/lib_r4h.h"

using namespace homebutton;

extern "C" {
HBMWPADCallback WPADSetExtensionCallback(s32 chan, HBMWPADCallback callback);
s32 WPADControlSpeaker(s32 chan, u32 command, HBMWPADCallback callback);
void homebutton_Controller_wpadExtensionCallback(s32 chan, s32 result);
void homebutton_Controller_wpadConnectCallback(s32 chan, s32 result);
}

/* Called when a Wii Remote connects or disconnects while the HOME menu is active. After a connection it
 * installs the extension callback once and turns the speaker off; after a disconnection it puts the old
 * extension callback back and clears the sound flags. Then the old connect callback of the game is called. */
extern "C" void homebutton_Controller_wpadConnectCallback(s32 chan, s32 result) {
    switch (result) {
    case REMOTE_OK:
        /* install the extension callback only once */
        if (!Controller::sThis[chan]->mCallbackFlag) {
            WPADSetExtensionCallback(chan, homebutton_Controller_wpadExtensionCallback);
            Controller::sThis[chan]->mCallbackFlag = true;
        }
        WPADControlSpeaker(chan, REMOTE_SPEAKER_OFF, NULL);
        break;
    case REMOTE_NOT_CONNECTED:
        WPADSetExtensionCallback(chan, Controller::sThis[chan]->mOldExtensionCallback);
        Controller::sThis[chan]->mCallbackFlag = false;
        Controller::sThis[chan]->mCheckSoundTimeFlag = false;
        Controller::sThis[chan]->mCheckSoundIntervalFlag = false;
        break;
    }
    /* never call this function again through the saved pointer */
    if (Controller::sThis[chan]->mOldConnectCallback
        && Controller::sThis[chan]->mOldConnectCallback != homebutton_Controller_wpadConnectCallback) {
        Controller::sThis[chan]->mOldConnectCallback(chan, result);
    }
}

#pragma cplusplus reset
#pragma pop

/* 801C5348 size 0x110 likely: position in the library object order, behaviour and call structure */
#pragma push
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
#pragma pop
