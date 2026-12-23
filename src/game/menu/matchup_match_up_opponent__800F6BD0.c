/* game/menu/matchup_match_up_opponent__800F6BD0.c: CMatchUpOpponentSelect_Draw. Belongs to game/menu/matchup_match_up_opponent.c, kept apart because its declarations differ from its neighbours'. */
/* 800F6BD0 size 0x384 proven: cells, names, NEW mark, preview */
#include "wb/menu.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#pragma use_lmw_stmw off
#define WB_VEC3_REVERSED
#include "wb/nw4r_vec3.h"

typedef struct Mtx34 {
    f32 m[3][4];
} Mtx34;

typedef struct OpponentSelect {
    /* 0x000 */ u8 unk0[8];
    /* 0x008 */ CTextPaneSet *paneSets;
    /* 0x00C */ u8 unkC[4];
    /* 0x010 */ const char *names[15];
    /* 0x04C */ const char *lockedName;
    /* 0x050 */ u8 unk50[8];
    /* 0x058 */ const char *startText;
    /* 0x05C */ const char *remainText;
    /* 0x060 */ u8 unk60[0x30];
    /* 0x090 */ void *models[17];
    /* 0x0D4 */ void *posModels[17];
    /* 0x118 */ void *lockedModels[15];
    /* 0x154 */ void *lockedAnms[15];
    /* 0x190 */ void *anms[62];
    /* 0x288 */ VEC3 modelPos[17];
    /* 0x354 */ u8 unk354[0x148];
    /* 0x49C */ s32 opponentCount;
    /* 0x4A0 */ s32 selectedCount;
    /* 0x4A4 */ u8 unk4A4[8];
    /* 0x4AC */ s32 isOpen[15];
    /* 0x4E8 */ void *ridePreview;
    /* 0x4EC */ CButtonGuide *buttonGuide;
    /* 0x4F0 */ u8 unk4F0[4];
    /* 0x4F4 */ f32 widthScale;
    /* 0x4F8 */ u8 isPreviewVisible;
    /* 0x4F9 */ u8 unk4F9[7];
    /* 0x500 */ VEC3 newMarkOffset;
    /* 0x50C */ void *newMarks[15];
    /* 0x548 */ u8 isNew[15];
    /* 0x557 */ u8 canStart; /* the last button can be used once an opponent is chosen */
} OpponentSelect;

typedef struct OpponentPaneNames {
    const char *names[15];
} OpponentPaneNames;

typedef struct InfoPaneNames {
    const char *remain;
    const char *start;
} InfoPaneNames;

extern "C" {
extern void *g_sceneManager;
extern void *gMenuData;
extern const OpponentPaneNames lbl_80259B7C; /* "font_18_L_a_0" ... */
extern const InfoPaneNames lbl_803B4C10;     /* "font_18_L_b", "font_18_C_a" */
extern const char lbl_80259BD0[];            /* pooled strings, "%s %d" at 0x37 */

void MenuData_Draw(void *self);
void *SceneManager_GetLayer(void *self, s32 layer);
void *memset(void *dst, s32 value, u32 size);
int sprintf(char *buffer, const char *format, ...);
void *Mtx34_ctor(Mtx34 *self);
void Mtx34_dtor(Mtx34 *self, s32 flag);
void Mtx34_SetTrans(Mtx34 *mtx, const VEC3 *trans);
void Mtx34_Scale(Mtx34 *mtx, const VEC3 &scale);
void Model_DrawMtx(void *model, void *layer, Mtx34 *mtx, void *color);
CTextPane *CTextPaneSet_FindPane(CTextPaneSet *self, const char *name);
f32 CTextPane_DrawText(CTextPane *self, const char *text, s32 wrap, u32 color);
void CNewMark_SetPos(void *self, const VEC3 *pos);
void CNewMark_Draw(void *self);
void CRidePreview_Draw(void *self);
void CButtonGuide_Draw(CButtonGuide *self);

/* Draws the opponent select screen: frame, character buttons with NEW marks, names, start button with the
 * number of opponents still to choose, the 3D preview and the button help. */
void CMatchUpOpponentSelect_Draw(OpponentSelect *self) {
    void *layer;
    Mtx34 mtx;

    MenuData_Draw(gMenuData);
    layer = SceneManager_GetLayer(g_sceneManager, 0x12);
    Mtx34_ctor(&mtx);
    for (s32 i = 0; i < 17; i++) {
        Mtx34_SetTrans(&mtx, &self->modelPos[i]);
        Mtx34_Scale(&mtx, VEC3(self->widthScale, 1.0f, 1.0f));
        /* characters: button and NEW mark when unlocked, otherwise the locked picture */
        if (i <= 14) {
            if (self->isOpen[i]) {
                Model_DrawMtx(self->models[i], layer, &mtx, NULL);
                if (self->isNew[i]) {
                    VEC3 pos = self->modelPos[i];

                    pos += self->newMarkOffset;
                    CNewMark_SetPos(self->newMarks[i], &pos);
                    CNewMark_Draw(self->newMarks[i]);
                }
            } else {
                Model_DrawMtx(self->lockedModels[i], layer, &mtx, NULL);
            }
        /* start button; number 16 is skipped because the button help is drawn at the end */
        } else if (i == 15) {
            Model_DrawMtx(self->models[i], layer, &mtx, NULL);
        } else if (i != 16) {
            Model_DrawMtx(self->models[i], layer, &mtx, NULL);
        }
    }
    OpponentPaneNames paneNames = lbl_80259B7C;

    /* names, or one common text for locked characters */
    for (s32 i = 1, j = 0; i < 16; i++, j++) {
        if (self->isOpen[j]) {
            CTextPane_DrawText(CTextPaneSet_FindPane(&self->paneSets[j], paneNames.names[j]), self->names[j], 0, -1);
        } else {
            CTextPane_DrawText(CTextPaneSet_FindPane(&self->paneSets[j], paneNames.names[j]), self->lockedName, 0, -1);
        }
    }
    InfoPaneNames infoNames = lbl_803B4C10;
    /* how many opponents can still be chosen */
    s32 remaining = self->opponentCount - self->selectedCount;
    char text[0x20];

    memset(text, 0, sizeof(text));
    sprintf(text, lbl_80259BD0 + 0x37, self->remainText, remaining);
    if (self->canStart) {
        /* start label is dark grey while nothing is chosen */
        u32 color = self->selectedCount != 0 ? -1 : 0x323232FF;
        CTextPane_DrawText(CTextPaneSet_FindPane(&self->paneSets[15], infoNames.start), self->startText, 0, color);
    } else {
        CTextPane_DrawText(CTextPaneSet_FindPane(&self->paneSets[15], infoNames.start), self->startText, 0, -1);
    }
    CTextPane_DrawText(CTextPaneSet_FindPane(&self->paneSets[15], infoNames.remain), text, 0, -1);
    /* 3D preview of the character at the cursor */
    if (self->isPreviewVisible) {
        CRidePreview_Draw(self->ridePreview);
    }
    CButtonGuide_Draw(self->buttonGuide);
    Mtx34_dtor(&mtx, -1);
}
}
#pragma cplusplus reset
