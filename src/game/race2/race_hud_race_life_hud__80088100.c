/* game/race2/race_hud_race_life_hud__80088100.c: RaceLifeHud_Load. Belongs to game/race2/race_hud_race_life_hud.c, kept apart because its declarations differ from its neighbours'. */
/* 80088100 size 0xE2C proven: creates b01..b03 and four digit models */
#include "wb/race2.h"

#pragma dont_inline off
#pragma inline_depth(8)
#pragma use_lmw_stmw off
typedef struct ResNodeData {
    u8 unk0[0x38];
    Vec3f trans; /* 0x38 */
} ResNodeData;
typedef struct ResNode {
    ResNodeData *data;
} ResNode;
/* the resources of a race and its number of players */
typedef struct RaceFiles {
    u8 unk0[0x73C];
    s32 playerCount; /* 0x73C */
} RaceFiles;
extern const char lbl_80267C48[]; /* "g3d_resnode_ac.h" */
extern const char lbl_80267C2C[]; /* "%s::%s: Object not valid." */
extern const char lbl_803B11B0[8]; /* "ResNode" */
extern const char lbl_803B1250[4]; /* "ref" */
extern Vec3f gRaceHudScale;
extern s32 gRaceHudWideOffset;
extern void *g_sceneManager;
void *RaceResource_GetRaceGuiFile(RaceFiles *self, s32 file);
u32 RaceResource_GetRaceGuiFileSize(RaceFiles *self, s32 file);
void *RaceResource_GetRaceGuiTexture(RaceFiles *self);
void *operator_new(u32 size, s32 heap);
void *operator_new_array(u32 size, s32 heap);
void *memcpy(void *dst, const void *src, u32 size);
void *G3dResource_ctor(void *self, void *file);
void *Model_ctorFile(void *self, void *file, s32 index);
void *Model_dtor(void *self, s32 flags);
void Model_BindAllTextures(void *model, void *texture);
void Model_ClearOutlineIds(void *model);
s32 Model_FindNode(void *model, const char *name, ResNode *node);
Anm *Anm_ctorName(void *self, void *res, void *model, s32 kind, const char *name, s32 attach);
void Anm_SetRate(Anm *anm, f32 rate);
void *SceneManager_GetLayer(void *self, s32 layer);
void SceneLayer_GetViewport(void *self, s32 *x, s32 *y, s32 *width, s32 *height);
void Panic__Q24nw4r2dbFPCciPCce(const char *file, s32 line, const char *format, ...);

static inline ResNodeData *ResNode_Ref(ResNode *node) {
    if (node->data == NULL) {
        Panic__Q24nw4r2dbFPCciPCce(lbl_80267C48, 44, lbl_80267C2C, lbl_803B11B0, lbl_803B1250);
    }
    return node->data;
}
static inline Vec3f *ResNode_GetTranslate(ResNode *node) {
    return &ResNode_Ref(node)->trans;
}

/* Creates the life point display of one player: background, 4 digits, one more model and all animations, and
 * finds their places on the screen. The number of players decides which of the 3 layouts is used. */
