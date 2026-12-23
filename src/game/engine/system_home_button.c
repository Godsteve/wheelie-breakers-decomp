/* game/engine/system_home_button.c  0x80023060-0x80023098. File name and borders are suggestions; see docs/regions/engine.md. */
#include "wb/engine.h"

void HomeButton_Create(void);
extern s32 g_homeButton;
s32 operator_new(s32 arg0, s32 arg1);

/* 80023060 size 0x38 proven: allocates singleton 803B1EE0 */
void HomeButton_Create(void) {
    if ((s32) g_homeButton == 0) {
        g_homeButton = operator_new(0x6C, 0);
    }
}
