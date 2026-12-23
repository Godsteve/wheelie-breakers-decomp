/* lib/libs/rvl_sdk_homebuttonmenulib_hbmcontroller_4.c  0x801C5CAC-0x801C5D98. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"


/* 801C5CAC size 0x84 likely: position in the library object order, behaviour and call structure */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#define WB_R4H_HBM
#include "wb/lib_r4h.h"

using namespace homebutton;

extern "C" s32 WPADGetInfoAsync(s32 chan, void *info, HBMWPADCallback callback);
extern "C" void homebutton_Controller_wpadGetInfoCallback(s32 chan, s32 result);

/* Asks the Wii Remote for its status (battery and so on); the answer comes later through the callback. Returns
 * REMOTE_BUSY when the channel is not valid or while the controller plays a sound or rumbles, else the result
 * of the request. */
extern "C" s32 getInfoAsync__Q210homebutton10ControllerFP8WPADInfo(Controller *self, void *info) {
    if (self->getChan() >= WPAD_MAX_CONTROLLERS) {
        return REMOTE_BUSY;
    }
    if (self->isPlayingSound() || self->isRumbling()) {
        return REMOTE_BUSY;
    }
    return WPADGetInfoAsync(self->getChan(), info, homebutton_Controller_wpadGetInfoCallback);
}

#pragma cplusplus reset
#pragma pop

/* 801C5D30 size 0x24 likely: position in the library object order, behaviour and call structure */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#define WB_R4H_HBM
#include "wb/lib_r4h.h"

using namespace homebutton;

extern "C" bool lbl_8030AD68[];                 /* Controller::sBatteryFlag */

/* Called when the status of a Wii Remote has arrived. After success it sets the battery flag of this channel. */
extern "C" void homebutton_Controller_wpadGetInfoCallback(s32 chan, s32 result) {
    if (result == REMOTE_OK && chan < WPAD_MAX_CONTROLLERS) {
        lbl_8030AD68[chan] = true;
    }
}

#pragma cplusplus reset
#pragma pop

/* 801C5D54 size 0x24 likely: position in the library object order, behaviour and call structure */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#define WB_R4H_HBM
#include "wb/lib_r4h.h"

using namespace homebutton;

extern "C" bool lbl_8030AD68[];                 /* Controller::sBatteryFlag */

/* Returns whether the battery status of this controller has arrived. False for a channel that is not valid. */
extern "C" bool homebutton_Controller_getBatteryFlag(const Controller *self) {
    if (self->getChan() >= WPAD_MAX_CONTROLLERS) {
        return false;
    }
    return lbl_8030AD68[self->getChan()];
}

#pragma cplusplus reset
#pragma pop

/* 801C5D78 size 0x20 likely: position in the library object order, behaviour and call structure */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#define WB_R4H_HBM
#include "wb/lib_r4h.h"

using namespace homebutton;

extern "C" bool lbl_8030AD68[];                 /* Controller::sBatteryFlag */

/* Clears the battery flag before a new status request. A channel that is not valid is ignored. */
extern "C" void clrBatteryFlag__Q210homebutton10ControllerFv(Controller *self) {
    if (self->getChan() >= WPAD_MAX_CONTROLLERS) {
        return;
    }
    lbl_8030AD68[self->getChan()] = false;
}

#pragma cplusplus reset
#pragma pop
