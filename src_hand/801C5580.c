#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#define WB_R4H_HBM
#include "wb/lib_r4h.h"

using namespace homebutton;

extern "C" void OSCancelAlarm(OSAlarm *alarm);
extern "C" void __dl__FPv(void *ptr);
extern "C" OSAlarm lbl_8030AD70[WPAD_MAX_CONTROLLERS];       /* Controller::sAlarm */

/* Destructor of the HOME menu controller: cancels its two alarms, and frees the memory when deleteFlag is above
 * 0. */
extern "C" Controller *__dt__Q210homebutton10ControllerFv(Controller *self, s16 deleteFlag) {
    if (self) {
        OSCancelAlarm(&lbl_8030AD70[self->mHBController.chan]);
        OSCancelAlarm(&Controller::sAlarmSoundOff[self->mHBController.chan]);
        if (deleteFlag > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}

#pragma cplusplus reset
