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
