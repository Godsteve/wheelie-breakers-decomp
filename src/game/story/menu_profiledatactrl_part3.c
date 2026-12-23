/* game/story/menu_profiledatactrl_part3.c  0x800A9398-0x800A93A8. File name and borders are suggestions; see docs/regions/story.md. */
#include "wb/story.h"

s32 ProfileDataCtrl_GetResult(void *arg0);
s32 ProfileDataCtrl_GetSlot(void *arg0);

/* 800A9398 size 0x8 tested: one-field accessor or forwarder used by the task | live: forced to 2 (cancel) on an empty slot: title screen instead of Name Entry */
s32 ProfileDataCtrl_GetResult(void *arg0) {
    return M2C_FIELD(arg0, s32 *, 0x18);
}

/* 800A93A0 size 0x8 tested: one-field accessor or forwarder used by the task | live: row 2 chosen: slot 2 becomes active; forced to 4: slot 4 becomes active */
s32 ProfileDataCtrl_GetSlot(void *arg0) {
    return M2C_FIELD(arg0, s32 *, 0x10);
}
