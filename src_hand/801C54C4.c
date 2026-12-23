/* wb-flags: -lang=c++ -ipa file -inline auto -fp_contract off -Cpp_exceptions off -use_lmw_stmw off -sdata 0 -sdata2 0 */
#include "wb/hbm_remote.h"

extern "C" {
void OSCreateAlarm(OSAlarm *alarm);
}

using namespace homebutton;

/* data that all remotes share, one entry each */
static bool sBatteryFlag[WPAD_MAX_CONTROLLERS];         /* the battery level has arrived */
static OSAlarm sAlarm[WPAD_MAX_CONTROLLERS];
static OSAlarm sAlarmSoundOff[WPAD_MAX_CONTROLLERS];    /* ends the rest of a silenced speaker */
static Controller *sThis[WPAD_MAX_CONTROLLERS];

/* Prepares the object for one remote and enters it in the shared table, where the callbacks of
   the remote library look it up by channel. */
extern "C" Controller *homebutton_Controller_ctor(Controller *self, int chan, RemoteSpk *speaker) {
    self->chan = chan;
    self->rumble = false;
    self->spVol = 1.0f;
    self->remotespk = speaker;
    self->mOldConnectCallback = NULL;
    self->mOldExtensionCallback = NULL;
    self->mCallbackFlag = false;
    self->mSoundOffFlag = false;
    self->mRumbleFlag = true;

    if (chan < WPAD_MAX_CONTROLLERS) {
        sBatteryFlag[chan] = false;
        OSCreateAlarm(&sAlarm[chan]);
        OSCreateAlarm(&sAlarmSoundOff[chan]);
        sThis[chan] = self;
    }
    return self;
}
