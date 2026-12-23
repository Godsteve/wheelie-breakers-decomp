/* game/story/menu_storyselectview__800BAF38.c: StorySelectView_GetSelectedStage. Belongs to game/story/menu_storyselectview.c, kept apart because its declarations differ from its neighbours'. */
/* 800BAF38 size 0x24 tested: table 8026CD98[row*4+column] | live: =7 starts stage 7 (title screen of save stage 6): returns the 1-based stage number */
#include "wb/story.h"

extern s32 sStorySelectStageTable[][4];
typedef struct StorySelectCursor {
    u8 unk0[0x16C];
    s32 column; /* 0x16C */
    s32 row;    /* 0x170 */
} StorySelectCursor;

/* Returns the stage number under the cursor, counted from 1, or 0 for an empty place. */
s32 StorySelectView_GetSelectedStage(StorySelectCursor *self) {
    return sStorySelectStageTable[self->row][self->column];
}
