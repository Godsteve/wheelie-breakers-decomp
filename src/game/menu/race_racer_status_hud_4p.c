/* game/menu/race_racer_status_hud_4p.c  0x801057A0-0x8010674C. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

void *Anm_dtor(void *arg0, s32 arg1);
s32 *G3dResource_dtor(s32 *arg0, s32 arg1);
void *Model_dtor(void *arg0, s32 arg1);
void RacerStatusHud4P_Reset(void);
RacerStatusHud4P *RacerStatusHud4P_ctor(RacerStatusHud4P *self);
void *RacerStatusHud4P_dtor(RacerStatusHud4P *self, s32 destroy);
void __dl__FPv(s32 arg0);

/* 801057A0 size 0x50 proven: 0xe4 object made by RacerStatusHud_Load for 3+ views */
RacerStatusHud4P *RacerStatusHud4P_ctor(RacerStatusHud4P *self) {
    self->panelModels[0] = NULL;
    self->rankModels[0] = NULL;
    self->panelModels[1] = NULL;
    self->rankModels[1] = NULL;
    self->panelModels[2] = NULL;
    self->rankModels[2] = NULL;
    self->panelModels[3] = NULL;
    self->rankModels[3] = NULL;
    self->frameModel = NULL;
    self->panelAnims[0] = NULL;
    self->panelAnims[1] = NULL;
    self->panelAnims[2] = NULL;
    self->panelAnims[3] = NULL;
    self->rankAnims[0] = NULL;
    self->rankAnims[1] = NULL;
    self->rankAnims[2] = NULL;
    self->rankAnims[3] = NULL;
    self->racerCount = 0;
    return self;
}

/* 801057F0 size 0x134 proven: frees models, anims, Res */
/* Destructor of the race status display for three or four views: frees four panels and rank pictures, the frame
 * picture, their animations and the resource. Frees the object too if destroy is above 0. */
void *RacerStatusHud4P_dtor(RacerStatusHud4P *self, s32 destroy) {
    RacerStatusHud4P *entry;
    RacerStatusHud4P *entry2;
    RacerStatusHud4P *entry3;
    s32 n;
    s32 n2;
    s32 n3;
    void *panel;
    void *rankModel;
    void *frame;
    void *panelAnim;
    void *rankAnim;
    void *resource;

    if (self != NULL) {
        /* the pointer moves on by 4 bytes per round, so index 0 always means the next array entry */
        entry = self;
        n = 0;
        do {
            panel = entry->panelModels[0];
            if (panel != NULL) {
                Model_dtor(panel, 1);
                entry->panelModels[0] = NULL;
            }
            rankModel = entry->rankModels[0];
            if (rankModel != NULL) {
                Model_dtor(rankModel, 1);
                entry->rankModels[0] = NULL;
            }
            n += 1;
            entry = (RacerStatusHud4P *)((s8 *)entry + 4);
        } while (n < 4);
        /* picture that is shared by all panels */
        frame = self->frameModel;
        if (frame != NULL) {
            Model_dtor(frame, 1);
            self->frameModel = NULL;
        }
        /* panel animations */
        entry2 = self;
        n2 = 0;
        do {
            panelAnim = entry2->panelAnims[0];
            if (panelAnim != NULL) {
                Anm_dtor(panelAnim, 1);
                entry2->panelAnims[0] = NULL;
            }
            n2 += 1;
            entry2 = (RacerStatusHud4P *)((s8 *)entry2 + 4);
        } while (n2 < 4);
        /* rank animations */
        entry3 = self;
        n3 = 0;
        do {
            rankAnim = entry3->rankAnims[0];
            if (rankAnim != NULL) {
                Anm_dtor(rankAnim, 1);
                entry3->rankAnims[0] = NULL;
            }
            n3 += 1;
            entry3 = (RacerStatusHud4P *)((s8 *)entry3 + 4);
        } while (n3 < 4);
        /* resource with the animations */
        resource = self->res;
        if (resource != NULL) {
            G3dResource_dtor((s32 *) resource, 1);
            self->res = NULL;
        }
        if (destroy > 0) {
            __dl__FPv((s32) self);
        }
    }
    return self;
}

/* 80105924 size 0xE24 proven: j03_01/j04_01 layout, 4 panels */
#pragma push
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
#pragma pop

/* 80106748 size 0x4 guess: empty | live: ran only where expected */
void RacerStatusHud4P_Reset(void) {

}
