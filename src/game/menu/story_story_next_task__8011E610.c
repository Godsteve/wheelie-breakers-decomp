/* game/menu/story_story_next_task__8011E610.c: CStoryNextView_Draw. Belongs to game/menu/story_story_next_task.c, kept apart because its declarations differ from its neighbours'. */
/* 8011E610 size 0x160 proven: two entries */
#include "wb/menu.h"

typedef struct Mtx34 { f32 m[3][4]; } Mtx34;
void Mtx34_ctor(Mtx34 *mtx);
void Mtx34_SetTrans(Mtx34 *mtx, const void *trans);
void Mtx34_Scale(Mtx34 *mtx, const void *scale);
void Mtx34_dtor(Mtx34 *mtx, s32 mode);
void Model_DrawMtx(void *model, void *layer, Mtx34 *mtx, void *flag);
extern void *g_sceneManager;
extern void *gFontMgr;
f32 FontMgr_Print(void *manager, s32 wrap, u32 color, f32 x, f32 y, f32 width, s32 fontKind, const char *text);
f32 FontMgr_PrintAligned(void *manager, s32 wrap, u32 color, f32 left, f32 y, f32 right, f32 width, s32 fontKind, const char *text);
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

/* Draws the two items of the "next stage" menu (numbers 2 and 3), their texts and the button help. */
void CStoryNextView_Draw(CStoryNextView *self, void *layer) {
    s32 i;
    s32 text;

    if (self->visible) {
        for (i = 2; i < 4; i++) {
            Mtx34 mtx;
            Vec3f scale;
            Mtx34_ctor(&mtx);
            Mtx34_SetTrans(&mtx, &self->modelPos[i]);
            /* narrower in widescreen */
            scale.x = self->widthScale;
            scale.y = 1.0f;
            scale.z = 1.0f;
            Mtx34_Scale(&mtx, &scale);
            if (i != 5) {
                Model_DrawMtx(self->models[i], layer, &mtx, 0);
            }
            Mtx34_dtor(&mtx, -1);
        }
    }
    for (text = 2; text < 4; text++) {
        /* alignment of the text: 0 left, 2 centre */
        if (self->textAlign[text] == 0) {
            FontMgr_Print(gFontMgr, 1, -1, self->textPos[text].x, self->textPos[text].z, self->textSize[text].x, self->fontSize[text], self->texts[text]);
        } else if (self->textAlign[text] == 2) {
            f32 left = self->textPos[text].x - self->textSize[text].x / 2.0f;
            FontMgr_PrintAligned(gFontMgr, 0, -1, left, self->textPos[text].z, left + self->textSize[text].x, self->textSize[text].x, self->fontSize[text], self->texts[text]);
        }
    }
    CButtonGuide_Draw(self->guide);
}
