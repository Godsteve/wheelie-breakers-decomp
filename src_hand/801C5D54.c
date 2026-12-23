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
