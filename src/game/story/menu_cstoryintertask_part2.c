/* game/story/menu_cstoryintertask_part2.c  0x800BD000-0x800BD03C. File name and borders are suggestions; see docs/regions/story.md. */
#include "wb/story.h"

s32 CStoryInterTask_Draw(void *arg0);
void StoryInterCtrl_Draw(void *arg0);

/* 800BD000 size 0x3C proven: RTTI class CStoryInterTask, vtable 8026CF08; slot 68 */
s32 CStoryInterTask_Draw(void *arg0) {
    s32 temp_r0;

    temp_r0 = M2C_FIELD(arg0, s32 *, 0x18);
    if ((temp_r0 != 0) && (temp_r0 == 1)) {
        StoryInterCtrl_Draw(M2C_FIELD(arg0, void **, 0x1C));
    }
    return 0;
}
