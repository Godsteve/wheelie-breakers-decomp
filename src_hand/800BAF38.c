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