void RaceLifeHud_Load(RaceLifeHud *self, RaceFiles *files, s32 player) {
    /* Animation kinds: 0 joints, 2 colours, 4 texture movement. An empty name means the layout does not have that animation. */
    s32 baseKind[5] = {0, 2, 0, 4, 2};
    s32 digitKind[7] = {2, 2, 4, 0, 0, 0, 0};
    s32 kindB8[1] = {2};
    char baseName[2][5][0x10] = {
        {"b01_01", "b01_01", "b01_02", "b01_02", "b01_03"},
        {"", "b01s_01", "", "b01s_01", "b01s_02"},
    };
    char digitName[2][7][0x10] = {
        {"b02_01", "b02_03", "b02_02", "b02_01", "b02_04", "b02_05", "b02_06"},
        {"", "", "b02_02", "", "", "", ""},
    };
    char nameB8[2][1][0x10] = {{"b03_01"}, {"b03_01"}};
    char posNode[0x10] = "Model1";
    char digitPosNode[4][0x10] = {"Model2", "Model3", "Model4", "Model5"};
    /* which way the wide screen moves the display, for each player and layout */
    s32 wideSide[4][3] = {{-1, -1, -1}, {-1, 1, 0}, {-1, -1, -1}, {-1, 1, 0}};

    /* Layout 0: one player, 1: two players, 2: three or four players. */
    if (files->playerCount <= 1) {
        self->layoutKind = 0;
    } else if (files->playerCount <= 2) {
        self->layoutKind = 1;
    } else {
        self->layoutKind = 2;
    }
    {
        s32 nameSet[3] = {0, 1, 1}; /* the split screen layouts share the small pictures */
        s32 i, j, digit;
        s32 x, y, width, height;
        s32 center;
        s32 side;
        void *file;
        void *res;
        void *model;
        void *posModel[1];
        u32 size;
        ResNode node;
        Vec3f *trans;
        Vec3f scale;

        /* Files 27 and 15 hold the animations of the background and of the digits. */
        file = RaceResource_GetRaceGuiFile(files, 27);
        res = operator_new(4, 1);
        if (res != NULL) {
            res = G3dResource_ctor(res, file);
        }
        self->res14 = res;
        file = RaceResource_GetRaceGuiFile(files, 15);
        res = operator_new(4, 1);
        if (res != NULL) {
            res = G3dResource_ctor(res, file);
        }
        self->res18 = res;

        /* Background model. It is copied, so that each player has his own. */
        file = RaceResource_GetRaceGuiFile(files, 25);
        size = RaceResource_GetRaceGuiFileSize(files, 25);
        self->file0 = operator_new_array(size, 1);
        memcpy(self->file0, file, size);
        model = operator_new(0x34, 1);
        if (model != NULL) {
            model = Model_ctorFile(model, self->file0, 0);
        }
        self->baseModel = model;
        Model_BindAllTextures(self->baseModel, RaceResource_GetRaceGuiTexture(files));
        Model_ClearOutlineIds(self->baseModel);
        for (i = 0; i < 5; i++) {
            if (baseName[nameSet[self->layoutKind]][i][0] != 0) {
                s32 attach = 1;
                void *anm;

                /* Animation 3 is moved by hand while the points are counting: not connected here and speed 0. */
                if (i == 3) {
                    attach = 0;
                }
                anm = operator_new(0x28, 1);
                if (anm != NULL) {
                    anm = Anm_ctorName(anm, self->res14, self->baseModel, baseKind[i], baseName[nameSet[self->layoutKind]][i], attach);
                }
                self->anm34[i] = (Anm *) anm;
                if (i == 3) {
                    Anm_SetRate(self->anm34[i], 0.0f);
                }
            }
        }

        /* The digits have a large and a small version. */
        if (self->layoutKind == 0) {
            file = RaceResource_GetRaceGuiFile(files, 1);
            size = RaceResource_GetRaceGuiFileSize(files, 1);
        } else {
            file = RaceResource_GetRaceGuiFile(files, 3);
            size = RaceResource_GetRaceGuiFileSize(files, 3);
        }
        for (i = 0; i < 4; i++) {
            self->file4[i] = operator_new_array(size, 1);
            memcpy(self->file4[i], file, size);
            model = operator_new(0x34, 1);
            if (model != NULL) {
                model = Model_ctorFile(model, self->file4[i], 0);
            }
            self->digitModel[i] = model;
            Model_BindAllTextures(self->digitModel[i], RaceResource_GetRaceGuiTexture(files));
            Model_ClearOutlineIds(self->digitModel[i]);
        }
        for (digit = 0; digit < 4; digit++) {
            for (j = 0; j < 7; j++) {
                if (digitName[nameSet[self->layoutKind]][j][0] != 0) {
                    s32 index = j + digit * 7;
                    s32 attach = 1;
                    void *anm;

                    /* Animation 2 shows the value of the digit: moved by hand. */
                    if (j == 2) {
                        attach = 0;
                    }
                    anm = operator_new(0x28, 1);
                    if (anm != NULL) {
                        anm = Anm_ctorName(anm, self->res18, self->digitModel[digit], digitKind[j], digitName[nameSet[self->layoutKind]][j], attach);
                    }
                    self->digitAnm[0][index] = (Anm *) anm;
                    if (j == 2) {
                        Anm_SetRate(self->digitAnm[0][index], 0.0f);
                    }
                }
            }
        }

        /* The extra model with its animation. */
        file = RaceResource_GetRaceGuiFile(files, 26);
        model = operator_new(0x34, 1);
        if (model != NULL) {
            model = Model_ctorFile(model, file, 0);
        }
        self->model30 = model;
        Model_BindAllTextures(self->model30, RaceResource_GetRaceGuiTexture(files));
        Model_ClearOutlineIds(self->model30);
        for (i = 0; i < 1; i++) {
            if (nameB8[nameSet[self->layoutKind]][i][0] != 0) {
                void *anm = operator_new(0x28, 1);

                if (anm != NULL) {
                    anm = Anm_ctorName(anm, self->res14, self->model30, kindB8[i], nameB8[nameSet[self->layoutKind]][i], 1);
                }
                self->anmB8 = (Anm *) anm;
            }
        }

        scale = gRaceHudScale;
        self->scale.x = scale.x;
        self->scale.y = scale.y;
        self->scale.z = scale.z;
        SceneLayer_GetViewport(SceneManager_GetLayer(g_sceneManager, 0x12), &x, &y, &width, &height);
        /* Centre of this player's part of the screen: players 1 and 3 are on the right, 0 and 2 on the left. */
        if (files->playerCount < 2) {
            center = (x + width) / 2;
        } else {
            switch (player) {
            case 1:
            case 3:
                center = (x + width) * 3 / 4;
                break;
            case 2:
            default:
                center = (x + width) / 4;
                break;
            }
        }

        /* the places come from the nodes of a model that is only needed here */
        file = RaceResource_GetRaceGuiFile(files, 28);
        posModel[0] = operator_new(0x34, 1);
        if (posModel[0] != NULL) {
            posModel[0] = Model_ctorFile(posModel[0], file, player);
        }
        /* Place of the background, squeezed around the centre for the wide screen. */
        node.data = NULL;
        if (Model_FindNode(posModel[0], posNode, &node)) {
            trans = ResNode_GetTranslate(&node);
            self->pos.x = trans->x;
            self->pos.y = trans->y;
            self->pos.z = trans->z;
            side = wideSide[player][self->layoutKind];
            self->pos.x = self->scale.x * (self->pos.x - center) + (center + side * gRaceHudWideOffset);
        }
        /* Places of the 4 digits, calculated in the same way. */
        for (i = 0; i < 4; i++) {
            if (Model_FindNode(posModel[0], digitPosNode[i], &node)) {
                trans = ResNode_GetTranslate(&node);
                self->digitPos[i].x = trans->x;
                self->digitPos[i].y = trans->y;
                self->digitPos[i].z = trans->z;
                side = wideSide[player][self->layoutKind];
                self->digitPos[i].x = self->scale.x * (self->digitPos[i].x - center) + (center + side * gRaceHudWideOffset);
            }
        }
        if (posModel[0] != NULL) {
            Model_dtor(posModel[0], 1);
        }
    }
}
