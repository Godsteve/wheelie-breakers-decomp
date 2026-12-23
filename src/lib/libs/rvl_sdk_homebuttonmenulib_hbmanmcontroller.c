/* lib/libs/rvl_sdk_homebuttonmenulib_hbmanmcontroller.c  0x801C3A94-0x801C3AB0. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"


/* 801C3A94 size 0x1C likely: position in the library object order, behaviour and call structure */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#define WB_R4H_HBM
#include "wb/lib_r4h.h"

using namespace homebutton;

extern "C" u8 homebutton_GroupAnmController_vtable[];
struct GroupAnmControllerData {
    /* 0x00 */ void *vtable;
    /* 0x04 */ u8 unk04[0x1C];
    /* 0x20 */ void *mpAnimGroup;
    /* 0x24 */ void *mpAnim;
};

/* Constructor of the HOME menu class that plays an animation on a group of panes. It has no group and no
 * animation yet. */
extern "C" GroupAnmControllerData *__ct__Q210homebutton18GroupAnmControllerFv(GroupAnmControllerData *self) {
    self->vtable = homebutton_GroupAnmController_vtable;
    self->mpAnimGroup = NULL;
    self->mpAnim = NULL;
    return self;
}

#pragma cplusplus reset
#pragma pop
