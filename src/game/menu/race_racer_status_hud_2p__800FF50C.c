/* game/menu/race_racer_status_hud_2p__800FF50C.c: RacerStatusHud2P_Create. Belongs to game/menu/race_racer_status_hud_2p.c, kept apart because its declarations differ from its neighbours'. */
/* 800FF50C size 0x40B4 proven: builds all parts from HUD resources */
#include "wb/menu.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma inline_depth(8)
#pragma use_lmw_stmw off
struct Anm;
/* every array has one entry per player */
typedef struct RacerStatusHud2P {
    void *faceTextures[8];      /* 0x000 */
    void *lifeTextures[8 * 4];  /* 0x020 */
    void *texturesA0[8];
    void *texturesC0[8];
    void *texturesE0[8];
    void *textures100[8];
    void *cardTexturesA[8][3];  /* 0x120 */
    void *cardTexturesB[8][6];  /* 0x180 */
    void *textures240[8];
    void *res[3];               /* 0x260 */
    void *faceModels[8];        /* 0x26C */
    void *rankModels[8];        /* 0x28C */
    void *lifeModels[8 * 4];     /* 0x2AC one per digit */
    void *setCountModels[8 * 3]; /* 0x32C one per set card */
    void *handCountModels[8 * 6]; /* 0x38C one per hand card */
    void *models44C[8];
    Anm *faceAnms[8 * 10];       /* 0x46C the first ones are the moods, 6 is the picture */
    Anm *lifeAnms[8 * 4];        /* 0x5AC */
    Anm *anms62C[8 * 2];
    void *faceBlends[8];        /* 0x66C */
    void *models68C[8];         /* 0x68C status icons, two rows */
    void *models6AC[8];
    void *models6CC[8];
    void *models6EC[8];
    void *models70C[8];
    void *models72C[8];
    void *models74C[8];
    void *models76C[8];
    void *models78C[8];
    void *models7AC[8];
    void *models7CC[8];
    void *models7EC[8];
    void *models80C[8];
    void *models82C[8];
    void *cardModelsA[8][3];    /* 0x84C */
    void *cardModelsB[8][6];    /* 0x8AC */
    void *models96C[8];
    Anm *anms98C[8][4];         /* 0x98C in all of these [0] is the basic animation */
    Anm *anmsA0C[8][4];
    Anm *anmsA8C[8][4];
    Anm *anmsB0C[8][4];
    Anm *anmsB8C[8][6];         /* two sets of three */
    Anm *anmsC4C[8][3];
    Anm *anmsCAC[8][2];
    Anm *anmsCEC[8][2];
    Anm *anmsD2C[8][2];
    Anm *anmsD6C[8][2];
    Anm *anmsDAC[8][2];
    Anm *anmsDEC[8][2];
    Anm *anmsE2C[8][2];
    Anm *anmsE6C[8][2];
    Anm *cardAnmsA[8][3][2];    /* 0xEAC */
    Anm *cardAnmsB[8][6][2];    /* 0xF6C */
    Anm *anms10EC[8][5];
    s32 isActive;               /* 0x118C */
    s32 visible[8];             /* 0x1190 */
    s32 racer[8];               /* 0x11B0 */
    s32 faceBase[8];            /* 0x11D0 first picture of the character */
    s32 mood[8];                /* 0x11F0 */
    s32 unk1210[8];
    s32 rank[8];                /* 0x1230 -1: not shown */
    s32 setCount[8];
    s32 handCount[8];
    s32 unk1290[8];
    s32 state12B0[8];           /* status icons: 0 hidden, else the running animation */
    s32 state12D0[8];
    s32 state12F0[8];
    s32 state1310[8];
    s32 state1330[8];
    s32 state1350[8];
    s32 state1370[8];
    s32 state1390[8];
    s32 state13B0[8];
    s32 state13D0[8];
    s32 state13F0[8];
    s32 state1410[8];
    s32 state1430[8];
    s32 state1450[8];
    s32 cardVisibleA[8][3];     /* 0x1470 */
    s32 cardVisibleB[8][6];     /* 0x14D0 */
    s32 state1590[8];
    Vec3f facePos[8];           /* 0x15B0 */
    Vec3f lifePos[8 * 4];        /* 0x1610 */
    Vec3f setCountPos[8 * 3];    /* 0x1790 */
    Vec3f handCountPos[8 * 6];   /* 0x18B0 */
    Vec3f statusPos[8];         /* 0x1AF0 */
    Vec3f cardPosA[8][3];       /* 0x1B50 */
    Vec3f cardPosB[8][6];       /* 0x1C70 */
    Vec3f scale;                /* 0x1EB0 */
} RacerStatusHud2P;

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

