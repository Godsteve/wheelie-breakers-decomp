typedef struct Mtx34 { f32 m[3][4]; } Mtx34;
void *Mtx34_ctor(Mtx34 *self);
void Mtx34_SetTrans(Mtx34 *self, Vec3f *pos);
void Mtx34_Scale(Mtx34 *self, Vec3f *scale);
void Model_DrawMtx(void *model, void *layer, Mtx34 *mtx, void *option);
void Mtx34_dtor(Mtx34 *self, s32 destroy); /* Mtx34_dtor */
typedef struct OpeningObjects {
    /* 0x0 */ s32 state;
    /* 0x4 */ void *archiveFile;
    /* 0x8 */ void *movieTextFile;
    /* 0xC */ void **modelFiles;
    /* 0x10 */ void **cutFiles;
    /* 0x14 */ void **effectFiles;
    /* 0x18 */ u8 unk18_[0x18];
    /* 0x30 */ s32 unk30;
    /* 0x34 */ void *res[100];
    /* 0x1C4 */ void *models[100];
    /* 0x354 */ void *subModels[100];
    /* 0x4E4 */ void *anmSets[100];
    /* 0x674 */ void *subAnmSets[100];
    /* 0x804 */ Mtx34 modelMtx[100];
    /* 0x1AC4 */ void *skyModel;
    /* 0x1AC8 */ s32 *effectIds;
    /* 0x1ACC */ void *effects[100];
} OpeningObjects;

void __construct_array(void *array, void *ctor, void *dtor, u32 size, u32 count);

/* Constructor of the opening demo: clears all files, models, animations and effects. A cut of the demo can have
 * up to 100 models and 100 effects. */
OpeningObjects *COpening_ctor(OpeningObjects *self) {
    s32 i;

    __construct_array(self->modelMtx, Mtx34_ctor, Mtx34_dtor, sizeof(Mtx34), 100);
    self->archiveFile = NULL;
    self->movieTextFile = NULL;
    self->modelFiles = NULL;
    self->cutFiles = NULL;
    self->effectFiles = NULL;
    for (i = 0; i < 100; i++) {
        self->models[i] = NULL;
        self->subModels[i] = NULL;
        self->res[i] = NULL;
        self->anmSets[i] = NULL;
        self->subAnmSets[i] = NULL;
        self->effects[i] = NULL;
    }
    self->skyModel = NULL;
    self->unk30 = 0;
    self->effectIds = NULL;
    return self;
}
