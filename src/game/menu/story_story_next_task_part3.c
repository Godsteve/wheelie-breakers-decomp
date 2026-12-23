/* game/menu/story_story_next_task_part3.c  0x8011DE28-0x8011DE64. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

void CStoryNextMenu_Draw(void *arg0);
s32 CStoryNextTask_Draw(void *arg0);

/* 8011DE28 size 0x3C proven: vtable slot +68 of RTTI class CStoryNextTask */
s32 CStoryNextTask_Draw(void *arg0) {
    s32 temp_r0;

    temp_r0 = M2C_FIELD(arg0, s32 *, 0x18);
    if ((temp_r0 != 0) && (temp_r0 == 1)) {
        CStoryNextMenu_Draw(M2C_FIELD(arg0, void **, 0x1C));
    }
    return 0;
}
