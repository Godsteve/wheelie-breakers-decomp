/* lib/sdk/rvl_wpad_wpadmem__80180748.c: WPADSetGameTitleUtf16. Belongs to lib/sdk/rvl_wpad_wpadmem.c, kept apart because its declarations differ from its neighbours'. */
/* 80180748 size 0xB8 likely: copies up to 16 wide characters */
#include "wb/sdk.h"

extern u16 __wpadGameTitle[17];

/* Remembers the title that is written to the remotes together with the game's other data.
   At most 16 characters are taken; the last entry always stays 0 so that the text ends. */
void WPADSetGameTitleUtf16(const u16 *title) {
    s32 i;

    for (i = 0; i < 16; i++) {
        __wpadGameTitle[i] = title[i];
        if (__wpadGameTitle[i] == 0) {
            break;
        }
    }
    __wpadGameTitle[16] = 0;
}
