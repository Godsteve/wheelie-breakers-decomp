/* game/race2/story_story_script_part2.c  0x8009FABC-0x8009FAFC. File name and borders are suggestions; see docs/regions/race2.md. */
#include "wb/race2.h"

s32 StoryScriptUnk88_dtor(s32 arg0, s32 arg1);
void __dl__FPv(s32 arg0);

/* 8009FABC size 0x40 likely: element dtor of the 2 x 0x24 array at +88 | live: ran only where expected */
s32 StoryScriptUnk88_dtor(s32 arg0, s32 arg1) {
    if ((arg0 != 0) && (arg1 > 0)) {
        __dl__FPv(arg0);
    }
    return arg0;
}
