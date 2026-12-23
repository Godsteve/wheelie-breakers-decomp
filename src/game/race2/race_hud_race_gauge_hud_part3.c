/* game/race2/race_hud_race_gauge_hud_part3.c  0x800876B0-0x80087A5C. File name and borders are suggestions; see docs/regions/race2.md. */
#include "wb/race2.h"

void RaceGaugeHud_SetVisible(RaceGaugeHud *self, s32 arg1);
void RaceGaugeHud_Update(void);

/* 800876B0 size 0x4 guess: empty; container Update | live: ran only where expected */
void RaceGaugeHud_Update(void) {

}

/* 800876B4 size 0x380 proven: draws counters, charge bar and speed meter */
#pragma use_lmw_stmw off
typedef struct Mtx34f {
    f32 m[3][4];
} Mtx34f;
extern void *g_sceneManager;
void *SceneManager_GetLayer(void *self, s32 layer);
void Mtx34_ctor(Mtx34f *self);
void Mtx34_SetTrans(Mtx34f *self, const Vec3f *trans);
void Mtx34_RotateXYZ(Mtx34f *self, const Vec3f *rot);
void Mtx34_Scale(Mtx34f *self, const Vec3f *scale);
void Mtx34_dtor(Mtx34f *self, s32 flags);
void Model_DrawMtx(void *model, void *layer, Mtx34f *mtx, void *scaleVec);

/* Draws the gauge display: background, counter lamps, charge bar and speed meter. Background, charge bar and
 * speed meter share one on/off flag; the other parts have their own. */
void RaceGaugeHud_Draw(RaceGaugeHud *self) {
    if (self->unk110 != 0) {
        /* 18 is the scene layer of the race display. */
        void *layer = SceneManager_GetLayer(g_sceneManager, 18);
        s32 i;

        /* Background of the gauge. */
        if (self->state114 != 0) {
            Mtx34f mtx;

            Mtx34_ctor(&mtx);
            Mtx34_SetTrans(&mtx, &self->pos160);
            Mtx34_Scale(&mtx, &self->scale);
            Model_DrawMtx(self->model3C, layer, &mtx, 0);
            Mtx34_dtor(&mtx, -1);
        }
        /* Part that shows the number of counters. */
        if (self->state118 != 0) {
            Mtx34f mtx;

            Mtx34_ctor(&mtx);
            Mtx34_SetTrans(&mtx, &self->pos16C);
            Mtx34_Scale(&mtx, &self->scale);
            Model_DrawMtx(self->model40, layer, &mtx, 0);
            Mtx34_dtor(&mtx, -1);
        }
        /* The counter lamps, each with its own place and rotation. */
        for (i = 0; i < 12; i++) {
            if (self->counterOn[i] != 0) {
                Mtx34f mtx;

                Mtx34_ctor(&mtx);
                Mtx34_SetTrans(&mtx, &self->counterPos[i]);
                Mtx34_RotateXYZ(&mtx, &self->counterRot[i]);
                Mtx34_Scale(&mtx, &self->scale);
                Model_DrawMtx(self->counterModel[i], layer, &mtx, 0);
                Mtx34_dtor(&mtx, -1);
            }
        }
        /* the charge bar, two more lamps, the flag lamp and the speed meter are drawn at the place of the gauge at fixed heights */
        if (self->state114 != 0) {
            Mtx34f mtx;
            Vec3f pos;

            Mtx34_ctor(&mtx);
            pos = self->pos160;
            pos.y = 0.25f;
            Mtx34_SetTrans(&mtx, &pos);
            Mtx34_Scale(&mtx, &self->scale);
            Model_DrawMtx(self->chargeModel, layer, &mtx, 0);
            Mtx34_dtor(&mtx, -1);
        }
        if (self->unk14C != 0) {
            Mtx34f mtx;
            Vec3f pos;

            Mtx34_ctor(&mtx);
            pos = self->pos160;
            pos.y = 0.25f;
            Mtx34_SetTrans(&mtx, &pos);
            Mtx34_Scale(&mtx, &self->scale);
            Model_DrawMtx(self->model78, layer, &mtx, 0);
            Mtx34_dtor(&mtx, -1);
        }
        if (self->flagLampOn != 0) {
            Mtx34f mtx;
            Vec3f pos;

            Mtx34_ctor(&mtx);
            pos = self->pos160;
            pos.y = 0.1f;
            Mtx34_SetTrans(&mtx, &pos);
            Mtx34_Scale(&mtx, &self->scale);
            Model_DrawMtx(self->flagLampModel, layer, &mtx, 0);
            Mtx34_dtor(&mtx, -1);
        }
        if (self->unk154 != 0) {
            Mtx34f mtx;
            Vec3f pos;

            Mtx34_ctor(&mtx);
            pos = self->pos160;
            pos.y = 0.26f;
            Mtx34_SetTrans(&mtx, &pos);
            Mtx34_Scale(&mtx, &self->scale);
            Model_DrawMtx(self->model80, layer, &mtx, 0);
            Mtx34_dtor(&mtx, -1);
        }
        if (self->state114 != 0) {
            Mtx34f mtx;
            Vec3f pos;

            Mtx34_ctor(&mtx);
            pos = self->pos160;
            pos.y = 0.1f;
            Mtx34_SetTrans(&mtx, &pos);
            Mtx34_Scale(&mtx, &self->scale);
            Model_DrawMtx(self->model84, layer, &mtx, 0);
            Mtx34_dtor(&mtx, -1);
        }
    }
}

/* 80087A34 size 0x28 tested: sets +114 and +118 to 1 or 2 | live: restart with +0x114/+0x118 = 0 and function off: stay 0 and the speed gauge is missing on screen; on: 1/1 and gauge shown */
void RaceGaugeHud_SetVisible(RaceGaugeHud *self, s32 arg1) {
    if (arg1 != 0) {
        self->state114 = 1;
        self->state118 = 1;
        return;
    }
    self->state114 = 2;
    self->state118 = 2;
}
