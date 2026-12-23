/* game/menu/story_story_next_task_part5.c  0x8011E4C4-0x8011E610. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

void CStoryNextView_Update(void);

/* 8011E4C4 size 0x148 proven: texts, second entry "Exit Story Mode" */
#pragma push
#pragma dont_inline off
#pragma inline_depth(8)
#pragma always_inline on
#pragma cplusplus on
extern "C" {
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
extern void *gTextData;
extern void *gMenuData;
const char *TextData_GetText(void *textData, s32 file, s32 group, s32 index);
void MenuData_SetHelpText(void *menuData, const char *text);
void Anm_SetFrame(Anm *anm, f32 frame);
void Anm_Restart(Anm *anm);
void *Anm_GetObj(Anm *anm);
void Model_SetAnim(void *model, void *obj);
extern const s32 sStoryNextTextGroup[12]; /* text file */
extern const s32 lbl_802A7DB0[12]; /* group in the file */
extern const s32 sStoryNextTextId[12];

/* Puts the "next stage" menu in its start state: the cursor on item 2, all animations at their last frame, and
 * the texts. Only the items 2 and 3 are used. */
void CStoryNextView_Reset(CStoryNextView *self) {
    void *textData;
    s32 item;

    for (s32 i = 0; i < 5; i++) {
        /* state 1: normal, state 0: under the cursor */
        self->itemState[i] = 1;
    }
    self->cursor = 2;
    item = self->cursor;
    self->itemState[item] = 0;
    /* each item has two animations: under the cursor and normal */
    Anm_Restart(self->anims[item * 2]);
    Model_SetAnim(self->models[item], Anm_GetObj(self->anims[item * 2]));
    for (s32 i = 0; i < 10; i++) {
        Anm_SetFrame(self->anims[i], (f32)self->anims[i]->length);
    }
    textData = gTextData;
    /* the help line of item n is text n + 6 */
    if (textData != NULL) {
        for (s32 text = 0; text < 12; text++) {
            self->texts[text] = TextData_GetText(textData, sStoryNextTextGroup[text], lbl_802A7DB0[text], sStoryNextTextId[text]);
        }
    }
    MenuData_SetHelpText(gMenuData, self->texts[self->cursor + 6]);
    self->visible = 1;
}
}
#pragma cplusplus reset
#pragma pop

/* 8011E60C size 0x4 guess: empty | live: ran only where expected */
void CStoryNextView_Update(void) {

}
