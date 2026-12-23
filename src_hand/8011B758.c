typedef struct Mtx34 { f32 m[3][4]; } Mtx34;
void *SceneManager_GetLayer(void *self, s32 index);
void Mtx34_ctor(Mtx34 *mtx);
void Mtx34_SetTrans(Mtx34 *mtx, const void *trans);
void Mtx34_Scale(Mtx34 *mtx, const void *scale);
void Mtx34_dtor(Mtx34 *mtx, s32 mode);
void Model_DrawMtx(void *model, void *layer, Mtx34 *mtx, void *flag);
extern void *g_sceneManager;

/* Draws the NEW mark at its place on layer 18. */
void CNewMark_Draw(CNewMark *self) {
    void *layer = SceneManager_GetLayer(g_sceneManager, 18);
    Mtx34 mtx;
    Vec3f scale;

    Mtx34_ctor(&mtx);
    Mtx34_SetTrans(&mtx, &self->pos);
    scale = self->scale;
    /* this field is an extra scale, not an offset */
    scale.x *= self->offset.x;
    scale.y *= self->offset.y;
    scale.z *= self->offset.z;
    Mtx34_Scale(&mtx, &scale);
    Model_DrawMtx(self->model, layer, &mtx, 0);
    Mtx34_dtor(&mtx, -1);
}
