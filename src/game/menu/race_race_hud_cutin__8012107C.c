/* game/menu/race_race_hud_cutin__8012107C.c: RaceCutinHud_Create. Belongs to game/menu/race_race_hud_cutin.c, kept apart because its declarations differ from its neighbours'. */
/* 8012107C size 0x6D8 proven: for up to 2 views, anims chr_in_out, chr_out, mc */
#include "wb/menu.h"

#pragma dont_inline off
#pragma inline_depth(8)
#pragma always_inline on
#pragma cplusplus on
extern "C" {
/* the pictures that slide in when a character speaks during a race */
typedef struct RaceCutinHud {
    void *mcFile;                   /* 0x00 own copy of the model file of the announcer */
    void *characterFile;            /* 0x04 the same for the characters */
    void *animResource;             /* 0x08 */
    void *textureResource;          /* 0x0C */
    void *mcModel;                  /* 0x10 */
    void *modelSets[2][2];          /* 0x14 two models for each side, they share the characters */
    void *characterModels[2];       /* 0x24 the one in use */
    void *mcAnims[4];               /* 0x2C */
    void *characterAnims[10];       /* 0x3C five for each side: in (2), out (2), picture */
    s32 isTwoPlayers;               /* 0x64 */
    s32 loaded;                     /* 0x68 */
    s32 mcState;                    /* 0x6C */
    s32 characterState[2];          /* 0x70 0 hidden, 1 coming, 2 leaving, 3 speaking */
    Vec3f mcPos;                    /* 0x78 */
    Vec3f characterPos;             /* 0x84 */
    Vec3f scale;                    /* 0x90 */
} RaceCutinHud;

/* nw4r::g3d::ResNode: a checked pointer to one node of a model file */
typedef struct ResNodeData {
    u8 unk00[0x38];
    Vec3f translate;            /* 0x38 */
} ResNodeData;
typedef ResNodeData *ResNode;

typedef struct RaceFiles {
    u8 unk0[0x73C];
    s32 playerCount;            /* 0x73C */
} RaceFiles;

void Panic__Q24nw4r2dbFPCciPCce(const char *file, int line, const char *format, ...);
extern const char lbl_80267C2C[]; /* "%s::%s: Object not valid." */
extern const char lbl_80267C48[]; /* "g3d_resnode_ac.h" */
extern const char lbl_803B11B0[8]; /* "ResNode" */
extern const char lbl_803B1868[4]; /* name of the checked method */
extern Vec3f gRaceHudScale;
extern void *g_sceneManager;
void *RaceResource_GetRaceGuiFile(RaceFiles *self, s32 file);
u32 RaceResource_GetRaceGuiFileSize(RaceFiles *self, s32 file);
void *operator_new(u32 size, s32 heap);
void *operator_new_array(u32 size, s32 heap);
void *memcpy(void *dst, const void *src, u32 size);
void *G3dResource_ctor(void *self, void *file);
void *Model_ctorFile(void *self, void *file, s32 number);
void Model_dtor(void *self, s32 mode);
void Model_BindAllTextures(void *self, void *resource);
void Model_ClearOutlineIds(void *self);
s32 Model_FindNode(void *self, const char *name, ResNode *out);
void *Anm_ctorName(void *self, void *resource, void *model, s32 type, const char *name, s32 loop);
void Anm_SetRate(void *anm, f32 rate);
void *SceneManager_GetLayer(void *self, s32 layer);
void SceneLayer_GetViewport(void *self, s32 *x, s32 *y, s32 *width, s32 *height);

static inline ResNodeData *ResNode_ref(ResNode *self) {
    if (*self == NULL) {
        Panic__Q24nw4r2dbFPCciPCce(lbl_80267C48, 0x2C, lbl_80267C2C, lbl_803B11B0, lbl_803B1868);
    }
    return *self;
}

static inline void ResNode_GetTranslate(ResNode *self, Vec3f *out) {
    ResNodeData *data = ResNode_ref(self);

    out->x = data->translate.x;
    out->y = data->translate.y;
    out->z = data->translate.z;
}

static inline void *Resource_New(void *file) {
    void *resource = operator_new(4, 1);

    if (resource != NULL) {
        resource = G3dResource_ctor(resource, file);
    }
    return resource;
}

/* Builds the cut-in pictures of the announcer (mc) and of the characters. With two players there is one
 * character picture on each side, with one player only one. With more than two players there are no cut-ins. */
void RaceCutinHud_Create(RaceCutinHud *self, RaceFiles *files) {
    if (files->playerCount <= 2) {
        s32 mcTypes[4] = {0, 2, 0, 2};
        s32 characterTypes[5] = {0, 2, 0, 2, 4};
        /* names of the animations: with one player, and with two players */
        char mcNames[2][4][16] = {
            {"mc_in", "mc_in", "mc_out", "mc_out"},
            {"mc_in_2p", "mc_in", "mc_out_2p", "mc_out"},
        };
        char characterNames[2][2][5][16] = {
            {{"chr_in", "chr_in", "chr_out", "chr_out", "chr_in_out"}},
            {
                {"chr_in2", "chr_in", "chr_out2", "chr_out", "chr_in_out"},
                {"chr_in3", "chr_in", "chr_out3", "chr_out", "chr_in_out"},
            },
        };
        char mcNode[16] = "mc";
        char characterNode[16] = "chr";

        if (files->playerCount <= 1) {
            self->isTwoPlayers = 0;
        } else {
            self->isTwoPlayers = 1;
        }
        s32 k;
        s32 sideCount = self->isTwoPlayers + 1;

        /* the race screen files 95 to 99 belong to the cut-ins */
        self->animResource = Resource_New(RaceResource_GetRaceGuiFile(files, 97));
        self->textureResource = Resource_New(RaceResource_GetRaceGuiFile(files, 98));

        void *file = RaceResource_GetRaceGuiFile(files, 95);
        u32 size = RaceResource_GetRaceGuiFileSize(files, 95);
        /* work on an own copy of the model file */
        self->mcFile = operator_new_array(size, 1);
        memcpy(self->mcFile, file, size);
        void *mcModel = operator_new(0x34, 1);
        if (mcModel != NULL) {
            mcModel = Model_ctorFile(mcModel, self->mcFile, 0);
        }
        self->mcModel = mcModel;
        Model_BindAllTextures(self->mcModel, self->textureResource);
        Model_ClearOutlineIds(self->mcModel);
        for (s32 i = 0; i < 4; i++) {
            void *anm = operator_new(0x28, 1);
            if (anm != NULL) {
                anm = Anm_ctorName(anm, self->animResource, self->mcModel, mcTypes[i], mcNames[self->isTwoPlayers][i], 1);
            }
            self->mcAnims[i] = anm;
        }

        file = RaceResource_GetRaceGuiFile(files, 96);
        size = RaceResource_GetRaceGuiFileSize(files, 96);
        /* the same for the characters */
        self->characterFile = operator_new_array(size, 1);
        memcpy(self->characterFile, file, size);
        for (s32 i = 0; i < sideCount; i++) {
            /* two models for each side */
            for (k = 0; k < 2; k++) {
                void *model = operator_new(0x34, 1);
                if (model != NULL) {
                    model = Model_ctorFile(model, self->characterFile, k + i * 2);
                }
                self->modelSets[i][k] = model;
                Model_BindAllTextures(self->modelSets[i][k], self->textureResource);
                Model_ClearOutlineIds(self->modelSets[i][k]);
            }
        }
        for (s32 i = 0; i < sideCount; i++) {
            for (k = 0; k < 5; k++) {
                s32 index = k + i * 5;
                void *anm = operator_new(0x28, 1);
                if (anm != NULL) {
                    anm = Anm_ctorName(anm, self->animResource, self->modelSets[i][0], characterTypes[k], characterNames[self->isTwoPlayers][i][k], 0);
                }
                self->characterAnims[index] = anm;
                /* the last animation stands still; its frame probably chooses the picture */
                if (k == 4) {
                    Anm_SetRate(self->characterAnims[index], 0.0f);
                }
            }
        }

        Vec3f scale = gRaceHudScale;
        self->scale.x = scale.x;
        self->scale.y = scale.y;
        self->scale.z = scale.z;

        void *model;
        void *layoutFile;
        s32 x;
        s32 y;
        s32 width;
        s32 height;
        /* make the places narrower around the middle of the screen for widescreen */
        SceneLayer_GetViewport(SceneManager_GetLayer(g_sceneManager, 18), &x, &y, &width, &height);
        s32 center = (x + width) / 2;

        /* the last model only gives the places */
        layoutFile = RaceResource_GetRaceGuiFile(files, 99);
        model = operator_new(0x34, 1);
        if (model != NULL) {
            model = Model_ctorFile(model, layoutFile, 0);
        }
        ResNode node = NULL;
        if (Model_FindNode(model, mcNode, &node)) {
            ResNode_GetTranslate(&node, &self->mcPos);
            self->mcPos.x = self->scale.x * (self->mcPos.x - (f32)center) + (f32)center;
        }
        if (Model_FindNode(model, characterNode, &node)) {
            ResNode_GetTranslate(&node, &self->characterPos);
            self->characterPos.x = self->scale.x * (self->characterPos.x - (f32)center) + (f32)center;
        }
        if (model != NULL) {
            Model_dtor(model, 1);
        }
    }
}
}
#pragma cplusplus reset