extern const char lbl_80267C48[]; /* "g3d_resnode_ac.h" */
extern const char lbl_80267C2C[]; /* "%s::%s: Object not valid." */
extern const char lbl_803B11B0[8]; /* "ResNode" */
extern const char lbl_803B1708[4]; /* "ref" */
extern Vec3f gRaceHudScale;
extern s32 gRaceHudWideOffset;
extern void *g_sceneManager;
extern "C" {
void *RaceResource_GetRaceGuiFile(RaceFiles *self, s32 file);
u32 RaceResource_GetRaceGuiFileSize(RaceFiles *self, s32 file);
void *RaceResource_GetRaceGuiTexture(RaceFiles *self);
void *operator_new(u32 size, s32 heap);
void *operator_new_array(u32 size, s32 heap);
void *memcpy(void *dst, const void *src, u32 size);
void *G3dResource_ctor(void *self, void *file);
void *Model_ctorFile(void *self, void *file, s32 index);
void *Model_dtor(void *self, s32 mode);
void Model_BindAllTextures(void *model, void *texture);
void Model_ClearOutlineIds(void *model);
s32 Model_FindNode(void *model, const char *name, ResNode *node);
Anm *Anm_ctorName(void *self, void *res, void *model, s32 kind, const char *name, s32 loop);
void Anm_SetRate(Anm *anm, f32 rate);
void *AnmBlend_ctor(void *self, void *model, s32 kind, s32 count);
void *SceneManager_GetLayer(void *self, s32 layer);
void SceneLayer_GetViewport(void *self, s32 *x, s32 *y, s32 *width, s32 *height);
void Panic__Q24nw4r2dbFPCciPCce(const char *file, s32 line, const char *format, ...);

}
static inline ResNodeData *ResNode_Ref(ResNode *node) {
    if (node->data == NULL) {
        Panic__Q24nw4r2dbFPCciPCce(lbl_80267C48, 44, lbl_80267C2C, lbl_803B11B0, lbl_803B1708);
    }
    return node->data;
}

static inline Vec3f *ResNode_GetTranslate(ResNode *node) {
    return &ResNode_Ref(node)->trans;
}

static inline void RacerStatusHud2P_SetScale(RacerStatusHud2P *self, Vec3f scale) {
    self->scale.x = scale.x;
    self->scale.y = scale.y;
    self->scale.z = scale.z;
}

/* a model from a file that several models share */
#define CREATE_MODEL(place, source, index)                                        \
    model = operator_new(0x34, 1);                                                \
    if (model != NULL) {                                                          \
        model = Model_ctorFile(model, source, index);                             \
    }                                                                             \
    (place) = model;                                                              \
    Model_BindAllTextures(place, RaceResource_GetRaceGuiTexture(files));          \
    Model_ClearOutlineIds(place)

/* the same, with an own copy of the file */
#define COPY_MODEL(place, copy, index)                                            \
    (copy) = operator_new_array(size, 1);                                         \
    memcpy(copy, file, size);                                                     \
    CREATE_MODEL(place, copy, index)

