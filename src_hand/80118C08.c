typedef struct Mtx34 { f32 m[3][4]; } Mtx34;
void *SceneManager_GetLayer(void *self, s32 index);
void Mtx34_ctor(Mtx34 *mtx);
void Mtx34_SetTrans(Mtx34 *mtx, const void *trans);
void Mtx34_Scale(Mtx34 *mtx, const void *scale);
void Mtx34_dtor(Mtx34 *mtx, s32 mode);
void Model_DrawMtx(void *model, void *layer, Mtx34 *mtx, void *flag);
extern void *g_sceneManager;
extern void *g_padManager;

/* Draws the button help. The picture follows the controller that is plugged in now; without one the last
 * picture stays. */
void CButtonGuide_Draw(CButtonGuide *self) {
    void *layer = SceneManager_GetLayer(g_sceneManager, 18);
    void *pads;
    Mtx34 mtx;

    Mtx34_ctor(&mtx);
    Mtx34_SetTrans(&mtx, &self->pos);
    Mtx34_Scale(&mtx, &self->scale);
    pads = g_padManager;
    /* 1 is the picture for the Classic Controller, 0 the one for the Nunchuk */
    if (Pad_HasClassic(pads, self->pad)) {
        self->modelIndex = 1;
    } else if (Pad_HasNunchuk(pads, self->pad)) {
        self->modelIndex = 0;
    }
    Model_DrawMtx(self->models[self->modelIndex], layer, &mtx, 0);
    Mtx34_dtor(&mtx, -1);
}
