/* game/menu/race_race_hud_ranking__800E5680.c: RaceRankingHud_Create. Belongs to game/menu/race_race_hud_ranking.c, kept apart because its declarations differ from its neighbours'. */
/* 800E5680 size 0xA40 tested: builds 8 slots in 2 variants from HUD resources | live: off while the race loads (with SetSlot, Command and Update off, else it stops): no start list appears at the grid, race goes on */
#include "wb/menu.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#pragma use_lmw_stmw off
extern "C" {
/* nw4r::g3d::ResNode: a checked pointer to one node of a model file */
typedef struct ResNodeData {
    /* 0x00 */ u8 unk0[0x38];
    /* 0x38 */ Vec3f translate;
} ResNodeData;
typedef ResNodeData *ResNode;

typedef struct RaceResource {
    /* 0x000 */ u8 unk0[0x730];
    /* 0x730 */ s32 raceKind;
} RaceResource;

/* the list of the racers in the order of their places */
typedef struct RankingHud {
    /* 0x000 */ void *modelFiles[2][8];     /* own copies, one for each model */
    /* 0x040 */ void *res;
    /* 0x044 */ void *frameModel;
    /* 0x048 */ void *baseModel;
    /* 0x04C */ void *models[2][8];
    /* 0x08C */ void *anms[2][8][8];        /* eight for each slot */
    /* 0x28C */ void *blends[2][8];
    /* 0x2CC */ u8 unk2CC[0xA8];
    /* 0x374 */ s32 hasSlots;               /* 0: only the two frames, 1: the list of eight */
    /* 0x378 */ u8 unk378[0x10];
    /* 0x388 */ Vec3f framePos;
    /* 0x394 */ Vec3f basePos;
    /* 0x3A0 */ Vec3f slotPos[8];
    /* 0x400 */ Vec3f scale;
    /* 0x40C */ const char *slotName[8];
    /* 0x42C */ const char *slotTime[8];
    /* 0x44C */ const char *racerName[16];
    /* 0x48C */ const char *racerTime[16];
    /* 0x4CC */ CTextPaneSet *framePanes;
    /* 0x4D0 */ CTextPaneSet *basePanes;
    /* 0x4D4 */ CTextPaneSet *slotPanes[8];
} RankingHud;

typedef struct TextId {
    s32 file;
    s32 group;
    s32 index;
} TextId;

extern void *g_sceneManager;
extern void *gTextData;
extern Vec3f gRaceHudScale;
extern const char lbl_80267C2C[]; /* "%s::%s: Object not valid." */
extern const char lbl_80267C48[]; /* "g3d_resnode_ac.h" */
extern const char lbl_803B11B0[8]; /* "ResNode" */
extern const char lbl_803B15E8[4]; /* "ref" */

void Panic__Q24nw4r2dbFPCciPCce(const char *file, int line, const char *format, ...);
void LayoutText_CreateInstance(void);
void *RaceResource_GetRaceGuiFile(RaceResource *self, s32 index);
u32 RaceResource_GetRaceGuiFileSize(RaceResource *self, s32 index);
void *RaceResource_GetRaceGuiTexture(RaceResource *self);
void *operator_new(u32 size, s32 heap);
void *operator_new_array(u32 size, s32 heap);
void *memcpy(void *dst, const void *src, u32 size);
void *G3dResource_ctor(void *self, void *file);
void *Model_ctorFile(void *self, void *file, s32 index);
void *Model_dtor(void *self, s32 flag);
void Model_BindAllTextures(void *self, void *res);
void Model_ClearOutlineIds(void *self);
s32 Model_FindNode(void *self, const char *name, ResNode *node);
void Model_SetAnim(void *self, void *animObj);
void *Anm_ctorName(void *self, void *res, void *model, s32 kind, const char *name, s32 loop);
void Anm_SetRate(void *self, f32 rate);
void *Anm_GetObj(void *self);
void *AnmBlend_ctor(void *self, void *model, s32 kind, s32 max);
s32 AnmBlend_Add(void *self, void *anmObj);
void *AnmBlend_GetObj(void *self);
CTextPaneSet *CTextPaneSet_ctor(CTextPaneSet *self);
void CTextPaneSet_CreateFromNode(CTextPaneSet *self, ResNode *node);
CTextPane *CTextPaneSet_GetPane(CTextPaneSet *self, u32 index);
void *SceneManager_GetLayer(void *self, s32 layer);
void SceneLayer_GetViewport(void *self, s32 *x, s32 *y, s32 *width, s32 *height);
const char *TextData_GetText(void *self, s32 file, s32 group, s32 index);

static inline ResNodeData *ResNode_ref(ResNode *self) {
    if (*self == NULL) {
        Panic__Q24nw4r2dbFPCciPCce(lbl_80267C48, 0x2C, lbl_80267C2C, lbl_803B11B0, lbl_803B15E8);
    }
    return *self;
}

static inline void ResNode_GetTranslate(ResNode *self, Vec3f *out) {
    ResNodeData *data = ResNode_ref(self);

    out->x = data->translate.x;
    out->y = data->translate.y;
    out->z = data->translate.z;
}

static inline void *NewModel(void *file, s32 heap) {
    void *model = operator_new(0x34, heap);

    if (model != NULL) {
        model = Model_ctorFile(model, file, 0);
    }
    return model;
}

static inline CTextPaneSet *NewPaneSet(void) {
    CTextPaneSet *panes = (CTextPaneSet *)operator_new(sizeof(CTextPaneSet), 1);

    if (panes != NULL) {
        panes = CTextPaneSet_ctor(panes);
    }
    return panes;
}

static inline void *NewResource(void *file) {
    void *res = operator_new(4, 1);

    if (res != NULL) {
        res = G3dResource_ctor(res, file);
    }
    return res;
}

/* reads the places of the eight slots from the layout model, spread out for a wide screen */
static inline void Slots_GetPos(RankingHud *self, void *layout, const char (*slotNodes)[16], ResNode &node, s32 center, s32 &i, s32 &k) {
    for (i = 0; i < 8; i++) {
        if (Model_FindNode(layout, slotNodes[i], &node)) {
            ResNodeData *data = ResNode_ref(&node);

            self->slotPos[i].x = data->translate.x;
            self->slotPos[i].y = data->translate.y;
            self->slotPos[i].z = data->translate.z;
            self->slotPos[i].x = self->scale.x * (self->slotPos[i].x - (f32)center) + (f32)center;
            CTextPaneSet_CreateFromNode(self->slotPanes[i], &node);
            self->slotPanes[i]->pos.x = self->scale.x * (self->slotPanes[i]->pos.x - (f32)center) + (f32)center;
            for (k = 0; k < (u32)self->slotPanes[i]->count; k++) {
                CTextPaneSet_GetPane(self->slotPanes[i], k)->pos.x =
                    self->scale.x * (CTextPaneSet_GetPane(self->slotPanes[i], k)->pos.x - (f32)center) + (f32)center;
            }
        }
    }
}

/* Creates the ranking display of the race HUD. In story races it has two name plates; in all other races it has
 * eight places with rank, picture, character name and Duel Runner name. */
void RaceRankingHud_Create(RankingHud *self, RaceResource *resource) {
    /* eight animations for each place: slide in, rank number, frame for player 1 to 4 and computer, face picture */
    s32 anmKinds[8] = {0, 4, 2, 2, 2, 2, 2, 4};
    char anmNames[8][16] = {"i_m03_IN", "i_m03_Num", "Stwin_1P", "Stwin_2P", "Stwin_3P", "Stwin_4P", "Stwin_com", "Stwin_fp"};
    char frameNode[16] = "Model1";
    char baseNode[16] = "Model2";
    char slotNodes[8][16] = {"Model1", "Model2", "Model3", "Model4", "Model5", "Model6", "Model7", "Model8"};
    /* names of the characters */
    TextId nameIds[16] = {
        {23, 0, 4000},
        {1, 0, 100},
        {1, 0, 101},
        {1, 0, 103},
        {1, 0, 102},
        {1, 0, 106},
        {1, 0, 107},
        {1, 0, 108},
        {1, 0, 109},
        {1, 0, 104},
        {1, 0, 105},
        {1, 0, 110},
        {1, 0, 111},
        {1, 0, 112},
        {1, 0, 113},
        {1, 0, 114},
    };
    /* names of the Duel Runners */
    TextId runnerNameIds[16] = {
        {0, 0, 68},
        {2, 0, 115},
        {2, 0, 116},
        {2, 0, 118},
        {2, 0, 117},
        {2, 0, 121},
        {2, 0, 122},
        {2, 0, 123},
        {2, 0, 124},
        {2, 0, 119},
        {2, 0, 120},
        {2, 0, 125},
        {2, 0, 126},
        {2, 0, 127},
        {2, 0, 128},
        {2, 0, 129},
    };

    /* raceKind 0 = story */
    switch (resource->raceKind) {
    case 0:
        self->hasSlots = 0;
        break;
    default:
        self->hasSlots = 1;
        break;
    }
    LayoutText_CreateInstance();

    if (self->hasSlots == 0) {
        /* story: two plates from files 75 and 76 of the race HUD archive */
        self->frameModel = NewModel(RaceResource_GetRaceGuiFile(resource, 75), 0);
        Model_BindAllTextures(self->frameModel, RaceResource_GetRaceGuiTexture(resource));
        Model_ClearOutlineIds(self->frameModel);
        self->baseModel = NewModel(RaceResource_GetRaceGuiFile(resource, 76), 0);
        Model_BindAllTextures(self->baseModel, RaceResource_GetRaceGuiTexture(resource));
        Model_ClearOutlineIds(self->baseModel);
        self->framePanes = NewPaneSet();
        self->basePanes = NewPaneSet();

        /* the layout model only gives the places */
        void *layoutFile = RaceResource_GetRaceGuiFile(resource, 77);
        void *layout = NewModel(layoutFile, 1);
        ResNode node = NULL;

        /* places of the two plates */
        if (Model_FindNode(layout, frameNode, &node)) {
            ResNode_GetTranslate(&node, &self->framePos);
            CTextPaneSet_CreateFromNode(self->framePanes, &node);
        }
        if (Model_FindNode(layout, baseNode, &node)) {
            ResNode_GetTranslate(&node, &self->basePos);
            CTextPaneSet_CreateFromNode(self->basePanes, &node);
        }
        if (layout != NULL) {
            Model_dtor(layout, 1);
        }
    } else {
        /* other races: eight places */
        self->res = NewResource(RaceResource_GetRaceGuiFile(resource, 15));

        void *file = RaceResource_GetRaceGuiFile(resource, 11);
        u32 size = RaceResource_GetRaceGuiFileSize(resource, 11);
        for (s32 i = 0; i < 8; i++) {
            self->modelFiles[0][i] = operator_new_array(size, 1);
            /* every place gets its own copy of the model file, so each can show its own picture */
            memcpy(self->modelFiles[0][i], file, size);
            void *model = operator_new(0x34, 1);

            if (model != NULL) {
                model = Model_ctorFile(model, self->modelFiles[0][i], 0);
            }
            self->models[0][i] = model;
            Model_BindAllTextures(self->models[0][i], RaceResource_GetRaceGuiTexture(resource));
            Model_ClearOutlineIds(self->models[0][i]);
        }
        /* the second set of eight models, with another look */
        file = RaceResource_GetRaceGuiFile(resource, 12);
        size = RaceResource_GetRaceGuiFileSize(resource, 12);
        for (s32 i = 0; i < 8; i++) {
            self->modelFiles[1][i] = operator_new_array(size, 1);
            memcpy(self->modelFiles[1][i], file, size);
            void *model = operator_new(0x34, 1);

            if (model != NULL) {
                model = Model_ctorFile(model, self->modelFiles[1][i], 0);
            }
            self->models[1][i] = model;
            Model_BindAllTextures(self->models[1][i], RaceResource_GetRaceGuiTexture(resource));
            Model_ClearOutlineIds(self->models[1][i]);
        }

        s32 j;
        s32 index;
        s32 i;
        for (i = 0; i < 2; i++) {
            for (j = 0; j < 8; j++) {
                for (s32 k = 0; k < 8; k++) {
                    index = k + j * 8;
                    s32 loop = 1;

                    /* rank number and face are single pictures: they stand still and only the frame is set */
                    if (k == 1 || k == 7) {
                        loop = 0;
                    }
                    void *anm = operator_new(0x28, 1);
                    if (anm != NULL) {
                        anm = Anm_ctorName(anm, self->res, self->models[i][j], anmKinds[k], anmNames[k], loop);
                    }
                    self->anms[i][0][index] = anm;
                    if (k == 1 || k == 7) {
                        Anm_SetRate(self->anms[i][0][index], 0.0f);
                    }
                }
                /* both kind-4 animations are joined, so that they work at the same time */
                void *blend = operator_new(0x24, 1);
                if (blend != NULL) {
                    blend = AnmBlend_ctor(blend, self->models[i][j], 4, 2);
                }
                self->blends[i][j] = blend;
                AnmBlend_Add(self->blends[i][j], Anm_GetObj(self->anms[i][j][1]));
                AnmBlend_Add(self->blends[i][j], Anm_GetObj(self->anms[i][j][7]));
                Model_SetAnim(self->models[i][j], AnmBlend_GetObj(self->blends[i][j]));
            }
        }
        for (s32 i = 0; i < 8; i++) {
            self->slotPanes[i] = NewPaneSet();
        }

        Vec3f scale = gRaceHudScale;
        self->scale.x = scale.x;
        self->scale.y = scale.y;
        self->scale.z = scale.z;

        s32 x;
        s32 y;
        s32 width;
        s32 height;
        SceneLayer_GetViewport(SceneManager_GetLayer(g_sceneManager, 18), &x, &y, &width, &height);
        s32 center = (x + width) / 2;

        void *layout = NewModel(RaceResource_GetRaceGuiFile(resource, 77), 1);
        ResNode node = NULL;

        /* places of the eight slots, moved towards the middle on a wide screen */
        Slots_GetPos(self, layout, slotNodes, node, center, j, i);
        if (layout != NULL) {
            Model_dtor(layout, 1);
        }
        for (s32 i = 0; i < 16; i++) {
            /* Duel Runner names, then the character names */
            self->racerTime[i] = TextData_GetText(gTextData, runnerNameIds[i].file, runnerNameIds[i].group, runnerNameIds[i].index);
        }
    }
    for (s32 i = 0; i < 16; i++) {
        self->racerName[i] = TextData_GetText(gTextData, nameIds[i].file, nameIds[i].group, nameIds[i].index);
    }
}
}
#pragma cplusplus reset