#define LOAD_FILE(number)                                                         \
    file = RaceResource_GetRaceGuiFile(files, number);                            \
    size = RaceResource_GetRaceGuiFileSize(files, number)

#define NEW_ANM(res, model, kind, name, loop)                                     \
    anm = operator_new(0x28, 1);                                                  \
    if (anm != NULL) {                                                            \
        anm = Anm_ctorName(anm, res, model, kind, name, loop);                    \
    }

/* one set of status icons: a model and its animations for each player */
#define CREATE_STATUS(models, copies, index)                                      \
    for (s32 i = 0; i < 8; i++) {                                                     \
        CREATE_MODEL(self->models[i], self->copies[i], index);                    \
    }

#define CREATE_STATUS_ANMS(anms, count, models, kinds, names)                     \
    for (s32 i = 0; i < 8; i++) {                                                     \
        for (k = 0; k < count; k++) {                                             \
            NEW_ANM(self->res[1], self->models[i], kinds[k], names[k], 1)         \
            self->anms[i][k] = (Anm *)anm;                                        \
        }                                                                         \
    }

/* the layout model gives a place; it is moved for the wide screen */
#define FIND_PLACE(pos, nodeName)                                                 \
    if (Model_FindNode(layouts[0], nodeName, &node)) {                                \
        trans = ResNode_GetTranslate(&node);                                      \
        (pos).x = trans->x;                                                       \
        (pos).y = trans->y;                                                       \
        (pos).z = trans->z;                                                       \
        (pos).x = (f32)(center + side * gRaceHudWideOffset) + self->scale.x * ((pos).x - (f32)center); \
    }

#define LOAD_LAYOUT(number)                                                       \
    file = RaceResource_GetRaceGuiFile(files, number);                            \
    layouts[0] = operator_new(0x34, 1);                                               \
    if (layouts[0] != NULL) {                                                         \
        layouts[0] = Model_ctorFile(layouts[0], file, 0);                                 \
    }

/* Loads the race status display for one or two views: faces, ranks, life digits, set cards, hand cards and all
 * status effects for eight racers, with their animations and places. files gives access to the race GUI files. */
