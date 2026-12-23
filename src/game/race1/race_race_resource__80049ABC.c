/* game/race1/race_race_resource__80049ABC.c: RaceResource_UpdateLoad. Belongs to game/race1/race_race_resource.c, kept apart because its declarations differ from its neighbours'. */
/* 80049ABC size 0x8F4 proven: load state machine 0..5 over all race archives */
#include "wb/race1.h"

#pragma cplusplus on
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
typedef struct GameDataView { u8 unk0[0x7B30]; void *loadingTask; } GameDataView;
extern "C" {
extern void *gFileDeleteTask;
extern void *g_effectManager;
extern void *gSoundManager;
extern GameDataView *gGameData;
extern const char sRaceResourceStrings[];
extern const char lbl_8024C900[12][10]; /* effect names of the cards */
s32 CFileDeleteTask_IsBusy(void *task); /* the name is the reverse: 1 while a file waits to be deleted */
void CNowLoadingTask_Hide(void *task);
s32 File_GetStatus(void *file);
void *File_GetData(void *file);
s32 File_GetSize(void *file);
void *operator_new(u32 size, s32 heap);
void *operator_new_array(u32 size, s32 heap);
void *G3dResource_ctor(void *res, void *data);
void *EffectList_ctor(void *list);
void EffectList_Load(void *list, const char *path);
s32 EffectList_IsReady(void *list);
s32 EffectList_IsBusy(void *list);
s16 EffectList_GetEffectCount(void *list);
s16 EffectList_FindIdByName(void *list, const char *name);
void *EffectManager_LoadFile(void *manager, void *data, s32 size, void *data2, s32 size2, void *data3);
s32 MonsterInfo_IsReady(void *info);
s32 MonsterInfo_IsBusy(void *info);
s32 TutorialData_IsLoading(void *data); /* the name is the reverse: 1 while the file is loading */
void TutorialData_Setup(void *data);
s32 SoundManager_IsGroupLoaded(void *manager);
void RaceResource_LoadArchives(RaceResourceView *self);
void RaceResource_UpdateArchiveLoad(RaceResourceView *self);

#define IsLoading(file) ((file) != NULL && File_GetStatus(file) != 0)

/* returns the data of an effect file and its size */
static inline void *OpenEffectFile(RaceResourceView *self, s32 index, s32 *size) {
    void *data = File_GetData(self->effectFiles[index]);

    *size = File_GetSize(self->effectFiles[index]);
    return data;
}

static inline void *CreateGuiTexture(RaceResourceView *self) {
    void *res = operator_new(4, 1);

    if (res != NULL) {
        res = G3dResource_ctor(res, File_GetData(self->raceGui[0]));
    }
    return res;
}

/* Runs the load steps one after another: effect list, archives, files. */
void RaceResource_UpdateLoad(RaceResourceView *self) {
    if (self->state == 1) {
        if (!CFileDeleteTask_IsBusy(gFileDeleteTask)) {
            void *list = operator_new(0x14, 1);

            if (list != NULL) {
                list = EffectList_ctor(list);
            }
            self->effectList = list;
            if (self->useDebugFiles) {
                EffectList_Load(self->effectList, sRaceResourceStrings);
            } else {
                EffectList_Load(self->effectList, sRaceResourceStrings + 0x1B);
            }
            self->state = 2;
        }
    } else if (self->state == 2) {
        if (self->effectList != NULL) {
            EffectList_IsReady(self->effectList);
            if (!EffectList_IsBusy(self->effectList)) {
                RaceResource_LoadArchives(self);
            }
        }
    } else if (self->state == 3) {
        RaceResource_UpdateArchiveLoad(self);
    } else if (self->state == 4) {
        s32 loading = 0;

        if (IsLoading(self->stageModel)) {
            loading = 1;
        }
        if (IsLoading(self->stageHit)) {
            loading = 1;
        }
        if (IsLoading(self->stageSky)) {
            loading = 1;
        }
        if (IsLoading(self->stagePos)) {
            loading = 1;
        }
        if (IsLoading(self->stagePath)) {
            loading = 1;
        }
        if (IsLoading(self->stageArea)) {
            loading = 1;
        }
        if (IsLoading(self->stageInfo)) {
            loading = 1;
        }
        if (IsLoading(self->stageCam)) {
            loading = 1;
        }
        for (s32 i = 0; i < 8; i++) {
            for (s32 j = 0; j < 2; j++) {
                if (IsLoading(self->bikeModel[j][i])) {
                    loading = 1;
                    break;
                }
                if (IsLoading(self->bikeTextureFile[j][i])) {
                    loading = 1;
                    break;
                }
                if (IsLoading(self->riderModel[j][i])) {
                    loading = 1;
                }
                /* asks the model file again, not the texture file */
                if (self->riderTextureFile[j][i] != NULL && File_GetStatus(self->riderModel[j][i]) != 0) {
                    loading = 1;
                }
            }
            if (IsLoading(self->bikeParamText[i])) {
                loading = 1;
                break;
            }
        }
        for (s32 i = 0; i < 100; i++) {
            if (IsLoading(self->raceGui[i])) {
                loading = 1;
                break;
            }
        }
        for (s32 i = 0; i < 32; i++) {
            for (s32 j = 0; j < 2; j++) {
                if (IsLoading(self->monsterModel[j][i])) {
                    loading = 1;
                    break;
                }
                if (IsLoading(self->monsterTextureFile[j][i])) {
                    loading = 1;
                    break;
                }
            }
        }
        if (IsLoading(self->stageAiPath)) {
            loading = 1;
        }
        for (s32 i = 0; i < 2; i++) {
            if (IsLoading(self->stageOutline[i])) {
                loading = 1;
            }
        }
        if (IsLoading(self->bikeShadow)) {
            loading = 1;
        }
        if (IsLoading(self->drawPointModel)) {
            loading = 1;
        }
        if (IsLoading(self->actionPointModel)) {
            loading = 1;
        }
        for (s32 i = 0; i < self->effectFileCount; i++) {
            if (IsLoading(self->effectFiles[i])) {
                loading = 1;
                break;
            }
        }
        for (s32 i = 0; i < self->modelEffectCount; i++) {
            if (IsLoading(self->modelEffects[i])) {
                loading = 1;
                break;
            }
        }
        if (self->monsterInfo != NULL) {
            MonsterInfo_IsReady(self->monsterInfo);
            if (MonsterInfo_IsBusy(self->monsterInfo)) {
                loading = 1;
            }
        }
        if (self->solidVersion) {
            if (IsLoading(self->introBase)) {
                loading = 1;
            }
            if (IsLoading(self->chrStartCam)) {
                loading = 1;
            }
        }
        if (IsLoading(self->startCam)) {
            loading = 1;
        }
        if (IsLoading(self->goalLine)) {
            loading = 1;
        }
        if (IsLoading(self->summonCam)) {
            loading = 1;
        }
        if (IsLoading(self->lensFlare)) {
            loading = 1;
        }
        if (self->tutorialData != NULL && TutorialData_IsLoading(self->tutorialData)) {
            loading = 1;
        }
        if (self->aiCardReq != NULL) {
            if (File_GetStatus(self->aiCardReq)) {
                loading = 1;
            }
            for (s32 i = 0; i < 3; i++) {
                if (File_GetStatus(self->aiCardNG[i])) {
                    loading = 1;
                }
            }
            for (s32 i = 0; i < 7; i++) {
                if (IsLoading(self->aiCardPriority[i])) {
                    loading = 1;
                    break;
                }
            }
            if (File_GetStatus(self->aiDifficult)) {
                loading = 1;
            }
        }
        if (!SoundManager_IsGroupLoaded(gSoundManager)) {
            loading = 1;
        }
        if (IsLoading(self->unk59C)) {
            loading = 1;
        }
        if (loading) {
            return;
        }
        self->state = 5;
        for (s32 i = 0; i < 2; i++) {
            if (self->bikeTexture[i][0] == NULL) {
                for (s32 j = 0; j < 8; j++) {
                    if (self->bikeTextureFile[i][j] != NULL) {
                        void *data = File_GetData(self->bikeTextureFile[i][j]);
                        void *res = operator_new(4, 1);

                        if (res != NULL) {
                            res = G3dResource_ctor(res, data);
                        }
                        self->bikeTexture[i][j] = res;
                    }
                    if (self->riderTextureFile[i][j] != NULL) {
                        void *data = File_GetData(self->riderTextureFile[i][j]);
                        void *res = operator_new(4, 1);

                        if (res != NULL) {
                            res = G3dResource_ctor(res, data);
                        }
                        self->riderTexture[i][j] = res;
                    }
                }
            }
        }
        for (s32 i = 0; i < 2; i++) {
            if (self->monsterTexture[i][0] == NULL) {
                for (s32 j = 0; j < 32; j++) {
                    if (self->monsterTextureFile[i][j] != NULL) {
                        void *data = File_GetData(self->monsterTextureFile[i][j]);
                        void *res = operator_new(4, 1);

                        if (res != NULL) {
                            res = G3dResource_ctor(res, data);
                        }
                        self->monsterTexture[i][j] = res;
                    }
                }
            }
            self->maxMonsterSize[i] = -1;
            for (s32 j = 0; j < 32; j++) {
                if (self->monsterModel[i][j] != NULL) {
                    s32 size = File_GetSize(self->monsterModel[i][j]);

                    if (size > self->maxMonsterSize[i]) {
                        self->maxMonsterSize[i] = size;
                    }
                }
            }
        }
        if (self->raceGui[0] != NULL) {
            self->raceGuiTexture = CreateGuiTexture(self);
        }
        {
            s32 effectCount = EffectList_GetEffectCount(self->effectList);

            self->effectHandles = (void **)operator_new_array(effectCount * sizeof(void *), 1);
            for (s32 i = 0; i < effectCount; i++) {
                if (self->effectFiles[i * 3] != NULL) {
                    s32 size;
                    s32 size2;
                    void *data;
                    void *data2;
                    void *data3;

                    data = OpenEffectFile(self, i * 3, &size);
                    data2 = OpenEffectFile(self, i * 3 + 1, &size2);
                    data3 = File_GetData(self->effectFiles[i * 3 + 2]);
                    self->effectHandles[i] = EffectManager_LoadFile(g_effectManager, data, size, data2, size2, data3);
                }
            }
        }
        for (s32 i = 0; i < 12; i++) {
            self->cardEffectIndex[i] = EffectList_FindIdByName(self->effectList, lbl_8024C900[i]);
        }
        if (self->gameMode == 2 && self->tutorialData != NULL) {
            TutorialData_Setup(self->tutorialData);
        }
        CNowLoadingTask_Hide(gGameData->loadingTask);
    }
}
}
#pragma cplusplus reset
