/* game/menu/option_option_summon_camera_view__801236E8.c: OptionSummonCameraView_Draw. Belongs to game/menu/option_option_summon_camera_view.c, kept apart because its declarations differ from its neighbours'. */
/* 801236E8 size 0x1A4 proven: choices and texts */
#include "wb/menu.h"

s32 Pad_HasClassic(s32 arg0, s32 arg1);
typedef struct Mtx34 { f32 m[3][4]; } Mtx34;
void Mtx34_ctor(Mtx34 *mtx);
void Mtx34_SetTrans(Mtx34 *mtx, const void *trans);
void Mtx34_Scale(Mtx34 *mtx, const void *scale);
void Mtx34_dtor(Mtx34 *mtx, s32 mode);
void Model_DrawMtx(void *model, void *layer, Mtx34 *mtx, void *flag);
extern void *g_sceneManager;
extern void *g_padManager;
extern void *gFontMgr;
f32 FontMgr_Print(void *manager, s32 wrap, u32 color, f32 x, f32 y, f32 width, s32 fontKind, const char *text);
f32 FontMgr_PrintAligned(void *manager, s32 wrap, u32 color, f32 left, f32 y, f32 right, f32 width, s32 fontKind, const char *text);
typedef struct Anm {
    u8 unk0[0x20];
    s32 length;
} Anm;

typedef struct OptionSummonCameraView {
    void *models[10];
    Vec3f modelPos[5];          /* 0x28 */
    Anm *anims[15];             /* 0x64 */
    s32 itemState[2];           /* 0xA0 */
    s32 cursor;                 /* 0 on, 1 off */
    s32 visible;
    Vec3f textPos[5];           /* 0xB0 */
    Vec3f textSize[5];          /* 0xEC */
    s32 fontSize[5];            /* 0x128 */
    s32 textAlign[5];           /* 0x13C: 0 left, 2 centre */
    const char *texts[5];       /* 0x150: helps start at 3 */
    u8 canClose;                /* 0x164: show the button help */
    f32 widthScale;             /* 0.75 in widescreen */
} OptionSummonCameraView;

/* Draws the "Summoning Camera" option page: the first three models (one more than the
 * two items), the button help and three texts. */
void OptionSummonCameraView_Draw(OptionSummonCameraView *self, void *layer) {
    s32 i;
    s32 text;

    if (self->visible) {
        for (i = 0; i < 5; i++) {
            Mtx34 mtx;
            Vec3f scale;
            Mtx34_ctor(&mtx);
            Mtx34_SetTrans(&mtx, &self->modelPos[i]);
            scale.x = self->widthScale;
            scale.y = 1.0f;
            scale.z = 1.0f;
            Mtx34_Scale(&mtx, &scale);
            if (i < 3) {
                Model_DrawMtx(self->models[i], layer, &mtx, 0);
            /* button help: model 3, or model 4 when a Classic Controller is used */
            } else if (self->canClose) {
                s32 hasClassic = Pad_HasClassic(g_padManager, 0);
                if ((i == 3 && hasClassic == 0) || (i != 3 && hasClassic != 0)) {
                    Model_DrawMtx(self->models[i], layer, &mtx, 0);
                }
            }
            Mtx34_dtor(&mtx, -1);
        }
        for (text = 0; text < 3; text++) {
            /* alignment of the text: 0 left, 2 centre */
            if (self->textAlign[text] == 0) {
                FontMgr_Print(gFontMgr, 1, -1, self->textPos[text].x, self->textPos[text].z, self->textSize[text].x, self->fontSize[text], self->texts[text]);
            } else if (self->textAlign[text] == 2) {
                f32 left = self->textPos[text].x - self->textSize[text].x / 2.0f;
                FontMgr_PrintAligned(gFontMgr, 0, -1, left, self->textPos[text].z, left + self->textSize[text].x, self->textSize[text].x, self->fontSize[text], self->texts[text]);
            }
        }
    }
}
