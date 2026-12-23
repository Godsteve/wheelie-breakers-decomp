/* game/menu/save_wii_remote_save_part3.c  0x800E1290-0x800E1420. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

void CButtonGuide_Draw(CButtonGuide *self);
void CWiiRemoteSaveView_DrawButtons(void *arg0, u8 arg1);

/* 800E1290 size 0x178 proven: draws 6 parts */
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

typedef struct RemoteSaveModel {
    /* 0x0 */ void *model;
    /* 0x4 */ Vec3f *pos;
    /* 0x8 */ void **anims;
    /* 0xC */ s32 animCount;
} RemoteSaveModel;

typedef struct RemoteSaveView {
    /* 0x00 */ u8 unk0[8];
    /* 0x08 */ RemoteSaveModel models[6];
    /* 0x68 */ u8 unk68[0x45];
    /* 0xAD */ u8 cursorVisible;
    /* 0xAE */ u8 progressVisible;
    /* 0xAF */ u8 unkAF;
    /* 0xB0 */ Vec3f progressPos;
    /* 0xBC */ u8 unkBC[0xC];
    /* 0xC8 */ Vec3f scale;
} RemoteSaveView;

void SceneLayer_GetViewport(void *layer, s32 *x, s32 *y, s32 *width, s32 *height);

/* Draws the models of the "write to Wii Remote" view: the four Remotes, and the progress picture and cursor
 * when they are switched on. */
void CWiiRemoteSaveView_Draw(RemoteSaveView *self) {
    s32 x, y, width, height;
    RemoteSaveModel *part;
    s32 centerX;
    void *layer;
    s32 i;
    Mtx34 mtx;
    Vec3f pos;
    Vec3f *modelPos;

    SceneLayer_GetViewport(SceneManager_GetLayer(g_sceneManager, 0x12), &x, &y, &width, &height);
    /* on a wide screen the distance from the middle is squeezed */
    centerX = (x + width) / 2;
    layer = SceneManager_GetLayer(g_sceneManager, 0x12);
    Mtx34_ctor(&mtx);
    part = self->models;
    for (i = 0; i < 6; i++, part++) {
        /* part 5 = cursor */
        if (i == 5 && !self->cursorVisible) {
            continue;
        }
        /* part 4 = progress picture; its place comes from the message window */
        if (i == 4) {
            if (!self->progressVisible) {
                continue;
            }
            modelPos = &self->progressPos;
        } else {
            modelPos = part->pos;
        }
        if (modelPos != NULL) {
            memcpy(&pos, modelPos, sizeof(Vec3f));
            if (g_graphics->widescreen) {
                pos.x = self->scale.x * (pos.x - centerX) + centerX;
            }
            Mtx34_SetTrans(&mtx, &pos);
            Mtx34_Scale(&mtx, &self->scale);
            Model_DrawMtx(part->model, layer, &mtx, NULL);
        }
    }
    Mtx34_dtor(&mtx, -1);
}

/* 800E1408 size 0x18 tested: Btn_Draw with mode a1 | live: off: the button help line Select/OK/Back disappears */
void CWiiRemoteSaveView_DrawButtons(void *arg0, u8 arg1) {
    if (arg1 < 2U) {
        M2C_FIELD(arg0, CButtonGuide **, 0xC4)->modelIndex = arg1;
    }
    CButtonGuide_Draw(M2C_FIELD(arg0, CButtonGuide **, 0xC4));
}
