/* game/menu/story_story_next_task__8011E770.c: CStoryNextView_OnKey. Belongs to game/menu/story_story_next_task.c, kept apart because its declarations differ from its neighbours'. */
/* 8011E770 size 0x130 proven: up/down over 2..3 */
#include "wb/menu.h"

typedef struct Anm {
    u8 unk0[0x20];
    s32 length;
} Anm;

typedef struct CStoryNextView {
    void *models[14];
    Anm *anims[11];             /* 0x38 */
    Vec3f modelPos[5];          /* 0x64 */
    u8 unkA0[0x18];
    s32 unkB8[2];
    s32 itemState[5];           /* 0xC0 */
    s32 cursor;                 /* 0xD4: 2 or 3 */
    s32 visible;
    Vec3f textPos[12];          /* 0xDC */
    Vec3f textSize[12];         /* 0x16C */
    s32 fontSize[12];           /* 0x1FC */
    s32 textAlign[12];          /* 0x22C: 0 left, 2 centre */
    const char *texts[12];      /* 0x25C: helps start at 6 */
    CButtonGuide *guide;
    f32 widthScale;             /* 0.75 in widescreen */
} CStoryNextView;
void Anm_Restart(Anm *anm);
void *Anm_GetObj(Anm *anm);
void Model_SetAnim(void *model, void *obj);
extern void *gMenuData;
void MenuData_SetHelpText(void *menuData, const char *text);

/* Moves the cursor of the "next stage" menu between the items 2 and 3 and changes the help line. Returns the
 * item under the cursor. */
s32 CStoryNextView_OnKey(CStoryNextView *self, s32 key) {
    const s32 previous = self->cursor;

    switch (key) {
    /* up */
    case 8:
        self->cursor--;
        break;
    /* down */
    case 4:
        self->cursor++;
        break;
    }
    /* go round at the ends */
    if (self->cursor > 3) {
        self->cursor = 2;
    } else if (self->cursor < 2) {
        self->cursor = 3;
    }
    MenuData_SetHelpText(gMenuData, self->texts[self->cursor + 6]);
    /* the old item becomes normal, the new one is marked */
    if (previous != self->cursor) {
        s32 item = previous;
        self->itemState[item] = 1;
        Anm_Restart(self->anims[item * 2 + 1]);
        Model_SetAnim(self->models[item], Anm_GetObj(self->anims[item * 2 + 1]));
        item = self->cursor;
        self->itemState[item] = 0;
        Anm_Restart(self->anims[item * 2]);
        Model_SetAnim(self->models[item], Anm_GetObj(self->anims[item * 2]));
    }
    return self->cursor;
}
