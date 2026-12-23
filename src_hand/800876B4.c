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