extern "C" void RacerStatusHud2P_Create(RacerStatusHud2P *self, RaceFiles *files) {
    /* ...Kind = animation type for each name in the ...Name lists below */
    s32 faceKind[10] = {2, 2, 2, 2, 2, 0, 4, 2, 2, 2};
    s32 lifeKind[1] = {4};
    s32 kind62C[2] = {2, 4};
    s32 hitKind[4] = {0, 2, 2, 2};
    s32 magicKind[4] = {0, 2, 2, 2};
    s32 downKind[6] = {0, 2, 4, 0, 2, 4};
    s32 down2Kind[3] = {0, 2, 2};
    s32 summonKind[2] = {0, 2};
    s32 attackKind[2] = {0, 2};
    s32 crashKind[2] = {0, 2};
    s32 readyKind[5] = {0, 2, 2, 2, 4};
    /* names of the animations */
    char faceName[10][0x10] = {"Stwin_1P", "Stwin_2P", "Stwin_3P", "Stwin_4P", "Stwin_com", "Stwin_x80", "Stwin_fp", "StwinEff_a", "StwinEff_b", "StwinEff_c"};
    char lifeName[1][0x10] = {"b02_02"};
    char name62C[2][0x10] = {"k03_01", "k03_01"};
    char hitNameA[4][0x10] = {"hit01_01", "hit01_01", "hit01_02", "hit01_03"};
    char hitNameB[4][0x10] = {"hit01_04", "hit01_04", "hit01_05", "hit01_06"};
    char magicNameA[4][0x10] = {"mag_a01_01", "mag_a01_01", "mag_a01_02", "mag_a01_03"};
    char magicNameB[4][0x10] = {"mag_a02_01", "mag_a02_01", "mag_a02_02", "mag_a02_03"};
    char downName[6][0x10] = {"up_dw01_02", "up_dw01_02", "up_dw01_02", "up_dw01_01", "up_dw01_01", "up_dw01_01"};
    char down2Name[3][0x10] = {"up_dw02_01", "up_dw02_01", "up_dw02_02"};
    char summonNameA[2][0x10] = {"summon01_01", "summon01_01"};
    char summonNameB[2][0x10] = {"summon04_01", "summon04_01"};
    char summonNameC[2][0x10] = {"summon01_01", "summon01_01"};
    char summonNameD[2][0x10] = {"summon03_01", "summon03_01"};
    char attackNameA[2][0x10] = {"attack01_01", "attack01_01"};
    char attackNameB[2][0x10] = {"attack01_01", "magic01_01"};
    char attackNameC[2][0x10] = {"attack01_01", "trap01_01"};
    char crashNameA[2][0x10] = {"Crash01_01", "Crash01_01"};
    char crashNameB[2][0x10] = {"Crash01_02", "Crash01_01"};
    char readyName[5][0x10] = {"a00_01", "a00_01", "a00_02", "a00_03", "a01_05"};
    /* names of the nodes that give the places, one row per racer */
    char faceNode[8][0x10] = {"Model1", "Model6", "Model11", "Model16", "Model21", "Model26", "Model31", "Model36"};
    char lifeNode[8][4][0x10] = {
        {"Model2", "Model3", "Model4", "Model5"},
        {"Model7", "Model8", "Model9", "Model10"},
        {"Model12", "Model13", "Model14", "Model15"},
        {"Model17", "Model18", "Model19", "Model20"},
        {"Model22", "Model23", "Model24", "Model25"},
        {"Model27", "Model28", "Model29", "Model30"},
        {"Model32", "Model33", "Model34", "Model35"},
        {"Model37", "Model38", "Model39", "Model40"},
    };
    char setCountNode[8][3][0x10] = {
        {"Model41", "Model42", "Model43"},
        {"Model50", "Model51", "Model52"},
        {"Model59", "Model60", "Model61"},
        {"Model68", "Model69", "Model70"},
        {"Model77", "Model78", "Model79"},
        {"Model86", "Model87", "Model88"},
        {"Model95", "Model96", "Model97"},
        {"Model104", "Model105", "Model106"},
    };
    char handCountNode[8][6][0x10] = {
        {"Model44", "Model45", "Model46", "Model47", "Model48", "Model49"},
        {"Model53", "Model54", "Model55", "Model56", "Model57", "Model58"},
        {"Model62", "Model63", "Model64", "Model65", "Model66", "Model67"},
        {"Model71", "Model72", "Model73", "Model74", "Model75", "Model76"},
        {"Model80", "Model81", "Model82", "Model83", "Model84", "Model85"},
        {"Model89", "Model90", "Model91", "Model92", "Model93", "Model94"},
        {"Model98", "Model99", "Model100", "Model101", "Model102", "Model103"},
        {"Model107", "Model108", "Model109", "Model110", "Model111", "Model112"},
    };
    char statusNode[8][0x10] = {"Model1", "Model6", "Model11", "Model16", "Model21", "Model26", "Model31", "Model36"};
    char cardNodeA[8][3][0x10] = {
        {"Model41", "Model42", "Model43"},
        {"Model50", "Model51", "Model52"},
        {"Model59", "Model60", "Model61"},
        {"Model68", "Model69", "Model70"},
        {"Model77", "Model78", "Model79"},
        {"Model86", "Model87", "Model88"},
        {"Model95", "Model96", "Model97"},
        {"Model104", "Model105", "Model106"},
    };
    char cardNodeB[8][6][0x10] = {
        {"Model44", "Model45", "Model46", "Model47", "Model48", "Model49"},
        {"Model53", "Model54", "Model55", "Model56", "Model57", "Model58"},
        {"Model62", "Model63", "Model64", "Model65", "Model66", "Model67"},
        {"Model71", "Model72", "Model73", "Model74", "Model75", "Model76"},
        {"Model80", "Model81", "Model82", "Model83", "Model84", "Model85"},
        {"Model89", "Model90", "Model91", "Model92", "Model93", "Model94"},
        {"Model98", "Model99", "Model100", "Model101", "Model102", "Model103"},
        {"Model107", "Model108", "Model109", "Model110", "Model111", "Model112"},
    };
    void *file;
    u32 size;
    void *res;
    void *model;
    void *anm;
    Vec3f *trans;
    s32 x, y, width, height;
    ResNode node;
    s32 index;
    s32 player;
    s32 i, j, k;
    s32 loop;

    /* three resources with animations (GUI files 54, 55 and 15) */
    file = RaceResource_GetRaceGuiFile(files, 54);
    res = operator_new(4, 1);
    if (res != NULL) {
        res = G3dResource_ctor(res, file);
    }
    self->res[0] = res;

    file = RaceResource_GetRaceGuiFile(files, 55);
    res = operator_new(4, 1);
    if (res != NULL) {
        res = G3dResource_ctor(res, file);
    }
    self->res[1] = res;

    file = RaceResource_GetRaceGuiFile(files, 15);
    res = operator_new(4, 1);
    if (res != NULL) {
        res = G3dResource_ctor(res, file);
    }
    self->res[2] = res;

    /* faces: each racer gets an own copy of the model file, with 10 animations */
    LOAD_FILE(43);
    for (s32 i = 0; i < 8; i++) {
        COPY_MODEL(self->faceModels[i], self->faceTextures[i], 0);
    }
    for (player = 0; player < 8; player++) {
        for (k = 0; k < 10; k++) {
            loop = 1;
            index = k + player * 10;
            if (k == 7 || k == 8 || k == 9 || (u32)k <= 4) {
                loop = 0;
            }
            NEW_ANM(self->res[2], self->faceModels[player], faceKind[k], faceName[k], loop)
            self->faceAnms[index] = (Anm *)anm;
            /* this animation stands still; it is probably used to pick a picture by its frame */
            if (k == 6) {
                Anm_SetRate(self->faceAnms[index], 0.0f);
            }
        }
        anm = operator_new(0x24, 1);
        if (anm != NULL) {
            /* object that blends two animations */
            anm = AnmBlend_ctor(anm, self->faceModels[player], 2, 2);
        }
        self->faceBlends[player] = anm;
    }

    /* rank pictures */
    file = RaceResource_GetRaceGuiFile(files, 44);
    for (s32 i = 0; i < 8; i++) {
        CREATE_MODEL(self->rankModels[i], file, 0);
    }

    /* four life digits per racer; the frame of the animation is the digit */
    LOAD_FILE(3);
    for (s32 i = 0; i < 8 * 4; i++) {
        COPY_MODEL(self->lifeModels[i], self->lifeTextures[i], 0);
    }
    for (s32 i = 0; i < 8; i++) {
        for (j = 0; j < 4; j++) {
            for (s32 k = 0; k < 1; k++) {
                s32 index = (i * 4 + j) * 1 + k;

                NEW_ANM(self->res[2], self->lifeModels[i * 4 + j], lifeKind[k], lifeName[k], 1)
                self->lifeAnms[index] = (Anm *)anm;
                if (k == 0) {
                    Anm_SetRate(self->lifeAnms[index], 0.0f);
                }
            }
        }
    }

    /* small pictures for the set cards (3) and the hand cards (6) */
    file = RaceResource_GetRaceGuiFile(files, 45);
    for (s32 i = 0; i < 8 * 3; i++) {
        CREATE_MODEL(self->setCountModels[i], file, 0);
    }
    file = RaceResource_GetRaceGuiFile(files, 46);
    for (s32 i = 0; i < 8 * 6; i++) {
        CREATE_MODEL(self->handCountModels[i], file, 0);
    }

    /* result label (RETIRE or Finish), picked by the frame */
    file = RaceResource_GetRaceGuiFile(files, 47);
    for (s32 i = 0; i < 8; i++) {
        CREATE_MODEL(self->models44C[i], file, 0);
    }
    for (i = 0; i < 8; i++) {
        for (s32 j = 0; j < 2; j++) {
            s32 index = j + i * 2;

            NEW_ANM(self->res[0], self->models44C[i], kind62C[j], name62C[j], 1)
            self->anms62C[index] = (Anm *)anm;
            if ((u32)j <= 1) {
                Anm_SetRate(self->anms62C[index], 0.0f);
            }
        }
    }

    /* status effects for each racer: hits, magic lights, status up and down, summon, attack, trap, crash */
    LOAD_FILE(49);
    for (s32 i = 0; i < 8; i++) {
        COPY_MODEL(self->models68C[i], self->texturesC0[i], 0);
    }
    CREATE_STATUS_ANMS(anms98C, 4, models68C, hitKind, hitNameA)
    LOAD_FILE(49);
    for (s32 i = 0; i < 8; i++) {
        COPY_MODEL(self->models6AC[i], self->texturesE0[i], 0);
    }
    CREATE_STATUS_ANMS(anmsA0C, 4, models6AC, hitKind, hitNameB)
    LOAD_FILE(48);
    for (s32 i = 0; i < 8; i++) {
        COPY_MODEL(self->models6CC[i], self->texturesA0[i], 1);
    }
    CREATE_STATUS_ANMS(anmsA8C, 4, models6CC, magicKind, magicNameA)
    CREATE_STATUS(models6EC, texturesA0, 2)
    CREATE_STATUS_ANMS(anmsB0C, 4, models6EC, magicKind, magicNameB)
    CREATE_STATUS(models70C, texturesA0, 9)
    CREATE_STATUS_ANMS(anmsB8C, 6, models70C, downKind, downName)
    CREATE_STATUS(models72C, texturesA0, 10)
    CREATE_STATUS_ANMS(anmsC4C, 3, models72C, down2Kind, down2Name)
    CREATE_STATUS(models74C, texturesA0, 4)
    CREATE_STATUS_ANMS(anmsCAC, 2, models74C, summonKind, summonNameA)
    CREATE_STATUS(models76C, texturesA0, 7)
    CREATE_STATUS_ANMS(anmsCEC, 2, models76C, summonKind, summonNameB)
    CREATE_STATUS(models78C, texturesA0, 5)
    CREATE_STATUS_ANMS(anmsD2C, 2, models78C, summonKind, summonNameC)
    CREATE_STATUS(models7AC, texturesA0, 6)
    CREATE_STATUS_ANMS(anmsD6C, 2, models7AC, summonKind, summonNameD)
    CREATE_STATUS(models7CC, texturesA0, 0)
    CREATE_STATUS_ANMS(anmsDAC, 2, models7CC, attackKind, attackNameA)
    CREATE_STATUS(models7EC, texturesA0, 3)
    CREATE_STATUS_ANMS(anmsDEC, 2, models7EC, attackKind, attackNameB)
    CREATE_STATUS(models80C, texturesA0, 8)
    CREATE_STATUS_ANMS(anmsE2C, 2, models80C, attackKind, attackNameC)
    LOAD_FILE(50);
    for (s32 i = 0; i < 8; i++) {
        COPY_MODEL(self->models82C[i], self->textures100[i], 0);
    }
    CREATE_STATUS_ANMS(anmsE6C, 2, models82C, crashKind, crashNameA)

    LOAD_FILE(50);
    for (i = 0; i < 8; i++) {
        for (s32 j = 0; j < 3; j++) {
            /* effect over each set card, then over each hand card */
            COPY_MODEL(self->cardModelsA[i][j], self->cardTexturesA[i][j], 0);
        }
    }
    for (i = 0; i < 8; i++) {
        for (s32 j = 0; j < 3; j++) {
            for (k = 0; k < 2; k++) {
                NEW_ANM(self->res[1], self->cardModelsA[i][j], crashKind[k], crashNameB[k], 1)
                self->cardAnmsA[i][j][k] = (Anm *)anm;
            }
        }
    }
    LOAD_FILE(50);
    for (i = 0; i < 8; i++) {
        for (s32 j = 0; j < 6; j++) {
            COPY_MODEL(self->cardModelsB[i][j], self->cardTexturesB[i][j], 0);
        }
    }
    for (i = 0; i < 8; i++) {
        for (s32 j = 0; j < 6; j++) {
            for (k = 0; k < 2; k++) {
                NEW_ANM(self->res[1], self->cardModelsB[i][j], crashKind[k], crashNameB[k], 1)
                self->cardAnmsB[i][j][k] = (Anm *)anm;
            }
        }
    }

    /* picture of the used card with its frames */
    LOAD_FILE(5);
    for (s32 i = 0; i < 8; i++) {
        COPY_MODEL(self->models96C[i], self->textures240[i], 0);
    }
    for (s32 i = 0; i < 8; i++) {
        for (j = 0; j < 5; j++) {
            if (j == 4) {
                NEW_ANM(self->res[2], self->models96C[i], readyKind[j], readyName[j], 1)
                self->anms10EC[i][j] = (Anm *)anm;
                Anm_SetRate(self->anms10EC[i][j], 0.0f);
            } else {
                NEW_ANM(self->res[1], self->models96C[i], readyKind[j], readyName[j], 1)
                self->anms10EC[i][j] = (Anm *)anm;
            }
        }
    }

    RacerStatusHud2P_SetScale(self, gRaceHudScale);
    /* used for the wide screen: with one player the display moves to the left edge */
    s32 side = files->playerCount < 2 ? -1 : 0;
    SceneLayer_GetViewport(SceneManager_GetLayer(g_sceneManager, 18), &x, &y, &width, &height);
    s32 center = (x + width) / 2;

    {
    void *layouts[1];
    /* layout model 56: places of face, life, set cards and hand cards */
    LOAD_LAYOUT(56)
    node.data = NULL;
    for (s32 i = 0; i < 8; i++) {
        FIND_PLACE(self->facePos[i], faceNode[i])
    }
    for (s32 i = 0; i < 8; i++) {
        for (j = 0; j < 4; j++) {
            FIND_PLACE(self->lifePos[i * 4 + j], lifeNode[i][j])
        }
    }
    for (s32 i = 0; i < 8; i++) {
        for (j = 0; j < 3; j++) {
            FIND_PLACE(self->setCountPos[i * 3 + j], setCountNode[i][j])
        }
    }
    for (s32 i = 0; i < 8; i++) {
        for (j = 0; j < 6; j++) {
            FIND_PLACE(self->handCountPos[i * 6 + j], handCountNode[i][j])
        }
    }
    if (layouts[0] != NULL) {
        Model_dtor(layouts[0], 1);
    }

    }
    {
    void *layouts[1];
    /* layout model 57: places of the effects */
    LOAD_LAYOUT(57)
    for (s32 i = 0; i < 8; i++) {
        FIND_PLACE(self->statusPos[i], statusNode[i])
    }
    for (s32 i = 0; i < 8; i++) {
        for (j = 0; j < 3; j++) {
            FIND_PLACE(self->cardPosA[i][j], cardNodeA[i][j])
        }
    }
    for (s32 i = 0; i < 8; i++) {
        for (j = 0; j < 6; j++) {
            FIND_PLACE(self->cardPosB[i][j], cardNodeB[i][j])
        }
    }
    if (layouts[0] != NULL) {
        Model_dtor(layouts[0], 1);
    }
    }
}
#pragma cplusplus reset
