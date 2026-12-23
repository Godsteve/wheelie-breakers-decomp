/* game/race1/race_race_resource__800491C8.c: RaceResource_dtor. Belongs to game/race1/race_race_resource.c, kept apart because its declarations differ from its neighbours'. */
/* 800491C8 size 0x6F4 tested: frees every loaded file and gBikeParams | live: off at leaving: files not freed */
#include "wb/race1.h"

#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
typedef struct RaceResourceView {
    s32 state;                     /* 0x0 5 = loaded */
    void *bikeModel[2][8];         /* 0x4 [detail][entry] */
    void *bikeTextureFile[2][8];   /* 0x44 */
    void *riderModel[2][8];        /* 0x84 */
    void *riderTextureFile[2][8];  /* 0xC4 */
    void *stageModel;              /* 0x104 */
    void *stageSky;                /* 0x108 */
    void *stagePos;                /* 0x10C */
    void *stageArea;               /* 0x110 */
    void *stageInfo;               /* 0x114 */
    void *stageCam;                /* 0x118 */
    void *raceGui[100];            /* 0x11C */
    void *monsterModel[2][32];     /* 0x2AC [detail][card] */
    void *monsterTextureFile[2][32]; /* 0x3AC */
    void *bikeShadow;              /* 0x4AC */
    void *drawPointModel;          /* 0x4B0 */
    void *actionPointModel;        /* 0x4B4 */
    void *introBase;               /* 0x4B8 */
    void *chrStartCam;             /* 0x4BC */
    void *startCam;                /* 0x4C0 */
    void *goalLine;                /* 0x4C4 */
    void *summonCam;               /* 0x4C8 */
    void *lensFlare;               /* 0x4CC */
    void *stageHit;                /* 0x4D0 */
    void *stagePath;               /* 0x4D4 */
    void *stageAiPath;             /* 0x4D8 */
    void *stageOutline[2];         /* 0x4DC */
    void *bikeParamText[8];        /* 0x4E4 */
    void *monsterArchive;          /* 0x504 */
    void *raceGuiArchive;          /* 0x508 */
    void *effectArchive;           /* 0x50C */
    void *raceCommonArchive;       /* 0x510 */
    void *stageCommonArchive;      /* 0x514 */
    void **effectFiles;            /* 0x518 three files per effect */
    void **effectHandles;          /* 0x51C one per effect */
    s32 effectFileCount;           /* 0x520 */
    s16 cardEffectIndex[12];       /* 0x524 */
    void **modelEffects;           /* 0x53C */
    s32 modelEffectCount;          /* 0x540 */
    void *effectList;              /* 0x544 EffectList */
    void *monsterInfo;             /* 0x548 MonsterInfo */
    void *tutorialData;            /* 0x54C TutorialData */
    void *aiCardReq;               /* 0x550 */
    void *aiCardNG[3];             /* 0x554 */
    void *aiCardPriority[7];       /* 0x560 */
    s32 aiCardProfile[7];          /* 0x57C */
    void *aiDifficult;             /* 0x598 */
    void *unk59C;                  /* 0x59C file */
    void *bikeTexture[2][8];       /* 0x5A0 G3dResource */
    void *riderTexture[2][8];      /* 0x5E0 G3dResource */
    void *monsterTexture[2][32];   /* 0x620 G3dResource */
    void *raceGuiTexture;          /* 0x720 G3dResource */
    u8 unk724[3];
    u8 useDebugFiles;              /* 0x727 */
    u8 lightStage;                 /* 0x728 */
    u8 solidVersion;               /* 0x729 */
    u8 unk72A[2];
    s32 gameMode;                  /* 0x72C */
    u8 unk730[0x90];
    s32 maxMonsterSize[2];         /* 0x7C0 */
} RaceResourceView;
extern void *gBikeParams[8];
extern void *g_effectManager;
extern void *g_fileManager;
void *File_dtor(void *file, s16 del);
void *G3dResource_dtor(void *res, s16 del);
void *BikeParam_dtor(void *param, s16 del);
void *EffectList_dtor(void *list, s16 del);
void *MonsterInfo_dtor(void *info, s16 del);
void *TutorialData_dtor(void *data, s16 del);
s16 EffectList_GetEffectCount(void *list);
void EffectManager_UnloadFile(void *manager, s32 handle);
void FileManager_ClearArchives(void *manager);
void operator_delete_array(void *memory);
void __dl__FPv(void *memory);

#define SAFE_DELETE(dtor, p) \
    if ((p) != NULL) {       \
        dtor(p, 1);          \
        (p) = NULL;          \
    }
#define SAFE_DELETE_ARRAY(p)      \
    if ((p) != NULL) {            \
        operator_delete_array(p); \
        (p) = NULL;               \
    }

/* Destructor of the store for the race files: frees every file, texture and list. The object itself is freed
 * when del is above 0. */
