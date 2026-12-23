extern void *g_sceneManager;
void *SceneManager_GetLayer(void *self, s32 layer);
void Mtx34_ctor(void *mtx);
void Mtx34_SetTrans(void *mtx, StoryVec3 *trans);
void Mtx34_Scale(void *mtx, StoryVec3 *scale);
void Model_DrawMtx(void *model, void *layer, void *mtx, void *drawScale);
void Mtx34_dtor(void *mtx, s32 flag);
typedef struct StatusHud {
    void *resource;   /* 0x00 */
    void *models[4];  /* 0x04 */
    void *anims[4];   /* 0x14 */
    s32 visible;      /* 0x24 */
    s32 iconState[4]; /* 0x28 */
    StoryVec3 pos;    /* 0x38 */
    StoryVec3 scale;  /* 0x44 */
} StatusHud;

/* Draws the status icons that are switched on. All of them use the same place. */
void RaceStatusHud_Draw(StatusHud *self) {
    f32 mtx[3][4];
    StoryVec3 iconPos;
    void *layer;
    s32 i;

    if (self->visible != 0) {
        layer = SceneManager_GetLayer(g_sceneManager, 0x12);
        for (i = 0; i < 4; i++) {
            if (self->iconState[i] != 0) {
                Mtx34_ctor(mtx);
                iconPos = self->pos;
                /* Each icon gets its own depth, so that they do not lie in the same plane. */
                iconPos.y += 0.1f * i;
                Mtx34_SetTrans(mtx, &iconPos);
                Mtx34_Scale(mtx, &self->scale);
                Model_DrawMtx(self->models[i], layer, mtx, NULL);
                Mtx34_dtor(mtx, -1);
            }
        }
    }
}
