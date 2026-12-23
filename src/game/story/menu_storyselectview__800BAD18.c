/* game/story/menu_storyselectview__800BAD18.c: StorySelectView_MoveCursor. Belongs to game/story/menu_storyselectview.c, kept apart because its declarations differ from its neighbours'. */
/* 800BAD18 size 0x220 tested: changes cursor field, refreshes help text; class name invented | live: off: the cursor stays when the d-pad is pressed */
#include "wb/story.h"

typedef struct SelectView {
    u8 unk0[0x16C];
    s32 column;                 /* 0x16C */
    s32 row;                    /* 0x170 */
} SelectView;
typedef struct StageRow {
    s32 stages[4];              /* numbers of the stages in this row, 0 none */
} StageRow;
extern StageRow sStorySelectStageTable[4];
void StorySelectView_SetButtonState(SelectView *self, s32 button, s32 state);

/* Moves the cursor of the stage selection and returns the new column. Left and up go back, right and down go
 * forward; empty places are skipped, and past the end of a row the cursor changes to the next or previous row. */
s32 StorySelectView_MoveCursor(SelectView *self, s32 buttons) {
    s32 columnCount = 4;

    /* The old button becomes idle. */
    StorySelectView_SetButtonState(self, self->column, 1);
    switch (buttons) {
    /* Left or up: one place back, two when that place is empty. The first place of the first row is the end. */
    case 1:
    case 8:
        self->column--;
        if (self->row != 0 || self->column > 0) {
            if (sStorySelectStageTable[self->row].stages[self->column] == 0) {
                self->column--;
            }
        }
        break;
    /* Right or down. */
    case 2:
    case 4:
        self->column++;
        /* The last row can end with an empty place, so the cursor must stop at the third one then. */
        if (self->row == 3) {
            if (sStorySelectStageTable[self->row].stages[3] == 0 || self->column < 3) {
                if (self->column >= 2) {
                    columnCount = 3;
                } else {
                    self->column++;
                }
            }
        } else if (sStorySelectStageTable[self->row].stages[self->column] == 0) {
            self->column++;
        }
        break;
    }
    /* Past the end of the row: stop in the last row, else go to the start of the next one. */
    if (self->column > columnCount - 1) {
        if (self->row == 3) {
            if (sStorySelectStageTable[self->row].stages[3] != 0) {
                self->column = 3;
            } else {
                self->column = 2;
            }
        } else {
            self->row++;
            self->column = 0;
        }
    /* Before the start of the row: stay in the first row, else go to the last used place of the row before. */
    } else if (self->column < 0) {
        if (self->row == 0) {
            self->row = 0;
            self->column = 0;
        } else {
            self->row--;
            self->column = 3;
            if (sStorySelectStageTable[self->row].stages[self->column] == 0) {
                self->column = 2;
            }
        }
    }
    /* The new button becomes selected. */
    StorySelectView_SetButtonState(self, self->column, 0);
    return self->column;
}
