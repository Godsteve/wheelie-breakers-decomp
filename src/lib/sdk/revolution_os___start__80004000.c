/* lib/sdk/revolution_os___start__80004000.c: __check_pad3. Belongs to lib/sdk/revolution_os___start.c, kept apart because its declarations differ from its neighbours'. */
/* 80004000 size 0x28 exact match: decomp-toolkit library signature match */
#include "wb/sdk.h"

/* source: libs/petari/src/RVL_SDK/os/init/__start.c */
void OSResetSystem(int reset, u32 reset_code, int force_menu);

u16 Pad3Button : 0x800030E4; /* buttons of the fourth controller, read by the boot program */

#pragma section code_type ".init"

/* Resets the console when all buttons of the mask 0xEEF are held on the pad whose state is in Pad3Button. The
 * start code calls it before main. */
static void __check_pad3(void) {
    if ((Pad3Button & 0xEEF) == 0xEEF) {
        OSResetSystem(0, 0, 0);
    }
}
