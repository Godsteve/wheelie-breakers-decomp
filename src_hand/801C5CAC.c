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
