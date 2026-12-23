#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#define WB_R4H_HBM
#include "wb/lib_r4h.h"

using namespace homebutton;

extern "C" {
HBMWPADCallback WPADSetConnectCallback(s32 chan, HBMWPADCallback callback);
HBMWPADCallback WPADSetExtensionCallback(s32 chan, HBMWPADCallback callback);
s32 WPADProbe(s32 chan, u32 *type);
void homebutton_Controller_wpadExtensionCallback(s32 chan, s32 result);
void homebutton_Controller_wpadConnectCallback(s32 chan, s32 result);
}

/* Installs the connect and extension callbacks of the HOME menu for this controller and keeps the old ones, so
 * that they can be put back later. mCallbackFlag shows whether the controller is connected now. */
extern "C" void initCallback__Q210homebutton10ControllerFv(Controller *self) {
    u32 type;

    self->mOldConnectCallback = WPADSetConnectCallback(self->mHBController.chan, homebutton_Controller_wpadConnectCallback);
    self->mOldExtensionCallback = WPADSetExtensionCallback(self->mHBController.chan, homebutton_Controller_wpadExtensionCallback);
    self->mRumbleFlag = true;
    switch (WPADProbe(self->mHBController.chan, &type)) {
    case REMOTE_OK:
        self->mCallbackFlag = true;
        break;
    case REMOTE_NOT_CONNECTED:
        self->mCallbackFlag = false;
        break;
    }
}

#pragma cplusplus reset
