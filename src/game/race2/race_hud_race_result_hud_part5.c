/* game/race2/race_hud_race_result_hud_part5.c  0x800900F4-0x80090250. File name and borders are suggestions; see docs/regions/race2.md. */
#include "wb/race2.h"


/* 800900F4 size 0x15C proven: buttons and help text */
typedef struct Mtx34 { f32 m[3][4]; } Mtx34;
extern void *g_padManager;
typedef struct RaceResultMenuView {
    u8 unk0[0x81C];
    Vec3f buttonPos[4]; /* 0x81C */
    Vec3f scale; /* 0x84C */
    void *text858[3]; /* 0x858 */
    void *racerNames[8]; /* 0x864 */
    u8 unk884[0x20];
    void *helpText[4]; /* 0x8A4 */
    void *buttonText[4]; /* 0x8B4 */
} RaceResultMenuView;
void Mtx34_ctor(Mtx34 *mtx);
void Mtx34_SetTrans(Mtx34 *mtx, Vec3f *trans);
void Mtx34_Scale(Mtx34 *mtx, Vec3f *scale);
void Mtx34_dtor(Mtx34 *mtx, s32 flags);
void Model_DrawMtx(void *model, void *layer, Mtx34 *mtx, void *scaleVec);
s32 Pad_HasClassic(void *self, s32 pad);
void *CTextPaneSet_GetPane(void *self, u32 index);
f32 CTextPane_DrawText(void *self, const char *text, s32 wrap, u32 color);

/* Draws the button page of the result screen: button help, help line for the selected button, and all buttons
 * with their texts. */
void RaceResultHud_DrawMenu(RaceResultHud *self, void *layer) {
    if (self->menuOpen != 0) {
        Mtx34 mtx;
        s32 i;

        Mtx34_ctor(&mtx);
        Mtx34_SetTrans(&mtx, &self->pos804);
        Mtx34_Scale(&mtx, &self->scale);
        /* Different help picture when a Classic Controller is connected. */
        if (Pad_HasClassic(g_padManager, 0) == 0) {
            Model_DrawMtx(self->modelAC, layer, &mtx, 0);
        } else {
            Model_DrawMtx(self->modelB0, layer, &mtx, 0);
        }
        Mtx34_SetTrans(&mtx, &self->pos810);
        Model_DrawMtx(self->modelB4, layer, &mtx, 0);
        CTextPane_DrawText(CTextPaneSet_GetPane(self->layout9A0, 0), self->helpText[self->cursor], 0, -1);
        for (i = 0; i < self->buttonCount; i++) {
            Mtx34_SetTrans(&mtx, &((RaceResultMenuView *) self)->buttonPos[i]);
            Mtx34_Scale(&mtx, &self->scale);
            Model_DrawMtx(self->buttonModel[i], layer, &mtx, 0);
            CTextPane_DrawText(CTextPaneSet_GetPane(self->buttonLayout[i], 0), self->buttonText[i], 0, -1);
        }
        Mtx34_dtor(&mtx, -1);
    }
}
