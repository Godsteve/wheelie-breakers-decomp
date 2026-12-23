/* game/menu/matchup_match_up_top_task__8011C734.c: CMatchUpTopView_Draw. Belongs to game/menu/matchup_match_up_top_task.c, kept apart because its declarations differ from its neighbours'. */
/* 8011C734 size 0x168 proven: entries and text */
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

typedef struct CMatchUpTopView {
    void *models[14];
    Anm *anims[31];             /* 0x38: six per item */
    Vec3f modelPos[7];          /* 0xB4 */
    u8 unk108[8];
    s32 itemState[5];           /* 0x110 */
    s32 cursor;
    s32 visible;
    Vec3f textPos[12];          /* 0x12C */
    Vec3f textSize[12];         /* 0x1BC */
    s32 fontSize[12];           /* 0x24C */
    s32 textAlign[12];          /* 0x27C: 0 left, 2 centre */
    const char *texts[12];      /* 0x2AC: helps start at 6 */
    CButtonGuide *guide;
    f32 widthScale;             /* 0.75 in widescreen */
} CMatchUpTopView;

/* Draws the match-up top menu: the models and texts of the four items, and the button help. */
void CMatchUpTopView_Draw(CMatchUpTopView *self, void *layer) {
    s32 i;
    s32 text;

    if (self->visible) {
        for (i = 1; i < 7; i++) {
            /* models 5 and 6 are not drawn, and model 0 is left out by the loop */
            if (i != 6) {
                Mtx34 mtx;
                Vec3f scale;
                Mtx34_ctor(&mtx);
                Mtx34_SetTrans(&mtx, &self->modelPos[i]);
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
    }
    for (text = 1; text < 5; text++) {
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
