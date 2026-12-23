void *operator_new(u32 size, s32 heap);
void *Model_ctorFile(void *self, const void *file, s32 heap);
void Mtx34_SetTrans(f32 *mtx, const Vec3f *trans);
extern u8 lbl_802765E0[];
extern u8 lbl_8027ACE0[];

typedef struct CDVDErrTask {
    CLwTask base;
    s32 errorKind;      /* 0 none, 1 and 2 choose the picture */
    void *models[2];
    f32 mtx[12];
    u8 unk50[7];
    u8 visible;
} CDVDErrTask;

/* Makes the two pictures for disc errors from data inside the program, so that they can be shown when the disc
 * cannot be read. They stand in the middle of the screen. */
s32 CDVDErrTask_Init(CDVDErrTask *self) {
    void *model;
    Vec3f pos;

    model = operator_new(0x34, 0);
    if (model != NULL) {
        model = Model_ctorFile(model, lbl_8027ACE0, 0);
    }
    self->models[0] = model;
    Model_SetZTest(model, 1);
    model = operator_new(0x34, 0);
    if (model != NULL) {
        model = Model_ctorFile(model, lbl_802765E0, 0);
    }
    self->models[1] = model;
    Model_SetZTest(model, 1);
    /* screen centre; y is the depth, near the front */
    pos.x = 320.0f;
    pos.y = 19.8f;
    pos.z = 240.0f;
    Mtx34_SetTrans(self->mtx, &pos);
    /* no error yet */
    self->errorKind = 0;
    self->visible = 1;
    return 0;
}
