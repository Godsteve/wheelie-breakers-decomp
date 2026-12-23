/* game/menu/story_unlock_task__80119320.c: CUnLockView_Draw. Belongs to game/menu/story_unlock_task.c, kept apart because its declarations differ from its neighbours'. */
/* 80119320 size 0x150 proven: window, centred text, button */
#include "wb/menu.h"

typedef struct Mtx34 { f32 m[3][4]; } Mtx34;
void Mtx34_ctor(Mtx34 *mtx);
void Mtx34_SetTrans(Mtx34 *mtx, const void *trans);
void Mtx34_Scale(Mtx34 *mtx, const void *scale);
void dtor_8001DA74(Mtx34 *mtx, s32 mode);
void Model_DrawMtx(void *model, void *layer, Mtx34 *mtx, void *flag);
extern void *g_sceneManager;
extern void *gFontMgr;
f32 FontMgr_AddText(void *manager, s32 wrap, u32 color, f32 x, f32 y, f32 z, f32 width, s32 fontKind, const char *text);
f32 FontMgr_PrintAlignedZ(void *manager, s32 wrap, u32 color, f32 left, f32 y, f32 z, f32 right, f32 width, s32 fontKind, const char *text);

typedef struct CUnLockView {
    void *models[2];
    void *anims[3];
    Vec3f modelPos[2];          /* 0x14 */
    u8 unk2C[4];
    s32 visible;                /* 0x30 */
    Vec3f textPos;
    Vec3f textSize;
    s32 fontSize;               /* 0x4C */
    s32 textAlign;
    const char *message;
    u8 unk58[0x10];
    CButtonGuide *guide;        /* 0x68 */
    f32 widthScale;
} CUnLockView;

/* Draws the unlock message window, its text and the button help. */
void CUnLockView_Draw(CUnLockView *self, void *layer) {
    s32 i;

    if (self->visible) {
        for (i = 0; i < 2; i++) {
            Mtx34 mtx;
            Mtx34_ctor(&mtx);
            Mtx34_SetTrans(&mtx, &self->modelPos[i]);
            /* only the second model is made narrower for widescreen */
            if (i != 0) {
                Vec3f scale;
                scale.x = self->widthScale;
                scale.y = 1.0f;
                scale.z = 1.0f;
                Mtx34_Scale(&mtx, &scale);
            }
            /* the second model is not drawn at all */
            if (i != 1) {
                Model_DrawMtx(self->models[i], layer, &mtx, 0);
            }
            dtor_8001DA74(&mtx, -1);
        }
    }
    /* alignment of the text: 0 left, 2 centre */
    if (self->textAlign == 0) {
        FontMgr_AddText(gFontMgr, 1, -1, self->textPos.x, self->textPos.z, self->textPos.y, self->textSize.x, self->fontSize, self->message);
    } else if (self->textAlign == 2) {
        f32 left = self->textPos.x - self->textSize.x / 2.0f;
        FontMgr_PrintAlignedZ(gFontMgr, 1, -1, left, self->textPos.z, self->textPos.y, left + self->textSize.x, self->textSize.x, self->fontSize, self->message);
    }
    CButtonGuide_Draw(self->guide);
}
