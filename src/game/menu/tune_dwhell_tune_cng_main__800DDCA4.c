/* game/menu/tune_dwhell_tune_cng_main__800DDCA4.c: CDwhellTuneCngView_Draw. Belongs to game/menu/tune_dwhell_tune_cng_main.c, kept apart because its declarations differ from its neighbours'. */
/* 800DDCA4 size 0x1D4 proven: draws model sets, name */
#include "wb/menu.h"

typedef struct Mtx34 {
    f32 m[3][4];
} Mtx34;

typedef struct GraphicsSystem {
    /* 0x00 */ u8 unk0[0x18];
    /* 0x18 */ u8 widescreen;
} GraphicsSystem;

extern GraphicsSystem *g_graphics;
extern void *g_sceneManager;

void *memcpy(void *dst, const void *src, u32 size);
void *SceneManager_GetLayer(void *sceneManager, s32 layer);
void Mtx34_ctor(Mtx34 *mtx);
void Mtx34_dtor(Mtx34 *mtx, s32 flag);
void Mtx34_SetTrans(Mtx34 *mtx, Vec3f *trans);
void Mtx34_Scale(Mtx34 *mtx, Vec3f *scale);
void Model_DrawMtx(void *model, void *layer, Mtx34 *mtx, void *color);
typedef struct Anm {
    /* 0x00 */ u8 unk0[0x20];
    /* 0x20 */ s32 length;
} Anm;

void Anm_Restart(Anm *self);
void *Anm_GetObj(Anm *self);
void Anm_SetFrame(Anm *self, f32 frame);
void Anm_dtor(Anm *self, s32 flag);
void Model_SetAnim(void *model, void *anmObj);
void Model_dtor(void *self, s32 flag);
typedef struct CngViewPart {
    /* 0x0 */ void *model;
    /* 0x4 */ Vec3f *pos;
    /* 0x8 */ Anm **anims;
    /* 0xC */ s32 animCount;
} CngViewPart; /* size 0x10 */

typedef struct DwhellTuneCngView {
    /* 0x00 */ void *menuData;
    /* 0x04 */ void *unk4;
    /* 0x08 */ void *frameModel;
    /* 0x0C */ Vec3f *framePos;
    /* 0x10 */ CngViewPart parts[4]; /* arrows, then one gauge per parameter */
    /* 0x50 */ CTextPaneSet *panes;
    /* 0x54 */ const char *paramNames[3];
    /* 0x60 */ u8 unk60[8];
    /* 0x68 */ const char *bikeNames[18];
    /* 0xB0 */ const char *bikeName;
    /* 0xB4 */ u8 unkB4[0xC];
    /* 0xC0 */ Vec3f scale;
    /* 0xCC */ void *preview;
    /* 0xD0 */ void *res;
    /* 0xD4 */ CButtonGuide *buttonGuide;
} DwhellTuneCngView; /* size 0xD8 */

typedef struct BikeParam {
    /* 0x0 */ s16 speed;
    /* 0x2 */ s16 unk2;
    /* 0x4 */ s16 unk4;
    /* 0x6 */ s16 unk6;
    /* 0x8 */ s16 cardCount;
    /* 0xA */ s16 unkA;
} BikeParam;
CTextPane *CTextPaneSet_GetPane(CTextPaneSet *self, s32 index);
f32 CTextPane_DrawText(CTextPane *self, const char *text, s32 wrap, u32 color);
void CRidePreview_Update(void *self);
void CRidePreview_Draw(void *self);
void CButtonGuide_Draw(CButtonGuide *self);

/* Draws the "change Duel Runner" view: frame, arrows, value bars, names of the values, the 3D preview, the name
 * of the runner and the button guide. */
void CDwhellTuneCngView_Draw(DwhellTuneCngView *self) {
    void *layer;
    s32 i;
    s32 i8;
    s32 i3;
    Mtx34 mtx;
    CngViewPart *part;
    layer = SceneManager_GetLayer(g_sceneManager, 0x12);

    Mtx34_ctor(&mtx);
    for (i = 0; i < 1; i++) {
        /* frame; on a wide screen the distance from the middle (x = 320) is squeezed */
        if (self->framePos != NULL) {
            Vec3f pos;

            memcpy(&pos, self->framePos, sizeof(Vec3f));
            if (g_graphics->widescreen) {
                pos.x = (pos.x - 320.0f) * self->scale.x + 320.0f;
            }
            Mtx34_SetTrans(&mtx, &pos);
            Mtx34_Scale(&mtx, &self->scale);
            Model_DrawMtx(self->frameModel, layer, &mtx, NULL);
        }
    }
    /* arrows and three value bars */
    for (i8 = 0; i8 < 4; i8++) {
        part = &self->parts[i8];
        if (part->pos != NULL) {
            Vec3f pos;

            memcpy(&pos, part->pos, sizeof(Vec3f));
            if (g_graphics->widescreen) {
                pos.x = (pos.x - 320.0f) * self->scale.x + 320.0f;
            }
            Mtx34_SetTrans(&mtx, &pos);
            Mtx34_Scale(&mtx, &self->scale);
            Model_DrawMtx(part->model, layer, &mtx, NULL);
        }
    }
    /* names of the three values */
    for (i3 = 0; i3 < 3; i3++) {
        CTextPane_DrawText(CTextPaneSet_GetPane(&self->panes[2], i3), self->paramNames[i3], 0, -1);
    }
    /* 3D preview, then the name of the runner */
    CRidePreview_Update(self->preview);
    CRidePreview_Draw(self->preview);
    CTextPane_DrawText(CTextPaneSet_GetPane(&self->panes[1], 0), self->bikeName, 0, -1);
    CButtonGuide_Draw(self->buttonGuide);
    Mtx34_dtor(&mtx, -1);
}