void *RaceResource_dtor(RaceResourceView *self, s16 del) {
    if (self != NULL) {
        {
            s32 i;
            s32 j;

            /* Bikes, riders and bike settings of eight racers. */
            for (i = 0; i < 8; i++) {
                for (j = 0; j < 2; j++) {
                    SAFE_DELETE(File_dtor, self->bikeModel[j][i]);
                    SAFE_DELETE(File_dtor, self->bikeTextureFile[j][i]);
                    SAFE_DELETE(File_dtor, self->riderModel[j][i]);
                    SAFE_DELETE(File_dtor, self->riderTextureFile[j][i]);
                    SAFE_DELETE(G3dResource_dtor, self->bikeTexture[j][i]);
                    SAFE_DELETE(G3dResource_dtor, self->riderTexture[j][i]);
                }
                SAFE_DELETE(File_dtor, self->bikeParamText[i]);
                SAFE_DELETE(BikeParam_dtor, gBikeParams[i]);
            }
        }
        /* Files of the course. */
        SAFE_DELETE(File_dtor, self->stageModel);
        SAFE_DELETE(File_dtor, self->stageSky);
        SAFE_DELETE(File_dtor, self->stagePos);
        SAFE_DELETE(File_dtor, self->stageArea);
        SAFE_DELETE(File_dtor, self->stageInfo);
        SAFE_DELETE(File_dtor, self->stageCam);
        {
            s32 i;

            /* Files of the race display. */
            for (i = 0; i < 100; i++) {
                SAFE_DELETE(File_dtor, self->raceGui[i]);
            }
        }
        SAFE_DELETE(File_dtor, self->stageHit);
        {
            s32 i;
            s32 j;

            /* Monsters. */
            for (i = 0; i < 32; i++) {
                for (j = 0; j < 2; j++) {
                    SAFE_DELETE(File_dtor, self->monsterModel[j][i]);
                    SAFE_DELETE(File_dtor, self->monsterTextureFile[j][i]);
                    SAFE_DELETE(G3dResource_dtor, self->monsterTexture[j][i]);
                }
            }
        }
        SAFE_DELETE(File_dtor, self->stagePath);
        SAFE_DELETE(File_dtor, self->stageAiPath);
        {
            s32 i;

            for (i = 0; i < 2; i++) {
                SAFE_DELETE(File_dtor, self->stageOutline[i]);
            }
        }
        /* Common models and cameras. */
        SAFE_DELETE(File_dtor, self->bikeShadow);
        SAFE_DELETE(File_dtor, self->drawPointModel);
        SAFE_DELETE(File_dtor, self->actionPointModel);
        SAFE_DELETE(File_dtor, self->introBase);
        SAFE_DELETE(File_dtor, self->chrStartCam);
        SAFE_DELETE(File_dtor, self->startCam);
        SAFE_DELETE(File_dtor, self->goalLine);
        SAFE_DELETE(File_dtor, self->summonCam);
        SAFE_DELETE(File_dtor, self->lensFlare);
        {
            s32 i;

            /* Effect files; the effects must also be taken out of the effect manager. */
            for (i = 0; i < self->effectFileCount; i++) {
                SAFE_DELETE(File_dtor, self->effectFiles[i]);
            }
        }
        if (self->effectFiles != NULL) {
            __dl__FPv(self->effectFiles);
            self->effectFiles = NULL;
        }
        {
            s32 effectCount = EffectList_GetEffectCount(self->effectList);

            {
                s32 i;

                for (i = 0; i < effectCount; i++) {
                    EffectManager_UnloadFile(g_effectManager, self->effectHandles[i]);
                }
            }
        }
        SAFE_DELETE_ARRAY(self->effectHandles);
        {
            s32 i;

            /* Models used by effects. */
            for (i = 0; i < self->modelEffectCount; i++) {
                SAFE_DELETE(File_dtor, self->modelEffects[i]);
            }
        }
        SAFE_DELETE_ARRAY(self->modelEffects);
        SAFE_DELETE(File_dtor, self->unk59C);
        /* The archives, which are then taken off the list of the file manager. */
        SAFE_DELETE(File_dtor, self->monsterArchive);
        SAFE_DELETE(File_dtor, self->raceGuiArchive);
        SAFE_DELETE(File_dtor, self->effectArchive);
        SAFE_DELETE(File_dtor, self->raceCommonArchive);
        SAFE_DELETE(File_dtor, self->stageCommonArchive);
        FileManager_ClearArchives(g_fileManager);
        SAFE_DELETE(G3dResource_dtor, self->raceGuiTexture);
        /* Tables and the card data of the computer racers. */
        SAFE_DELETE(EffectList_dtor, self->effectList);
        SAFE_DELETE(MonsterInfo_dtor, self->monsterInfo);
        SAFE_DELETE(TutorialData_dtor, self->tutorialData);
        SAFE_DELETE(File_dtor, self->aiCardReq);
        {
            s32 i;

            for (i = 0; i < 3; i++) {
                SAFE_DELETE(File_dtor, self->aiCardNG[i]);
            }
        }
        {
            s32 i;

            for (i = 0; i < 7; i++) {
                SAFE_DELETE(File_dtor, self->aiCardPriority[i]);
            }
        }
        SAFE_DELETE(File_dtor, self->aiDifficult);
        if (del > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}
