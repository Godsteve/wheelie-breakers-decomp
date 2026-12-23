/* game/race2/menu_main_menu_task__8008B304.c: MainMenuDisp_Draw. Belongs to game/race2/menu_main_menu_task.c, kept apart because its declarations differ from its neighbours'. */
/* 8008B304 size 0x1B0 proven: draws buttons */
#include "wb/race2.h"

#pragma use_lmw_stmw off
/* 0x2B4 bytes seen; six lines of text, five of them have a button */
typedef struct MainMenuDisp {
    void *buttonModel[5]; /* 0x0 */
    void *model14[5]; /* 0x14 */
    Anm *buttonAnm[5 * 6]; /* 0x28 six per button */
    void *modelA0[2]; /* 0xA0 */
    void *modelA8[2]; /* 0xA8 */
    void *cursorModel[6]; /* 0xB0 */
    void *modelC8[6]; /* 0xC8 */
    Anm *anmE0[12]; /* 0xE0 */
    void *res; /* 0x110 */
    Vec3f buttonPos[5]; /* 0x114 */
    Vec3f pos150[2]; /* 0x150 */
    Vec3f cursorPos[6]; /* 0x168 */
    u8 unk1B0[8]; /* 0x1B0 */
    s32 buttonState[5]; /* 0x1B8 */
    s32 cursor; /* 0x1CC */
    s32 visible; /* 0x1D0 */
    Vec3f textPos[6]; /* 0x1D4 */
    Vec3f textSize[6]; /* 0x21C */
    u32 textColor[6]; /* 0x264 */
    s32 textAlign[6]; /* 0x27C 0 left, 2 centre */
    const char *text[6]; /* 0x294 */
    void *buttonGuide; /* 0x2AC */
    f32 scaleX; /* 0x2B0 */
} MainMenuDisp;
typedef struct Mtx34 { f32 m[3][4]; } Mtx34;
void Mtx34_ctor(Mtx34 *mtx);
void Mtx34_SetTrans(Mtx34 *mtx, Vec3f *trans);
void dtor_8001DA74(Mtx34 *mtx, s32 flags);
void Model_DrawMtx(void *model, void *layer, Mtx34 *mtx, void *scaleVec);
void Mtx34_Scale(Mtx34 *mtx, Vec3f *scale);
extern void *gFontMgr;
f32 FontMgr_Print(void *self, s32 wrap, f32 x, f32 y, f32 width, u32 color, s32 fontKind, const char *text);
f32 FontMgr_PrintAligned(void *self, s32 wrap, f32 left, f32 y, f32 right, f32 width, u32 color, s32 fontKind, const char *text);
void CButtonGuide_Draw(void *self);

/* Draws the main menu: the 5 buttons, their texts, the picture that belongs to the selected button, and the
 * button help. */
void MainMenuDisp_Draw(MainMenuDisp *self, void *layer) {
    Mtx34 mtx;
    s32 i;

    Mtx34_ctor(&mtx);
    if (self->visible != 0) {
        for (i = 0; i < 5; i++) {
            Vec3f scale;
            Mtx34_SetTrans(&mtx, &self->buttonPos[i]);
            scale.x = self->scaleX;
            scale.y = 1.0f;
            scale.z = 1.0f;
            Mtx34_Scale(&mtx, &scale);
            Model_DrawMtx(self->buttonModel[i], layer, &mtx, 0);
        }
        for (i = 0; i < 5; i++) {
            /* Alignment 0 = left, 2 = centred around the text position. */
            if (self->textAlign[i] == 0) {
                FontMgr_Print(gFontMgr, 1, self->textPos[i].x, self->textPos[i].z, self->textSize[i].x, -1, self->textColor[i], self->text[i]);
            } else if (self->textAlign[i] == 2) {
                f32 width = self->textSize[i].x;
                f32 left = self->textPos[i].x - self->textSize[i].x / 2.0f;

                FontMgr_PrintAligned(gFontMgr, 0, left, self->textPos[i].z, left + self->textSize[i].x, self->textSize[i].x, -1, self->textColor[i], self->text[i]);
            }
        }
        {
            Vec3f scale;
            /* Only the picture of the selected button is shown. */
            Mtx34_SetTrans(&mtx, &self->cursorPos[self->cursor]);
            scale.x = self->scaleX;
            scale.y = 1.0f;
            scale.z = 1.0f;
            Mtx34_Scale(&mtx, &scale);
            Model_DrawMtx(self->cursorModel[self->cursor], layer, &mtx, 0);
        }
        CButtonGuide_Draw(self->buttonGuide);
    }
    dtor_8001DA74(&mtx, -1);
}
