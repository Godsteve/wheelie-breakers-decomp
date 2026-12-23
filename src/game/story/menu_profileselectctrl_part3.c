/* game/story/menu_profileselectctrl_part3.c  0x800A72EC-0x800A72F4. File name and borders are suggestions; see docs/regions/story.md. */
#include "wb/story.h"

s32 ProfileSelectCtrl_GetCursor(void *arg0);

/* 800A72EC size 0x8 tested: one-field accessor or forwarder used by the task | live: forced to 2 while item 0 is chosen: the profile list opens instead of Name Entry */
s32 ProfileSelectCtrl_GetCursor(void *arg0) {
    return M2C_FIELD(arg0, s32 *, 0x10);
}
