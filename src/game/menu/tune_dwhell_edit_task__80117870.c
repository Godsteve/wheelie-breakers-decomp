/* game/menu/tune_dwhell_edit_task__80117870.c: CDWhellEditView_Draw. Belongs to game/menu/tune_dwhell_edit_task.c, kept apart because its declarations differ from its neighbours'. */
/* 80117870 size 0x2C8 proven: rows, counter */
#include "wb/menu.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#pragma pool_strings on
#define WB_VEC3_REVERSED
#include "wb/nw4r_vec3.h"
extern "C" {
struct Mtx34 {
    f32 m[3][4];
    Mtx34() {}
};
void Mtx34_ctor(Mtx34 *self);
void Mtx34_dtor(Mtx34 *self, s32 flags);
typedef struct CDWhellEditView {
    void *models[8];            /* the list windows, bar, scroll bar */
    u8 unk20[0x48];
    VEC3 modelPos[10];          /* 0x68: position of the models */
    s32 row;                    /* 0xE0: 0..3 on screen */
    s32 isLoaded;
    VEC3 textPos[100];          /* 0xE8 */
    f32 textSize[100][3];       /* 0x598: x is the width of the box */
    s32 fontKind[100];          /* 0xA48 */
    s32 align[101];             /* 0xBD8: 0 left, 1 right, 2 middle */
    const char *names[99];      /* 0xD6C */
    s32 top;                    /* 0xEF8: first shown item */
    s32 itemCount;
    s32 selected;
    u8 unkEF4[0x0];
    void *buttonGuide;
    f32 openScale;              /* 0xF08 */
    s32 index;                  /* item under the cursor */
    void *newMarks[4];
    u8 isNew[1];                /* 0xF20 */
} CDWhellEditView;

extern void *g_sceneManager;
extern void *gFontMgr;
extern const VEC3 lbl_802A7D70; /* where the NEW mark sits on a row */

s32 sprintf(char *buffer, const char *format, ...);
void Mtx34_SetTrans(Mtx34 *self, const VEC3 *pos);
void Mtx34_Scale(Mtx34 *self, const VEC3 &scale);
void Model_DrawMtx(void *self, void *layer, Mtx34 *mtx, const VEC3 *scale);
void FontMgr_PrintRight(void *self, s32 wrap, u32 color, f32 x, f32 y, f32 width, s32 fontKind, const char *text);
f32 FontMgr_PrintAligned(void *self, s32 wrap, u32 color, f32 left, f32 y, f32 right, f32 width, s32 fontKind, const char *text);
f32 FontMgr_Print(void *self, s32 wrap, u32 color, f32 x, f32 y, f32 width, s32 fontKind, const char *text);
void CNewMark_SetPos(void *self, const VEC3 *pos);
void CNewMark_Draw(void *self);
void CButtonGuide_Draw(void *self);


extern const char lbl_8025E0C8[]; /* strings of the view: file names, "%d/%d" */

/* Draws the Duel Runner design list: the models, the number of entries, the four visible names with their NEW
 * marks, and the button help. */
void CDWhellEditView_Draw(CDWhellEditView *self, void *layer) {
    s32 i;

    if (self->isLoaded) {
        for (i = 0; i < 8; i++) {
            Mtx34 mtx;

            Mtx34_ctor(&mtx);
            /* model 5 marks the cursor, so it is drawn at the row of the cursor */
            if (i == 5) {
                Mtx34_SetTrans(&mtx, &self->modelPos[self->row]);
                Mtx34_Scale(&mtx, VEC3(self->openScale, 1.0f, 1.0f));
                /* model 7 is never drawn */
                if (i != 7) {
                    Model_DrawMtx(self->models[i], layer, &mtx, NULL);
                }
            } else {
                Mtx34_SetTrans(&mtx, &self->modelPos[i]);
                Mtx34_Scale(&mtx, VEC3(self->openScale, 1.0f, 1.0f));
                if (i != 7) {
                    Model_DrawMtx(self->models[i], layer, &mtx, NULL);
                }
            }
            Mtx34_dtor(&mtx, -1);
        }
    }

    /* number of entries in the list, and 45 */
    char text[0x40];
    sprintf(text, lbl_8025E0C8 + 0x1A, self->itemCount, 45);
    FontMgr_PrintRight(gFontMgr, 0, 0xFFFFFFFF, self->textPos[6].x, self->textPos[6].z, self->textSize[6][0],
                       self->fontKind[6], text);
    for (i = 0; i < 4; i++) {
        s32 item = self->top + i;

        if (item >= self->itemCount) {
            /* the list goes round */
            item %= self->itemCount;
        }
        /* alignment of the name: 2 centre, 1 right, else left */
        if (self->align[i] == 2) {
            f32 left = self->textPos[i].x - self->textSize[i][0] / 2.0f;

            FontMgr_PrintAligned(gFontMgr, 0, 0xFFFFFFFF, left, self->textPos[i].z, left + self->textSize[i][0],
                                 self->textSize[i][0], self->fontKind[i], self->names[item]);
        } else if (self->align[i] == 1) {
            FontMgr_PrintRight(gFontMgr, 0, 0xFFFFFFFF, self->textPos[i].x, self->textPos[i].z, self->textSize[i][0],
                               self->fontKind[i], self->names[item]);
        } else {
            FontMgr_Print(gFontMgr, 0, 0xFFFFFFFF, self->textPos[i].x, self->textPos[i].z, self->textSize[i][0],
                          self->fontKind[i], self->names[item]);
        }
        /* NEW mark a little left of the row */
        if (self->isNew[item]) {
            VEC3 pos = self->modelPos[i];

            pos += lbl_802A7D70;
            CNewMark_SetPos(self->newMarks[i], &pos);
            CNewMark_Draw(self->newMarks[i]);
        }
    }
    CButtonGuide_Draw(self->buttonGuide);
}
}
#pragma cplusplus reset
