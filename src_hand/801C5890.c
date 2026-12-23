#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#define WB_R4H_HBM
#include "wb/lib_r4h.h"

using namespace homebutton;

extern "C" const f32 lbl_80262654[];            /* -10000.0f, in .rodata */

/* Puts the pointer position of this controller on a fixed value that stands for "not on the screen". */
void Controller::setInValidPos() {
    mHBController.x = lbl_80262654[0];
    mHBController.y = lbl_80262654[0];
}

#pragma cplusplus reset
