/* game/menu/race_race_hud_cutin_part3.c  0x80121964-0x80121B4C. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

s32 Anm_GetObj(s32);
M2C_UNK Anm_Restart(s32);
M2C_UNK Model_SetAnim(s32, s32);
void RaceCutinHud_PlayMc(void *arg0, s32 arg1);

/* 80121964 size 0x10C proven: mc model and character models */
typedef struct Mtx34 { f32 m[3][4]; } Mtx34;
void *SceneManager_GetLayer(void *self, s32 index);
void Mtx34_ctor(Mtx34 *mtx);
void Mtx34_SetTrans(Mtx34 *mtx, const void *trans);
void Mtx34_Scale(Mtx34 *mtx, const void *scale);
void Mtx34_dtor(Mtx34 *mtx, s32 mode);
void Model_DrawMtx(void *model, void *layer, Mtx34 *mtx, void *flag);
extern void *g_sceneManager;

typedef struct RaceCutinHud {
    u8 unk0[0x10];
    void *mcModel;
    u8 unk14[0x10];
    void *characterModels[2];     /* 0x24 */
    u8 unk2C[0x3C];
    s32 loaded;                   /* 0x68 */
    s32 mcState;
    s32 characterState[2];        /* 0x70 */
    Vec3f mcPos;
    Vec3f characterPos;
    Vec3f scale;
} RaceCutinHud;

/* Draws the announcer and the character pictures that are visible now (state not 0). */
void RaceCutinHud_Draw(RaceCutinHud *self) {
    void *layer;
    s32 i;

    if (self->loaded) {
        layer = SceneManager_GetLayer(g_sceneManager, 18);
        if (self->mcState != 0) {
            Mtx34 mtx;
            Mtx34_ctor(&mtx);
            Mtx34_SetTrans(&mtx, &self->mcPos);
            Mtx34_Scale(&mtx, &self->scale);
            Model_DrawMtx(self->mcModel, layer, &mtx, 0);
            Mtx34_dtor(&mtx, -1);
        }
        for (i = 0; i < 2; i++) {
            if (self->characterState[i] != 0) {
                Mtx34 mtx;
                Mtx34_ctor(&mtx);
                Mtx34_SetTrans(&mtx, &self->characterPos);
                Mtx34_Scale(&mtx, &self->scale);
                Model_DrawMtx(self->characterModels[i], layer, &mtx, 0);
                Mtx34_dtor(&mtx, -1);
            }
        }
    }
}

/* 80121A70 size 0xDC proven: 1 in, 2 out */
void RaceCutinHud_PlayMc(void *arg0, s32 arg1) {
    if ((s32) M2C_FIELD(arg0, s32 *, 0x10) != 0) {
        switch (arg1) {                             /* irregular */
        case 1:
            M2C_FIELD(arg0, s32 *, 0x6C) = 1;
            Anm_Restart(M2C_FIELD(arg0, s32 *, 0x2C));
            Model_SetAnim(M2C_FIELD(arg0, s32 *, 0x10), Anm_GetObj(M2C_FIELD(arg0, s32 *, 0x2C)));
            Anm_Restart(M2C_FIELD(arg0, s32 *, 0x30));
            Model_SetAnim(M2C_FIELD(arg0, s32 *, 0x10), Anm_GetObj(M2C_FIELD(arg0, s32 *, 0x30)));
            return;
        case 2:
            M2C_FIELD(arg0, s32 *, 0x6C) = 2;
            Anm_Restart(M2C_FIELD(arg0, s32 *, 0x34));
            Model_SetAnim(M2C_FIELD(arg0, s32 *, 0x10), Anm_GetObj(M2C_FIELD(arg0, s32 *, 0x34)));
            Anm_Restart(M2C_FIELD(arg0, s32 *, 0x38));
            Model_SetAnim(M2C_FIELD(arg0, s32 *, 0x10), Anm_GetObj(M2C_FIELD(arg0, s32 *, 0x38)));
            return;
        default:
            M2C_FIELD(arg0, s32 *, 0x6C) = 0;
            break;
        }
    }
}
