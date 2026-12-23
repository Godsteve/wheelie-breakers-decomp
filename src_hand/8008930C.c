#pragma use_lmw_stmw off
typedef struct Mtx34f {
    f32 m[3][4];
} Mtx34f;
extern void *g_sceneManager;
void *SceneManager_GetLayer(void *self, s32 layer);
void Model_DrawMtx(void *model, void *layer, Mtx34f *mtx, void *scaleVec);
void Mtx34_ctor(Mtx34f *self);
void Mtx34_SetTrans(Mtx34f *self, const Vec3f *trans);
void Mtx34_Scale(Mtx34f *self, const Vec3f *scale);
void Mtx34_dtor(Mtx34f *self, s32 flags);

/* Draws the life point display: background, the digits that are on, and one extra model on top when it is
 * switched on. */
void RaceLifeHud_Draw(RaceLifeHud *self) {
    if (self->visible) {
        /* 0x12 is the scene layer of the race display. */
        void *layer = SceneManager_GetLayer(g_sceneManager, 0x12);
        s32 i;

        if (self->state != 0) {
            Mtx34f mtx;

            Mtx34_ctor(&mtx);
            Mtx34_SetTrans(&mtx, &self->pos);
            Mtx34_Scale(&mtx, &self->scale);
            Model_DrawMtx(self->baseModel, layer, &mtx, 0);
            Mtx34_dtor(&mtx, -1);
        }
        for (i = 0; i < 4; i++) {
            if (self->digitState[i] != 0) {
                Mtx34f mtx;

                Mtx34_ctor(&mtx);
                Mtx34_SetTrans(&mtx, &self->digitPos[i]);
                Mtx34_Scale(&mtx, &self->scale);
                Model_DrawMtx(self->digitModel[i], layer, &mtx, 0);
                Mtx34_dtor(&mtx, -1);
            }
        }
        /* Extra model at the place of the background, with y 0.25 larger. */
        if (self->unkD8 != 0) {
            Mtx34f mtx;
            Vec3f pos;

            Mtx34_ctor(&mtx);
            pos = self->pos;
            pos.y += 0.25f;
            Mtx34_SetTrans(&mtx, &pos);
            Mtx34_Scale(&mtx, &self->scale);
            Model_DrawMtx(self->model30, layer, &mtx, 0);
            Mtx34_dtor(&mtx, -1);
        }
    }
}
