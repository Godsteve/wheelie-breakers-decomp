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
