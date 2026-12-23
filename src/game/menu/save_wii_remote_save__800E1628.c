/* game/menu/save_wii_remote_save__800E1628.c: CWiiRemoteSaveView_DrawPlayerNumber. Belongs to game/menu/save_wii_remote_save.c, kept apart because its declarations differ from its neighbours'. */
/* 800E1628 size 0x19C tested: number model per slot at pane position | live: off: the player indicators (four lights) under the remotes disappear */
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

typedef struct GraphicsSystem {
    /* 0x00 */ u8 unk0[0x18];
    /* 0x18 */ u8 widescreen;
} GraphicsSystem;

/* a model with the text pane that gives its place and its animations */
typedef struct ViewPart {
    /* 0x0 */ void *model;
    /* 0x4 */ VEC3 *pos;
    /* 0x8 */ void **anims;
    /* 0xC */ s32 animCount;
} ViewPart; /* size 0x10 */

typedef struct RemoteSaveView {
    /* 0x00 */ u8 unk0[8];
    /* 0x08 */ ViewPart parts[6]; /* four slots, progress, cursor */
    /* 0x68 */ ViewPart numbers[4]; /* one per slot */
    /* 0xA8 */ CTextPaneSet *panes;
    /* 0xAC */ u8 unkAC;
    /* 0xAD */ u8 cursorVisible;
    /* 0xAE */ u8 progressVisible;
    /* 0xAF */ u8 unkAF;
    /* 0xB0 */ VEC3 progressPos;
    /* 0xBC */ u8 unkBC[8];
    /* 0xC4 */ CButtonGuide *buttonGuide;
    /* 0xC8 */ VEC3 scale;
    /* 0xD4 */ void *res;
} RemoteSaveView;

extern "C" {
extern GraphicsSystem *g_graphics;
extern void *g_sceneManager;
extern const VEC3 lbl_802A6CD0; /* offset of the number from the pane of its slot */

void *SceneManager_GetLayer(void *self, s32 layer);
void SceneLayer_GetViewport(void *layer, s32 *x, s32 *y, s32 *width, s32 *height);
void *Mtx34_ctor(Mtx34 *self);
void Mtx34_dtor(Mtx34 *self, s32 flag);
void Mtx34_SetTrans(Mtx34 *mtx, const VEC3 *trans);
void Mtx34_Scale(Mtx34 *mtx, const VEC3 *scale);
void Model_DrawMtx(void *model, void *layer, Mtx34 *mtx, void *color);
void Model_SetAnim(void *model, void *anmObj);
void Anm_SetFrame(void *anim, f32 frame);
void *Anm_GetObj(void *anim);

/* frame 4 of the number animation shows an empty slot */
void CWiiRemoteSaveView_DrawPlayerNumber(RemoteSaveView *self, u8 slot, u8 number, s32 connected) {
    ViewPart *part = &self->numbers[slot];
    void *anim = part->anims[0];
    void *layer;
    s32 x, y, width, height;
    s32 centerX;

    if (!connected) {
        number = 4;
    }
    Anm_SetFrame(anim, number);
    Model_SetAnim(part->model, Anm_GetObj(anim));
    layer = SceneManager_GetLayer(g_sceneManager, 0x12);
    SceneLayer_GetViewport(layer, &x, &y, &width, &height);
    centerX = (x + width) / 2;
    VEC3 pos = *(VEC3 *)&self->panes[slot + 1].pos;

    pos += lbl_802A6CD0;
    if (g_graphics->widescreen) {
        pos.x = self->scale.x * (pos.x - centerX) + centerX;
    }
    Mtx34 mtx;

    Mtx34_ctor(&mtx);
    Mtx34_SetTrans(&mtx, &pos);
    Mtx34_Scale(&mtx, &self->scale);
    Model_DrawMtx(part->model, layer, &mtx, NULL);
    Mtx34_dtor(&mtx, -1);
}
}
#pragma cplusplus reset
