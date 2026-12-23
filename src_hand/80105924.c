#pragma dont_inline off
#pragma inline_depth(8)
#pragma use_lmw_stmw off
typedef struct ResNodeData {
    u8 unk0[0x38];
    Vec3f trans;                /* 0x38 */
} ResNodeData;

typedef struct ResNode {
    ResNodeData *data;
} ResNode;

/* the resources of a race and its number of players */
typedef struct RaceFiles {
    u8 unk0[0x73C];
    s32 playerCount;            /* 0x73C */
} RaceFiles;

typedef struct StatusHud4P {
    void *res;
    void *panelModels[4];
    void *rankModels[4];        /* 0x14 */
    void *frameModel;           /* 0x24 */
    void *panelAnims[4 * 1];
    void *rankAnims[4 * 1];     /* 0x38 */
    s32 visible[4];
    s32 panelOn[4];
    s32 racerCount;             /* 0x68 */
    Vec3f panelPos[4];
    Vec3f rankPos[4];           /* 0x9C */
    Vec3f framePos;             /* 0xCC */
    Vec3f scale;                /* 0xD8 */
} StatusHud4P;

extern const char lbl_80267C48[]; /* "g3d_resnode_ac.h" */
extern const char lbl_80267C2C[]; /* "%s::%s: Object not valid." */
extern const char lbl_803B11B0[8]; /* "ResNode" */
extern const char lbl_803B1710[4]; /* "ref" */
extern Vec3f gRaceHudScale;
extern s32 gRaceHudWideOffset;
extern void *g_sceneManager;
void *RaceResource_GetRaceGuiFile(RaceFiles *self, s32 file);
void *RaceResource_GetRaceGuiTexture(RaceFiles *self);
void *operator_new(u32 size, s32 heap);
void *G3dResource_ctor(void *self, void *file);
void *Model_ctorFile(void *self, void *file, s32 index);
void *Model_dtor(void *self, s32 flags);
void Model_BindAllTextures(void *model, void *texture);
void Model_ClearOutlineIds(void *model);
s32 Model_FindNode(void *model, const char *name, ResNode *node);
void *Anm_ctorName(void *self, void *res, void *model, s32 kind, const char *name, s32 loop);
void Anm_SetRate(void *anm, f32 rate);
void *SceneManager_GetLayer(void *self, s32 layer);
void SceneLayer_GetViewport(void *self, s32 *x, s32 *y, s32 *width, s32 *height);
void Panic__Q24nw4r2dbFPCciPCce(const char *file, s32 line, const char *format, ...);

static inline ResNodeData *ResNode_Ref(ResNode *node) {
    if (node->data == NULL) {
        Panic__Q24nw4r2dbFPCciPCce(lbl_80267C48, 44, lbl_80267C2C, lbl_803B11B0, lbl_803B1710);
    }
    return node->data;
}

static inline Vec3f *ResNode_GetTranslate(ResNode *node) {
    return &ResNode_Ref(node)->trans;
}

static inline void StatusHud4P_SetScale(StatusHud4P *self, Vec3f scale) {
    self->scale.x = scale.x;
    self->scale.y = scale.y;
    self->scale.z = scale.z;
}

/* Loads the race status display for three or four views: four panels, four rank pictures and one shared frame
 * picture, with their animations and places. files gives access to the race GUI files. */
void RacerStatusHud4P_Create(StatusHud4P *self, RaceFiles *files) {
    s32 panelKind[1] = {2};
    s32 rankKind[1] = {4};
    char panelName[1][0x10] = {"j03_01"};
    char rankName[1][0x10] = {"j04_01"};
    char panelNode[4][0x10] = {"Model1", "Model2", "Model3", "Model4"};
    char rankNode[4][0x10] = {"Model5", "Model6", "Model7", "Model8"};
    char frameNode[0x10] = "Model9";
    s32 wideSide[4] = {-1, 0, -1, 0}; /* how the wide screen moves the ranks */
    void *file;
    void *res;
    void *model;
    void *layouts[1];
    Vec3f *trans;
    s32 x, y, width, height;
    ResNode node;
    s32 center;
    s32 side;
    s32 i, j;

    /* GUI file 54 holds the animations */
    file = RaceResource_GetRaceGuiFile(files, 54);
    res = operator_new(4, 1);
    if (res != NULL) {
        res = G3dResource_ctor(res, file);
    }
    self->res = res;

    /* GUI file 51: panel, once for each view */
    file = RaceResource_GetRaceGuiFile(files, 51);
    for (i = 0; i < 4; i++) {
        model = operator_new(0x34, 1);
        if (model != NULL) {
            model = Model_ctorFile(model, file, 0);
        }
        self->panelModels[i] = model;
        Model_BindAllTextures(self->panelModels[i], RaceResource_GetRaceGuiTexture(files));
        Model_ClearOutlineIds(self->panelModels[i]);
    }
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 1; j++) {
            s32 index = i * 1 + j;
            void *anm = operator_new(0x28, 1);

            if (anm != NULL) {
                anm = Anm_ctorName(anm, self->res, self->panelModels[i], panelKind[j], panelName[j], 1);
            }
            self->panelAnims[index] = anm;
            if (j == 0) {
                /* the animation stands still; its frame picks the picture */
                Anm_SetRate(self->panelAnims[index], 0.0f);
            }
        }
    }

    /* GUI file 52: rank picture, once for each view */
    file = RaceResource_GetRaceGuiFile(files, 52);
    for (i = 0; i < 4; i++) {
        model = operator_new(0x34, 1);
        if (model != NULL) {
            model = Model_ctorFile(model, file, 0);
        }
        self->rankModels[i] = model;
        Model_BindAllTextures(self->rankModels[i], RaceResource_GetRaceGuiTexture(files));
        Model_ClearOutlineIds(self->rankModels[i]);
    }
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 1; j++) {
            s32 index = i * 1 + j;
            void *anm = operator_new(0x28, 1);

            if (anm != NULL) {
                anm = Anm_ctorName(anm, self->res, self->rankModels[i], rankKind[j], rankName[j], 1);
            }
            self->rankAnims[index] = anm;
            if (j == 0) {
                Anm_SetRate(self->rankAnims[index], 0.0f);
            }
        }
    }

    /* GUI file 53: frame picture */
    file = RaceResource_GetRaceGuiFile(files, 53);
    model = operator_new(0x34, 1);
    if (model != NULL) {
        model = Model_ctorFile(model, file, 0);
    }
    self->frameModel = model;
    Model_BindAllTextures(self->frameModel, RaceResource_GetRaceGuiTexture(files));
    Model_ClearOutlineIds(self->frameModel);

    StatusHud4P_SetScale(self, gRaceHudScale);
    SceneLayer_GetViewport(SceneManager_GetLayer(g_sceneManager, 18), &x, &y, &width, &height);

    /* the layout model only gives the places */
    file = RaceResource_GetRaceGuiFile(files, 56);
    layouts[0] = operator_new(0x34, 1);
    if (layouts[0] != NULL) {
        layouts[0] = Model_ctorFile(layouts[0], file, 0);
    }
    node.data = NULL;
    for (i = 0; i < 4; i++) {
        if (Model_FindNode(layouts[0], panelNode[i], &node)) {
            trans = ResNode_GetTranslate(&node);
            self->panelPos[i].x = trans->x;
            self->panelPos[i].y = trans->y;
            self->panelPos[i].z = trans->z;
        }
    }
    for (i = 0; i < 4; i++) {
        switch (i) {
        case 1:
        case 3:
            /* middle of the right half of the screen; the left half uses 1/4 */
            center = (x + width) * 3 / 4;
            break;
        case 2:
        default:
            center = (x + width) / 4;
            break;
        }
        if (Model_FindNode(layouts[0], rankNode[i], &node)) {
            trans = ResNode_GetTranslate(&node);
            self->rankPos[i].x = trans->x;
            self->rankPos[i].y = trans->y;
            self->rankPos[i].z = trans->z;
            side = wideSide[i];
            /* wide screen: scale around the middle of the half and shift */
            self->rankPos[i].x = (f32)(center + side * gRaceHudWideOffset) + self->scale.x * (self->rankPos[i].x - (f32)center);
        }
    }
    if (Model_FindNode(layouts[0], frameNode, &node)) {
        /* the frame picture belongs to the middle of the whole screen */
        center = (x + width) / 2;
        trans = ResNode_GetTranslate(&node);
        self->framePos.x = trans->x;
        self->framePos.y = trans->y;
        self->framePos.z = trans->z;
        self->framePos.x = (f32)center + self->scale.x * (self->framePos.x - (f32)center);
    }
    if (layouts[0] != NULL) {
        Model_dtor(layouts[0], 1);
    }
    self->racerCount = files->playerCount;
}
