/* game/race1/race_race_resource__8004A850.c: RaceResource_LoadIndividualFiles. Belongs to game/race1/race_race_resource.c, kept apart because its declarations differ from its neighbours'. */
/* 8004A850 size 0x2CD0 proven: builds stage, bike, rider and monster paths and opens the files */
#include "wb/race1.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
typedef struct RaceResourceView {
    s32 state;                     /* 0x0 2 and 3 load the files, 4 = asked */
    void *bikeModel[2][8];         /* 0x4 [detail][racer] */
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
    void *archives[5];             /* 0x504 */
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
    u8 unk59C[0x188];
    u8 loadMonsters;               /* 0x724 */
    u8 loadGui;                    /* 0x725 */
    u8 loadCommon;                 /* 0x726 */
    u8 useDebugFiles;              /* 0x727 */
    u8 lightStage;                 /* 0x728 */
    u8 solidVersion;               /* 0x729 */
    u8 unk72A[2];
    s32 gameMode;                  /* 0x72C */
    s32 mode;                      /* 0x730 */
    s32 stageNo;                   /* 0x734 */
    s32 racerCount;                /* 0x738 */
    s32 viewCount;                 /* 0x73C */
    s32 bikeId[8];                 /* 0x740 0 = the player's own */
    s32 riderId[8];                /* 0x760 */
    s32 bikeColor[8];              /* 0x780 number of the player's bike texture */
    s32 riderColor[8];             /* 0x7A0 */
} RaceResourceView;
extern "C" {
extern void *gSoundManager;
extern const char sRaceResourceStrings[];
s32 sprintf(char *out, const char *format, ...);
void *operator_new(u32 size, s32 heap);
void *operator_new_array(u32 size, s32 heap);
void *File_ctorEx(void *self, const char *path, u8 async, u8 decompress, s8 priority);
void *File_ctorPriority(void *self, const char *path, u8 async, s8 priority);
void *File_ctorFlags(void *self, const char *path, u32 flags, s8 priority);
s16 EffectList_GetEffectCount(void *list);
s16 EffectList_GetModelCount(void *list);
const char *EffectList_GetPathA(void *list, s16 index);
const char *EffectList_GetPathB(void *list, s16 index);
void *MonsterInfo_ctor(void *info);
void MonsterInfo_Load(void *info, const char *path);
void *TutorialData_ctor(void *data);
void TutorialData_LoadRequest(void *data);
s32 SoundManager_IsGroupLoaded(void *manager);
void SoundManager_LoadGroup(void *manager, s32 group);

static const char sStageDirs[13][32] = {
    "/Stage01/",
    "/Stage02/",
    "/Stage03/",
    "/Stage04/",
    "/Stage05/",
    "/Stage06/",
    "/Stage07/",
    "/Stage02rev/",
    "/Stage03rev/",
    "/Stage04rev/",
    "/Stage05rev/",
    "/Stage06rev/",
    "/Stage07rev/",
};
static const char sBikeModelH[16][64] = {
    "/Bike/w01_Player_H.brres",
    "/Bike/w00_Yuseigo_H.brres",
    "/Bike/w02_Jack_H.brres",
    "/Bike/w06_Ushio_H.brres",
    "/Bike/w03_Aki_H.brres",
    "/Bike/w04_Lua_H.brres",
    "/Bike/w05_Luka_H.brres",
    "/Bike/w08_Bomber_H.brres",
    "/Bike/w09_Mukuro_H.brres",
    "/Bike/w10_Takasu_H.brres",
    "/Bike/w11_Himuro_H.brres",
    "/Bike/w12_Jill_H.brres",
    "/Bike/w07_Jaguar_H.brres",
    "/Bike/w13_Security1_H.brres",
    "/Bike/w14_Security2_H.brres",
    "/Bike/w15_Gangs_H.brres",
};
static const char sBikeModelM[16][64] = {
    "/Bike/w01_Player_M.brres",
    "/Bike/w00_Yuseigo_M.brres",
    "/Bike/w02_Jack_M.brres",
    "/Bike/w06_Ushio_M.brres",
    "/Bike/w03_Aki_M.brres",
    "/Bike/w04_Lua_M.brres",
    "/Bike/w05_Luka_M.brres",
    "/Bike/w08_Bomber_M.brres",
    "/Bike/w09_Mukuro_M.brres",
    "/Bike/w10_Takasu_M.brres",
    "/Bike/w11_Himuro_M.brres",
    "/Bike/w12_Jill_M.brres",
    "/Bike/w07_Jaguar_M.brres",
    "/Bike/w13_Security1_M.brres",
    "/Bike/w14_Security2_M.brres",
    "/Bike/w15_Gangs_M.brres",
};
static const char sBikeModelL[16][64] = {
    "/Bike/w01_Player_L.brres",
    "/Bike/w00_Yuseigo_L.brres",
    "/Bike/w02_Jack_L.brres",
    "/Bike/w06_Ushio_L.brres",
    "/Bike/w03_Aki_L.brres",
    "/Bike/w04_Lua_L.brres",
    "/Bike/w05_Luka_L.brres",
    "/Bike/w08_Bomber_L.brres",
    "/Bike/w09_Mukuro_L.brres",
    "/Bike/w10_Takasu_L.brres",
    "/Bike/w11_Himuro_L.brres",
    "/Bike/w12_Jill_L.brres",
    "/Bike/w07_Jaguar_L.brres",
    "/Bike/w13_Security1_L.brres",
    "/Bike/w14_Security2_L.brres",
    "/Bike/w15_Gangs_L.brres",
};
static const char sBikeModelNoRiderH[16][64] = {
    "/Bike/w01_Player_H.brres",
    "/Bike/w00_Yuseigo_H.brres",
    "/Bike/w02_Jack_H.brres",
    "/Bike/w06_Ushio_H.brres",
    "/Bike/w03_Aki_H.brres",
    "/Bike/w04_Lua_H.brres",
    "/Bike/w05_Luka_H.brres",
    "/Bike/w08P_Bomber_H.brres",
    "/Bike/w09_Mukuro_H.brres",
    "/Bike/w10_Takasu_H.brres",
    "/Bike/w11_Himuro_H.brres",
    "/Bike/w12_Jill_H.brres",
    "/Bike/w07_Jaguar_H.brres",
    "/Bike/w13_Security1_H.brres",
    "/Bike/w14_Security2_H.brres",
    "/Bike/w15_Gangs_H.brres",
};
static const char sBikeModelNoRiderM[16][64] = {
    "/Bike/w01_Player_M.brres",
    "/Bike/w00_Yuseigo_M.brres",
    "/Bike/w02_Jack_M.brres",
    "/Bike/w06_Ushio_M.brres",
    "/Bike/w03_Aki_M.brres",
    "/Bike/w04_Lua_M.brres",
    "/Bike/w05_Luka_M.brres",
    "/Bike/w08P_Bomber_M.brres",
    "/Bike/w09_Mukuro_M.brres",
    "/Bike/w10_Takasu_M.brres",
    "/Bike/w11_Himuro_M.brres",
    "/Bike/w12_Jill_M.brres",
    "/Bike/w07_Jaguar_M.brres",
    "/Bike/w13_Security1_M.brres",
    "/Bike/w14_Security2_M.brres",
    "/Bike/w15_Gangs_M.brres",
};
static const char sBikeModelNoRiderL[16][64] = {
    "/Bike/w01_Player_L.brres",
    "/Bike/w00_Yuseigo_L.brres",
    "/Bike/w02_Jack_L.brres",
    "/Bike/w06_Ushio_L.brres",
    "/Bike/w03_Aki_L.brres",
    "/Bike/w04_Lua_L.brres",
    "/Bike/w05_Luka_L.brres",
    "/Bike/w08P_Bomber_L.brres",
    "/Bike/w09_Mukuro_L.brres",
    "/Bike/w10_Takasu_L.brres",
    "/Bike/w11_Himuro_L.brres",
    "/Bike/w12_Jill_L.brres",
    "/Bike/w07_Jaguar_L.brres",
    "/Bike/w13_Security1_L.brres",
    "/Bike/w14_Security2_L.brres",
    "/Bike/w15_Gangs_L.brres",
};
static const char sBikeTexture1024[16][64] = {
    "/Bike/w01_Player_tex1024.brres",
    "/Bike/w00_Yuseigo_tex1024.brres",
    "/Bike/w02_Jack_tex1024.brres",
    "/Bike/w06_Ushio_tex1024.brres",
    "/Bike/w03_Aki_tex1024.brres",
    "/Bike/w04_Lua_tex1024.brres",
    "/Bike/w05_Luka_tex1024.brres",
    "/Bike/w08_Bomber_tex1024.brres",
    "/Bike/w09_Mukuro_tex1024.brres",
    "/Bike/w10_Takasu_tex1024.brres",
    "/Bike/w11_Himuro_tex1024.brres",
    "/Bike/w12_Jill_tex1024.brres",
    "/Bike/w07_Jaguar_tex1024.brres",
    "/Bike/w13_Security1_tex1024.brres",
    "/Bike/w14_Security2_tex1024.brres",
    "/Bike/w15_Gangs_tex1024.brres",
};
static const char sBikeTexture512[16][64] = {
    "/Bike/w01_Player_tex512.brres",
    "/Bike/w00_Yuseigo_tex512.brres",
    "/Bike/w02_Jack_tex512.brres",
    "/Bike/w06_Ushio_tex512.brres",
    "/Bike/w03_Aki_tex512.brres",
    "/Bike/w04_Lua_tex512.brres",
    "/Bike/w05_Luka_tex512.brres",
    "/Bike/w08_Bomber_tex512.brres",
    "/Bike/w09_Mukuro_tex512.brres",
    "/Bike/w10_Takasu_tex512.brres",
    "/Bike/w11_Himuro_tex512.brres",
    "/Bike/w12_Jill_tex512.brres",
    "/Bike/w07_Jaguar_tex512.brres",
    "/Bike/w13_Security1_tex512.brres",
    "/Bike/w14_Security2_tex512.brres",
    "/Bike/w15_Gangs_tex512.brres",
};
static const char sBikeTexture256[16][64] = {
    "/Bike/w01_Player_tex256.brres",
    "/Bike/w00_Yuseigo_tex256.brres",
    "/Bike/w02_Jack_tex256.brres",
    "/Bike/w06_Ushio_tex256.brres",
    "/Bike/w03_Aki_tex256.brres",
    "/Bike/w04_Lua_tex256.brres",
    "/Bike/w05_Luka_tex256.brres",
    "/Bike/w08_Bomber_tex256.brres",
    "/Bike/w09_Mukuro_tex256.brres",
    "/Bike/w10_Takasu_tex256.brres",
    "/Bike/w11_Himuro_tex256.brres",
    "/Bike/w12_Jill_tex256.brres",
    "/Bike/w07_Jaguar_tex256.brres",
    "/Bike/w13_Security1_tex256.brres",
    "/Bike/w14_Security2_tex256.brres",
    "/Bike/w15_Gangs_tex256.brres",
};
static const char sBikeTexture256L[16][64] = {
    "/Bike/w01_Player_tex256.brres",
    "/Bike/w00_Yuseigo_tex256.brres",
    "/Bike/w02_Jack_tex256.brres",
    "/Bike/w06_Ushio_tex256.brres",
    "/Bike/w03_Aki_tex256.brres",
    "/Bike/w04_Lua_tex256.brres",
    "/Bike/w05_Luka_tex256.brres",
    "/Bike/w08_Bomber_tex256.brres",
    "/Bike/w09_Mukuro_tex256.brres",
    "/Bike/w10_Takasu_tex256.brres",
    "/Bike/w11_Himuro_tex256.brres",
    "/Bike/w12_Jill_tex256.brres",
    "/Bike/w07_Jaguar_tex256.brres",
    "/Bike/w13_Security1_tex256.brres",
    "/Bike/w14_Security2_tex256.brres",
    "/Bike/w15_Gangs_tex256.brres",
};
static const char sRiderModelHH[16][64] = {
    "/Rider/c01_Player_HH.brres",
    "/Rider/c00_Yusei_HH.brres",
    "/Rider/c02_Jack_HH.brres",
    "/Rider/c06_Ushio_HH.brres",
    "/Rider/c03_Aki_HH.brres",
    "/Rider/c04_Lua_HH.brres",
    "/Rider/c05_Luka_HH.brres",
    "/Rider/c08_Bomber_HH.brres",
    "/Rider/c09_Mukuro_HH.brres",
    "/Rider/c10_Takasu_HH.brres",
    "/Rider/c11_Himuro_HH.brres",
    "/Rider/c12_Jill_HH.brres",
    "/Rider/c07_Jaguar_HH.brres",
    "/Rider/c13_Security1_HH.brres",
    "/Rider/c14_Security2_HH.brres",
    "/Rider/c15_Gangs_HH.brres",
};
static const char sRiderModelH[16][64] = {
    "/Rider/c01_Player_H.brres",
    "/Rider/c00_Yusei_H.brres",
    "/Rider/c02_Jack_H.brres",
    "/Rider/c06_Ushio_H.brres",
    "/Rider/c03_Aki_H.brres",
    "/Rider/c04_Lua_H.brres",
    "/Rider/c05_Luka_H.brres",
    "/Rider/c08_Bomber_H.brres",
    "/Rider/c09_Mukuro_H.brres",
    "/Rider/c10_Takasu_H.brres",
    "/Rider/c11_Himuro_H.brres",
    "/Rider/c12_Jill_H.brres",
    "/Rider/c07_Jaguar_H.brres",
    "/Rider/c13_Security1_H.brres",
    "/Rider/c14_Security2_H.brres",
    "/Rider/c15_Gangs_H.brres",
};
static const char sRiderModelM[16][64] = {
    "/Rider/c01_Player_M.brres",
    "/Rider/c00_Yusei_M.brres",
    "/Rider/c02_Jack_M.brres",
    "/Rider/c06_Ushio_M.brres",
    "/Rider/c03_Aki_M.brres",
    "/Rider/c04_Lua_M.brres",
    "/Rider/c05_Luka_M.brres",
    "/Rider/c08_Bomber_M.brres",
    "/Rider/c09_Mukuro_M.brres",
    "/Rider/c10_Takasu_M.brres",
    "/Rider/c11_Himuro_M.brres",
    "/Rider/c12_Jill_M.brres",
    "/Rider/c07_Jaguar_M.brres",
    "/Rider/c13_Security1_M.brres",
    "/Rider/c14_Security2_M.brres",
    "/Rider/c15_Gangs_M.brres",
};
static const char sRiderModelL[16][64] = {
    "/Rider/c01_Player_L.brres",
    "/Rider/c00_Yusei_L.brres",
    "/Rider/c02_Jack_L.brres",
    "/Rider/c06_Ushio_L.brres",
    "/Rider/c03_Aki_L.brres",
    "/Rider/c04_Lua_L.brres",
    "/Rider/c05_Luka_L.brres",
    "/Rider/c08_Bomber_L.brres",
    "/Rider/c09_Mukuro_L.brres",
    "/Rider/c10_Takasu_L.brres",
    "/Rider/c11_Himuro_L.brres",
    "/Rider/c12_Jill_L.brres",
    "/Rider/c07_Jaguar_L.brres",
    "/Rider/c13_Security1_L.brres",
    "/Rider/c14_Security2_L.brres",
    "/Rider/c15_Gangs_L.brres",
};
static const char sRiderTexture512H[16][64] = {
    "/Rider/c01_Player_tex512H.brres",
    "/Rider/c00_Yusei_tex512H.brres",
    "/Rider/c02_Jack_tex512H.brres",
    "/Rider/c06_Ushio_tex512H.brres",
    "/Rider/c03_Aki_tex512H.brres",
    "/Rider/c04_Lua_tex512H.brres",
    "/Rider/c05_Luka_tex512H.brres",
    "/Rider/c08_Bomber_tex512H.brres",
    "/Rider/c09_Mukuro_tex512H.brres",
    "/Rider/c10_Takasu_tex512H.brres",
    "/Rider/c11_Himuro_tex512H.brres",
    "/Rider/c12_Jill_tex512H.brres",
    "/Rider/c07_Jaguar_tex512H.brres",
    "/Rider/c13_Security1_tex512H.brres",
    "/Rider/c14_Security2_tex512H.brres",
    "/Rider/c15_Gangs_tex512H.brres",
};
static const char sRiderTexture512[16][64] = {
    "/Rider/c01_Player_tex512.brres",
    "/Rider/c00_Yusei_tex512.brres",
    "/Rider/c02_Jack_tex512.brres",
    "/Rider/c06_Ushio_tex512.brres",
    "/Rider/c03_Aki_tex512.brres",
    "/Rider/c04_Lua_tex512.brres",
    "/Rider/c05_Luka_tex512.brres",
    "/Rider/c08_Bomber_tex512.brres",
    "/Rider/c09_Mukuro_tex512.brres",
    "/Rider/c10_Takasu_tex512.brres",
    "/Rider/c11_Himuro_tex512.brres",
    "/Rider/c12_Jill_tex512.brres",
    "/Rider/c07_Jaguar_tex512.brres",
    "/Rider/c13_Security1_tex512.brres",
    "/Rider/c14_Security2_tex512.brres",
    "/Rider/c15_Gangs_tex512.brres",
};
static const char sRiderTexture256[16][64] = {
    "/Rider/c01_Player_tex256.brres",
    "/Rider/c00_Yusei_tex256.brres",
    "/Rider/c02_Jack_tex256.brres",
    "/Rider/c06_Ushio_tex256.brres",
    "/Rider/c03_Aki_tex256.brres",
    "/Rider/c04_Lua_tex256.brres",
    "/Rider/c05_Luka_tex256.brres",
    "/Rider/c08_Bomber_tex256.brres",
    "/Rider/c09_Mukuro_tex256.brres",
    "/Rider/c10_Takasu_tex256.brres",
    "/Rider/c11_Himuro_tex256.brres",
    "/Rider/c12_Jill_tex256.brres",
    "/Rider/c07_Jaguar_tex256.brres",
    "/Rider/c13_Security1_tex256.brres",
    "/Rider/c14_Security2_tex256.brres",
    "/Rider/c15_Gangs_tex256.brres",
};
static const char sRiderTexture128[16][64] = {
    "/Rider/c01_Player_tex128.brres",
    "/Rider/c00_Yusei_tex128.brres",
    "/Rider/c02_Jack_tex128.brres",
    "/Rider/c06_Ushio_tex128.brres",
    "/Rider/c03_Aki_tex128.brres",
    "/Rider/c04_Lua_tex128.brres",
    "/Rider/c05_Luka_tex128.brres",
    "/Rider/c08_Bomber_tex128.brres",
    "/Rider/c09_Mukuro_tex128.brres",
    "/Rider/c10_Takasu_tex128.brres",
    "/Rider/c11_Himuro_tex128.brres",
    "/Rider/c12_Jill_tex128.brres",
    "/Rider/c07_Jaguar_tex128.brres",
    "/Rider/c13_Security1_tex128.brres",
    "/Rider/c14_Security2_tex128.brres",
    "/Rider/c15_Gangs_tex128.brres",
};
static const char sPlayerBikeTexture1024[64] = "/Bike/w01_Player%02d_tex1024.brres";
static const char sPlayerBikeTexture512[64] = "/Bike/w01_Player%02d_tex512.brres";
static const char sPlayerBikeTexture256[64] = "/Bike/w01_Player%02d_tex256.brres";
static const char sPlayerBikeTexture256L[64] = "/Bike/w01_Player%02d_tex256.brres";
static const char sPlayerRiderTexture512H[64] = "/Rider/c01_Player%02d_tex512H.brres";
static const char sPlayerRiderTexture512[64] = "/Rider/c01_Player%02d_tex512.brres";
static const char sPlayerRiderTexture256[64] = "/Rider/c01_Player%02d_tex256.brres";
static const char sPlayerRiderTexture128[64] = "/Rider/c01_Player%02d_tex128.brres";
static const char sMonsterModelH[32][64] = {
    "/Monster/m00_StardustD_H.brres",
    "/Monster/m01_JunkW_H.brres",
    "/Monster/m02_RoadR_H.brres",
    "/Monster/m03_JunkS_H.brres",
    "/Monster/m04_SpeedW_H.brres",
    "/Monster/m05_RedDD_H.brres",
    "/Monster/m06_BigPG_H.brres",
    "/Monster/m07_MadD_H.brres",
    "/Monster/m08_DarkR_H.brres",
    "/Monster/m09_GoyouG_H.brres",
    "/Monster/m10_AssaultGD_H.brres",
    "/Monster/m11_JitteK_H.brres",
    "/Monster/m12_GoroGoru_H.brres",
    "/Monster/m13_GateB_H.brres",
    "/Monster/m14_BlackRD_H.brres",
    "/Monster/m15_IvyWall_H.brres",
    "/Monster/m16_GadgetT_H.brres",
    "/Monster/m17_Dmob_H.brres",
    "/Monster/m18_Kuribon_H.brres",
    "/Monster/m19_SunlightU_H.brres",
    "/Monster/m20_GiantBA_H.brres",
    "/Monster/m21_SummonR_H.brres",
    "/Monster/m22_SkullF_H.brres",
    "/Monster/m23_BurningSH_H.brres",
    "/Monster/m24_SkullC_H.brres",
    "/Monster/m25_ChainD_H.brres",
    "/Monster/m26_ChainS_H.brres",
    "/Monster/m27_OUshioni_H.brres",
    "/Monster/m28_Ushioni_H.brres",
    "/Monster/m29_MaskedK7_H.brres",
    "/Monster/m30_MaskedK3_H.brres",
    "/Monster/m31_BlueE_H.brres",
};
static const char sMonsterModelM[32][64] = {
    "/Monster/m00_StardustD_M.brres",
    "/Monster/m01_JunkW_M.brres",
    "/Monster/m02_RoadR_M.brres",
    "/Monster/m03_JunkS_M.brres",
    "/Monster/m04_SpeedW_M.brres",
    "/Monster/m05_RedDD_M.brres",
    "/Monster/m06_BigPG_M.brres",
    "/Monster/m07_MadD_M.brres",
    "/Monster/m08_DarkR_M.brres",
    "/Monster/m09_GoyouG_M.brres",
    "/Monster/m10_AssaultGD_M.brres",
    "/Monster/m11_JitteK_M.brres",
    "/Monster/m12_GoroGoru_M.brres",
    "/Monster/m13_GateB_M.brres",
    "/Monster/m14_BlackRD_M.brres",
    "/Monster/m15_IvyWall_M.brres",
    "/Monster/m16_GadgetT_M.brres",
    "/Monster/m17_Dmob_M.brres",
    "/Monster/m18_Kuribon_M.brres",
    "/Monster/m19_SunlightU_M.brres",
    "/Monster/m20_GiantBA_M.brres",
    "/Monster/m21_SummonR_M.brres",
    "/Monster/m22_SkullF_M.brres",
    "/Monster/m23_BurningSH_M.brres",
    "/Monster/m24_SkullC_M.brres",
    "/Monster/m25_ChainD_M.brres",
    "/Monster/m26_ChainS_M.brres",
    "/Monster/m27_OUshioni_M.brres",
    "/Monster/m28_Ushioni_M.brres",
    "/Monster/m29_MaskedK7_M.brres",
    "/Monster/m30_MaskedK3_M.brres",
    "/Monster/m31_BlueE_M.brres",
};
static const char sMonsterModelL[32][64] = {
    "/Monster/m00_StardustD_L.brres",
    "/Monster/m01_JunkW_L.brres",
    "/Monster/m02_RoadR_L.brres",
    "/Monster/m03_JunkS_L.brres",
    "/Monster/m04_SpeedW_L.brres",
    "/Monster/m05_RedDD_L.brres",
    "/Monster/m06_BigPG_L.brres",
    "/Monster/m07_MadD_L.brres",
    "/Monster/m08_DarkR_L.brres",
    "/Monster/m09_GoyouG_L.brres",
    "/Monster/m10_AssaultGD_L.brres",
    "/Monster/m11_JitteK_L.brres",
    "/Monster/m12_GoroGoru_L.brres",
    "/Monster/m13_GateB_L.brres",
    "/Monster/m14_BlackRD_L.brres",
    "/Monster/m15_IvyWall_L.brres",
    "/Monster/m16_GadgetT_L.brres",
    "/Monster/m17_Dmob_L.brres",
    "/Monster/m18_Kuribon_L.brres",
    "/Monster/m19_SunlightU_L.brres",
    "/Monster/m20_GiantBA_L.brres",
    "/Monster/m21_SummonR_L.brres",
    "/Monster/m22_SkullF_L.brres",
    "/Monster/m23_BurningSH_L.brres",
    "/Monster/m24_SkullC_L.brres",
    "/Monster/m25_ChainD_L.brres",
    "/Monster/m26_ChainS_L.brres",
    "/Monster/m27_OUshioni_L.brres",
    "/Monster/m28_Ushioni_L.brres",
    "/Monster/m29_MaskedK7_L.brres",
    "/Monster/m30_MaskedK3_L.brres",
    "/Monster/m31_BlueE_L.brres",
};
static const char sMonsterTexture512[32][64] = {
    "/Monster/m00_StardustD_tex512.brres",
    "/Monster/m01_JunkW_tex512.brres",
    "/Monster/m02_RoadR_tex512.brres",
    "/Monster/m03_JunkS_tex512.brres",
    "/Monster/m04_SpeedW_tex512.brres",
    "/Monster/m05_RedDD_tex512.brres",
    "/Monster/m06_BigPG_tex512.brres",
    "/Monster/m07_MadD_tex512.brres",
    "/Monster/m08_DarkR_tex512.brres",
    "/Monster/m09_GoyouG_tex512.brres",
    "/Monster/m10_AssaultGD_tex512.brres",
    "/Monster/m11_JitteK_tex512.brres",
    "/Monster/m12_GoroGoru_tex512.brres",
    "/Monster/m13_GateB_tex512.brres",
    "/Monster/m14_BlackRD_tex512.brres",
    "/Monster/m15_IvyWall_tex512.brres",
    "/Monster/m16_GadgetT_tex512.brres",
    "/Monster/m17_Dmob_tex512.brres",
    "/Monster/m18_Kuribon_tex512.brres",
    "/Monster/m19_SunlightU_tex512.brres",
    "/Monster/m20_GiantBA_tex512.brres",
    "/Monster/m21_SummonR_tex512.brres",
    "/Monster/m22_SkullF_tex512.brres",
    "/Monster/m23_BurningSH_tex512.brres",
    "/Monster/m24_SkullC_tex512.brres",
    "/Monster/m25_ChainD_tex512.brres",
    "/Monster/m26_ChainS_tex512.brres",
    "/Monster/m27_OUshioni_tex512.brres",
    "/Monster/m28_Ushioni_tex512.brres",
    "/Monster/m29_MaskedK7_tex512.brres",
    "/Monster/m30_MaskedK3_tex512.brres",
    "/Monster/m31_BlueE_tex512.brres",
};
static const char sMonsterTexture256[32][64] = {
    "/Monster/m00_StardustD_tex256.brres",
    "/Monster/m01_JunkW_tex256.brres",
    "/Monster/m02_RoadR_tex256.brres",
    "/Monster/m03_JunkS_tex256.brres",
    "/Monster/m04_SpeedW_tex256.brres",
    "/Monster/m05_RedDD_tex256.brres",
    "/Monster/m06_BigPG_tex256.brres",
    "/Monster/m07_MadD_tex256.brres",
    "/Monster/m08_DarkR_tex256.brres",
    "/Monster/m09_GoyouG_tex256.brres",
    "/Monster/m10_AssaultGD_tex256.brres",
    "/Monster/m11_JitteK_tex256.brres",
    "/Monster/m12_GoroGoru_tex256.brres",
    "/Monster/m13_GateB_tex256.brres",
    "/Monster/m14_BlackRD_tex256.brres",
    "/Monster/m15_IvyWall_tex256.brres",
    "/Monster/m16_GadgetT_tex256.brres",
    "/Monster/m17_Dmob_tex256.brres",
    "/Monster/m18_Kuribon_tex256.brres",
    "/Monster/m19_SunlightU_tex256.brres",
    "/Monster/m20_GiantBA_tex256.brres",
    "/Monster/m21_SummonR_tex256.brres",
    "/Monster/m22_SkullF_tex256.brres",
    "/Monster/m23_BurningSH_tex256.brres",
    "/Monster/m24_SkullC_tex256.brres",
    "/Monster/m25_ChainD_tex256.brres",
    "/Monster/m26_ChainS_tex256.brres",
    "/Monster/m27_OUshioni_tex256.brres",
    "/Monster/m28_Ushioni_tex256.brres",
    "/Monster/m29_MaskedK7_tex256.brres",
    "/Monster/m30_MaskedK3_tex256.brres",
    "/Monster/m31_BlueE_tex256.brres",
};
static const char sMonsterTexture128[32][64] = {
    "/Monster/m00_StardustD_tex128.brres",
    "/Monster/m01_JunkW_tex128.brres",
    "/Monster/m02_RoadR_tex128.brres",
    "/Monster/m03_JunkS_tex128.brres",
    "/Monster/m04_SpeedW_tex128.brres",
    "/Monster/m05_RedDD_tex128.brres",
    "/Monster/m06_BigPG_tex128.brres",
    "/Monster/m07_MadD_tex128.brres",
    "/Monster/m08_DarkR_tex128.brres",
    "/Monster/m09_GoyouG_tex128.brres",
    "/Monster/m10_AssaultGD_tex128.brres",
    "/Monster/m11_JitteK_tex128.brres",
    "/Monster/m12_GoroGoru_tex128.brres",
    "/Monster/m13_GateB_tex128.brres",
    "/Monster/m14_BlackRD_tex128.brres",
    "/Monster/m15_IvyWall_tex128.brres",
    "/Monster/m16_GadgetT_tex128.brres",
    "/Monster/m17_Dmob_tex128.brres",
    "/Monster/m18_Kuribon_tex128.brres",
    "/Monster/m19_SunlightU_tex128.brres",
    "/Monster/m20_GiantBA_tex128.brres",
    "/Monster/m21_SummonR_tex128.brres",
    "/Monster/m22_SkullF_tex128.brres",
    "/Monster/m23_BurningSH_tex128.brres",
    "/Monster/m24_SkullC_tex128.brres",
    "/Monster/m25_ChainD_tex128.brres",
    "/Monster/m26_ChainS_tex128.brres",
    "/Monster/m27_OUshioni_tex128.brres",
    "/Monster/m28_Ushioni_tex128.brres",
    "/Monster/m29_MaskedK7_tex128.brres",
    "/Monster/m30_MaskedK3_tex128.brres",
    "/Monster/m31_BlueE_tex128.brres",
};
static const char sCardEffectNames[12][10] = {
    "Card00",
    "Card01",
    "Smoke00",
    "Smoke01",
    "Turbo00",
    "Turbo01",
    "Spark00",
    "HitDW",
    "HitTrack",
    "Smoke02",
    "Return01",
    "Return02",
};
static const char sEffectFileExts[3][16] = {
    ".bph",
    ".bpc",
    ".tpl",
};
static const s32 sBikeParamNumbers[16] = {1, 0, 2, 6, 3, 4, 5, 8, 9, 10, 11, 12, 7, 13, 14, 15};
static const char sAiCardPriorityPaths[21][64] = {
    "/AI/AICard/AICard_Yusei00.apr",
    "/AI/AICard/AICard_Yusei01.apr",
    "/AI/AICard/AICard_Jack00.apr",
    "/AI/AICard/AICard_Jack01.apr",
    "/AI/AICard/AICard_Ushio00.apr",
    "/AI/AICard/AICard_Security100.apr",
    "/AI/AICard/AICard_Security200.apr",
    "/AI/AICard/AICard_Mukuro00.apr",
    "/AI/AICard/AICard_Zoku00.apr",
    "/AI/AICard/AICard_Bommer00.apr",
    "/AI/AICard/AICard_Aki00.apr",
    "/AI/AICard/AICard_Lua00.apr",
    "/AI/AICard/AICard_Luka00.apr",
    "/AI/AICard/AICard_Himuro00.apr",
    "/AI/AICard/AICard_Takasu00.apr",
    "/AI/AICard/AICard_Jil00.apr",
    "/AI/AICard/AICard_Yeager00.apr",
    "/AI/AICard/AICard_Yeager00.apr",
    "/AI/AICard/AICard_Yusei00.apr",
    "/AI/AICard/AICard_Jack00.apr",
    "/AI/AICard/AICard_Aki00.apr",
};
static inline void *NewFile(const char *path) {
    void *file = operator_new(0x10C, 1);
    if (file != NULL) {
        file = File_ctorPriority(file, path, 1, 1);
    }
    return file;
}

static inline void *NewFileEx(const char *path) {
    void *file = operator_new(0x10C, 1);
    if (file != NULL) {
        file = File_ctorEx(file, path, 0, 1, 1);
    }
    return file;
}

#define NEW_FILE(slot, path) \
    { \
        void *file = operator_new(0x10C, 1); \
        if (file != NULL) { \
            file = File_ctorPriority(file, path, 1, 1); \
        } \
        slot = file; \
    }
#define NEW_FILE_FLAGS(slot, path, flags) \
    { \
        void *file = operator_new(0x10C, 1); \
        if (file != NULL) { \
            file = File_ctorFlags(file, path, flags, 1); \
        } \
        slot = file; \
    }
/* Asks for all files of a race one by one: course, bikes, riders, monsters, display, computer driver data and
 * effects. It runs in the loading states 2 and 3 and ends in state 4 = everything asked for. The more racers
 * and split screens there are, the smaller the models and textures that are chosen. */
void RaceResource_LoadIndividualFiles(RaceResourceView *self) {
    char path[0x100];
    const char (*bikeModels[2])[64];
    const char (*bikeModelsNoRider[2])[64];
    const char (*bikeTextures[2])[64];
    const char (*riderModels[2])[64];
    const char (*riderTextures[2])[64];
    const char *bikeFormats[2];
    const char *riderFormats[2];
    s32 i;
    s32 j;
    const char *filePath;

    if (self->state == 2 || self->state == 3) {
        /* Files of the course; stage numbers 7 to 12 are the courses driven the other way round. */
        if (self->stageNo >= 0) {
            /* lightStage chooses simpler models for course and sky. */
            if (self->lightStage) {
                sprintf(path, sRaceResourceStrings + 0x30, sStageDirs[self->stageNo]);
            } else {
                sprintf(path, sRaceResourceStrings + 0x45, sStageDirs[self->stageNo]);
            }
            self->stageModel = NewFileEx(path);
            if (self->lightStage) {
                sprintf(path, sRaceResourceStrings + 0x59, sStageDirs[self->stageNo]);
            } else {
                sprintf(path, sRaceResourceStrings + 0x6B, sStageDirs[self->stageNo]);
            }
            NEW_FILE(self->stageSky, path)
            sprintf(path, sRaceResourceStrings + 0x7C, sStageDirs[self->stageNo]);
            NEW_FILE(self->stageHit, path)
            /* The tutorial has its own file with positions. */
            if (self->gameMode == 2) {
                sprintf(path, sRaceResourceStrings + 0x8B, sStageDirs[self->stageNo]);
            } else {
                sprintf(path, sRaceResourceStrings + 0x9E, sStageDirs[self->stageNo]);
            }
            NEW_FILE(self->stagePos, path)
            sprintf(path, sRaceResourceStrings + 0xAF, sStageDirs[self->stageNo]);
            NEW_FILE(self->stagePath, path)
            sprintf(path, sRaceResourceStrings + 0xBF, sStageDirs[self->stageNo]);
            NEW_FILE(self->stageArea, path)
            sprintf(path, sRaceResourceStrings + 0xCF, sStageDirs[self->stageNo]);
            NEW_FILE(self->stageInfo, path)
            sprintf(path, sRaceResourceStrings + 0xDF, sStageDirs[self->stageNo]);
            NEW_FILE(self->stageCam, path)
            sprintf(path, sRaceResourceStrings + 0xF0, sStageDirs[self->stageNo]);
            NEW_FILE(self->stageAiPath, path)
            sprintf(path, sRaceResourceStrings + 0x104, sStageDirs[self->stageNo]);
            NEW_FILE(self->stageOutline[0], path)
            sprintf(path, sRaceResourceStrings + 0x11D, sStageDirs[self->stageNo]);
            NEW_FILE(self->stageOutline[1], path)
        }

        /* Tables of file names: [0] is the detailed set, [1] the simple one. This first choice is for one view and up to four racers. */
        bikeModels[0] = sBikeModelH;
        bikeModels[1] = sBikeModelM;
        bikeModelsNoRider[0] = sBikeModelNoRiderH;
        bikeModelsNoRider[1] = sBikeModelNoRiderM;
        bikeTextures[0] = sBikeTexture512;
        bikeTextures[1] = sBikeTexture256;
        riderModels[0] = sRiderModelH;
        riderModels[1] = sRiderModelM;
        riderTextures[0] = sRiderTexture512;
        riderTextures[1] = sRiderTexture256;
        bikeFormats[0] = sPlayerBikeTexture512;
        bikeFormats[1] = sPlayerBikeTexture256;
        riderFormats[0] = sPlayerRiderTexture512;
        riderFormats[1] = sPlayerRiderTexture256;
        /* Story: only a few bikes, so the finest textures. */
        if (self->mode == 0) {
            bikeModels[0] = sBikeModelH;
            bikeModels[1] = sBikeModelM;
            bikeModelsNoRider[0] = sBikeModelNoRiderH;
            bikeModelsNoRider[1] = sBikeModelNoRiderM;
            bikeTextures[0] = sBikeTexture1024;
            bikeTextures[1] = sBikeTexture256;
            riderModels[0] = sRiderModelHH;
            riderModels[1] = sRiderModelM;
            riderTextures[0] = sRiderTexture512H;
            riderTextures[1] = sRiderTexture256;
            bikeFormats[0] = sPlayerBikeTexture1024;
            bikeFormats[1] = sPlayerBikeTexture256;
            riderFormats[0] = sPlayerRiderTexture512H;
            riderFormats[1] = sPlayerRiderTexture256;
        /* One view with more than four racers. */
        } else if (self->viewCount == 1) {
            if (self->racerCount > 4) {
                bikeModels[0] = sBikeModelH;
                bikeModels[1] = sBikeModelM;
                bikeModelsNoRider[0] = sBikeModelNoRiderH;
                bikeModelsNoRider[1] = sBikeModelNoRiderM;
                bikeTextures[0] = sBikeTexture512;
                bikeTextures[1] = sBikeTexture256;
                riderModels[0] = sRiderModelH;
                riderModels[1] = sRiderModelM;
                riderTextures[0] = sRiderTexture512;
                riderTextures[1] = sRiderTexture256;
                bikeFormats[0] = sPlayerBikeTexture512;
                bikeFormats[1] = sPlayerBikeTexture256;
                riderFormats[0] = sPlayerRiderTexture512;
                riderFormats[1] = sPlayerRiderTexture256;
            }
        /* Two views. */
        } else if (self->viewCount == 2) {
            bikeModels[0] = sBikeModelH;
            bikeModels[1] = sBikeModelM;
            bikeModelsNoRider[0] = sBikeModelNoRiderH;
            bikeModelsNoRider[1] = sBikeModelNoRiderM;
            bikeTextures[0] = sBikeTexture512;
            bikeTextures[1] = sBikeTexture256;
            riderModels[0] = sRiderModelH;
            riderModels[1] = sRiderModelM;
            riderTextures[0] = sRiderTexture256;
            riderTextures[1] = sRiderTexture128;
            bikeFormats[0] = sPlayerBikeTexture512;
            bikeFormats[1] = sPlayerBikeTexture256;
            riderFormats[0] = sPlayerRiderTexture256;
            riderFormats[1] = sPlayerRiderTexture128;
        /* Three or four views: the smallest set, and no textures for simple riders. */
        } else if (self->viewCount > 2) {
            bikeModels[0] = sBikeModelM;
            bikeModels[1] = sBikeModelL;
            bikeModelsNoRider[0] = sBikeModelNoRiderM;
            bikeModelsNoRider[1] = sBikeModelNoRiderL;
            bikeTextures[0] = sBikeTexture256;
            bikeTextures[1] = sBikeTexture256L;
            riderModels[0] = sRiderModelM;
            riderModels[1] = sRiderModelL;
            riderTextures[0] = sRiderTexture128;
            riderTextures[1] = NULL;
            bikeFormats[0] = sPlayerBikeTexture256;
            bikeFormats[1] = sPlayerBikeTexture256L;
            riderFormats[0] = sPlayerRiderTexture128;
            riderFormats[1] = NULL;
        }

        /* Bike and rider of each racer, each in both sets. */
        for (i = 0; i < self->racerCount; i++) {
            for (j = 0; j < 2; j++) {
                u32 flags = 2;

                /* 2 = an entry of its own for each racer, 1 = load into MEM2. */
                flags |= 1;
                filePath = bikeModels[j][self->bikeId[i]];
                /* Rider 0 is the player's own character. */
                if (self->riderId[i] == 0) {
                    filePath = bikeModelsNoRider[j][self->bikeId[i]];
                }
                NEW_FILE_FLAGS(self->bikeModel[j][i], filePath, flags)
                if (bikeTextures[j] != NULL) {
                    /* Bike 0 is the player's own; its texture depends on the chosen colour. */
                    if (self->bikeId[i] == 0) {
                        if (bikeFormats[j][0] != '\0') {
                            char texturePath[0x80];
                            sprintf(texturePath, bikeFormats[j], self->bikeColor[i]);
                            NEW_FILE(self->bikeTextureFile[j][i], texturePath)
                        } else {
                            self->bikeTextureFile[j][i] = NULL;
                        }
                    } else {
                        filePath = bikeTextures[j][self->bikeId[i]];
                        if (filePath[0] != '\0') {
                            NEW_FILE(self->bikeTextureFile[j][i], filePath)
                        } else {
                            self->bikeTextureFile[j][i] = NULL;
                        }
                    }
                } else {
                    self->bikeTextureFile[j][i] = NULL;
                }
                filePath = riderModels[j][self->riderId[i]];
                NEW_FILE_FLAGS(self->riderModel[j][i], filePath, flags | 1)
                if (riderTextures[j] != NULL) {
                    /* Rider 0 is the player's own character. */
                    if (self->riderId[i] == 0) {
                        if (riderFormats[j][0] != '\0') {
                            char texturePath[0x80];
                            sprintf(texturePath, riderFormats[j], self->riderColor[i]);
                            NEW_FILE(self->riderTextureFile[j][i], texturePath)
                        } else {
                            self->riderTextureFile[j][i] = NULL;
                        }
                    } else {
                        filePath = riderTextures[j][self->riderId[i]];
                        if (filePath[0] != '\0') {
                            NEW_FILE(self->riderTextureFile[j][i], filePath)
                        } else {
                            self->riderTextureFile[j][i] = NULL;
                        }
                    }
                } else {
                    self->riderTextureFile[j][i] = NULL;
                }
            }
            {
                char paramPath[0x80];
                /* Text file with the driving values of the bike. */
                sprintf(paramPath, sRaceResourceStrings + 0x136, sBikeParamNumbers[self->bikeId[i]]);
                NEW_FILE(self->bikeParamText[i], paramPath)
            }
        }

        /* All 32 monsters, also in two sets. */
        if (self->loadMonsters) {
            const char (*monsterModels[2])[64];
            const char (*monsterTextures[2])[64];

            if (self->viewCount == 1) {
                if (self->mode == 0) {
                    monsterModels[0] = sMonsterModelH;
                    monsterModels[1] = sMonsterModelM;
                    monsterTextures[0] = sMonsterTexture512;
                    monsterTextures[1] = sMonsterTexture256;
                } else if (self->racerCount <= 4) {
                    monsterModels[0] = sMonsterModelH;
                    monsterModels[1] = sMonsterModelM;
                    monsterTextures[0] = sMonsterTexture512;
                    monsterTextures[1] = sMonsterTexture256;
                } else {
                    monsterModels[0] = sMonsterModelH;
                    monsterModels[1] = sMonsterModelM;
                    monsterTextures[0] = sMonsterTexture256;
                    monsterTextures[1] = sMonsterTexture128;
                }
            } else if (self->viewCount == 2) {
                monsterModels[0] = sMonsterModelH;
                monsterModels[1] = sMonsterModelM;
                monsterTextures[0] = sMonsterTexture256;
                monsterTextures[1] = sMonsterTexture128;
            } else {
                monsterModels[0] = sMonsterModelM;
                monsterModels[1] = sMonsterModelL;
                monsterTextures[0] = sMonsterTexture128;
                monsterTextures[1] = NULL;
            }
            for (s32 i = 0; i < 32; i++) {
                for (s32 j = 0; j < 2; j++) {
                    filePath = monsterModels[j][i];
                    NEW_FILE(self->monsterModel[j][i], filePath)
                    if (monsterTextures[j] != NULL) {
                        filePath = monsterTextures[j][i];
                        NEW_FILE(self->monsterTextureFile[j][i], filePath)
                    }
                }
            }
        }

        /* Files of the race display; many exist for one, two and four players (1P, 2P, 4P). */
        if (self->loadGui) {
                self->raceGui[0] = NewFile(sRaceResourceStrings + 0x153); /* /RaceGUI/RaceGUITex.brres */
                self->raceGui[1] = NewFile(sRaceResourceStrings + 0x16D); /* /RaceGUI/CommonNumber1.brres */
                self->raceGui[2] = NewFile(sRaceResourceStrings + 0x18A); /* /RaceGUI/CommonNumber2.brres */
                self->raceGui[3] = NewFile(sRaceResourceStrings + 0x1A7); /* /RaceGUI/CommonNumber3.brres */
                self->raceGui[4] = NewFile(sRaceResourceStrings + 0x1C4); /* /RaceGUI/CommonSlash.brres */
                self->raceGui[5] = NewFile(sRaceResourceStrings + 0x1DF); /* /RaceGUI/CommonCard.brres */
                self->raceGui[6] = NewFile(sRaceResourceStrings + 0x1F9); /* /RaceGUI/CommonBtn3A.brres */
                self->raceGui[7] = NewFile(sRaceResourceStrings + 0x214); /* /RaceGUI/CommonBtn2A.brres */
                self->raceGui[8] = NewFile(sRaceResourceStrings + 0x22F); /* /RaceGUI/CommonBtn3A_c.brres */
                self->raceGui[9] = NewFile(sRaceResourceStrings + 0x24C); /* /RaceGUI/CommonBtn2A_c.brres */
                self->raceGui[10] = NewFile(sRaceResourceStrings + 0x269); /* /RaceGUI/CommonWindow.brres */
                self->raceGui[11] = NewFile(sRaceResourceStrings + 0x285); /* /RaceGUI/CommonChar.brres */
                self->raceGui[12] = NewFile(sRaceResourceStrings + 0x29F); /* /RaceGUI/CommonSolid.brres */
                self->raceGui[13] = NewFile(sRaceResourceStrings + 0x2BA); /* /RaceGUI/CommonCell.brres */
                self->raceGui[14] = NewFile(sRaceResourceStrings + 0x2D4); /* /RaceGUI/CommonIntroduction.brres */
                self->raceGui[15] = NewFile(sRaceResourceStrings + 0x2F6); /* /RaceGUI/CommonAnim.brres */
                /* The cards of the hand. */
                if (self->viewCount < 2) {
                    self->raceGui[17] = NewFile(sRaceResourceStrings + 0x310); /* /RaceGUI/HandCardTornado1P.brres */
                    self->raceGui[18] = NewFile(sRaceResourceStrings + 0x331); /* /RaceGUI/HandCardGuard1P.brres */
                    self->raceGui[19] = NewFile(sRaceResourceStrings + 0x350); /* /RaceGUI/HandCardCostDown1P.brres */
                    self->raceGui[20] = NewFile(sRaceResourceStrings + 0x372); /* /RaceGUI/HandCardFlash1P.brres */
                    self->raceGui[21] = NewFile(sRaceResourceStrings + 0x391); /* /RaceGUI/HandCardDestroy1P.brres */
                    self->raceGui[22] = NewFile(sRaceResourceStrings + 0x3B2); /* /RaceGUI/HandCardSetPlace1P.brres */
                    self->raceGui[23] = NewFile(sRaceResourceStrings + 0x3D4); /* /RaceGUI/HandCardAnim1P.brres */
                    self->raceGui[24] = NewFile(sRaceResourceStrings + 0x3F2); /* /RaceGUI/HandCardPos1P.brres */
                } else {
                    self->raceGui[16] = NewFile(sRaceResourceStrings + 0x40F); /* /RaceGUI/HandCardHand2P.brres */
                    self->raceGui[17] = NewFile(sRaceResourceStrings + 0x42D); /* /RaceGUI/HandCardTornado2P.brres */
                    self->raceGui[18] = NewFile(sRaceResourceStrings + 0x44E); /* /RaceGUI/HandCardGuard2P.brres */
                    self->raceGui[19] = NewFile(sRaceResourceStrings + 0x46D); /* /RaceGUI/HandCardCostDown2P.brres */
                    self->raceGui[20] = NewFile(sRaceResourceStrings + 0x48F); /* /RaceGUI/HandCardFlash2P.brres */
                    self->raceGui[21] = NewFile(sRaceResourceStrings + 0x4AE); /* /RaceGUI/HandCardDestroy2P.brres */
                    self->raceGui[22] = NewFile(sRaceResourceStrings + 0x4CF); /* /RaceGUI/HandCardSetPlace2P.brres */
                    self->raceGui[23] = NewFile(sRaceResourceStrings + 0x4F1); /* /RaceGUI/HandCardAnim2P.brres */
                    if (self->viewCount < 3) {
                        self->raceGui[24] = NewFile(sRaceResourceStrings + 0x50F); /* /RaceGUI/HandCardPos2P.brres */
                    } else {
                        self->raceGui[24] = NewFile(sRaceResourceStrings + 0x52C); /* /RaceGUI/HandCardPos4P.brres */
                    }
                }
                if (self->viewCount < 2) {
                    self->raceGui[25] = NewFile(sRaceResourceStrings + 0x549); /* /RaceGUI/LPCounterBoard1P.brres */
                    self->raceGui[26] = NewFile(sRaceResourceStrings + 0x569); /* /RaceGUI/LPCounterFlash1P.brres */
                    self->raceGui[27] = NewFile(sRaceResourceStrings + 0x589); /* /RaceGUI/LPCounterAnim1P.brres */
                    self->raceGui[28] = NewFile(sRaceResourceStrings + 0x5A8); /* /RaceGUI/LPCounterPos1P.brres */
                } else {
                    self->raceGui[25] = NewFile(sRaceResourceStrings + 0x5C6); /* /RaceGUI/LPCounterBoard2P.brres */
                    self->raceGui[26] = NewFile(sRaceResourceStrings + 0x5E6); /* /RaceGUI/LPCounterFlash2P.brres */
                    self->raceGui[27] = NewFile(sRaceResourceStrings + 0x606); /* /RaceGUI/LPCounterAnim2P.brres */
                    if (self->viewCount < 3) {
                        self->raceGui[28] = NewFile(sRaceResourceStrings + 0x625); /* /RaceGUI/LPCounterPos2P.brres */
                    } else {
                        self->raceGui[28] = NewFile(sRaceResourceStrings + 0x643); /* /RaceGUI/LPCounterPos4P.brres */
                    }
                }
                /* Counters and speed display. */
                self->raceGui[30] = NewFile(sRaceResourceStrings + 0x661); /* /RaceGUI/SpeedCounterNumber.brres */
                if (self->viewCount < 2) {
                    self->raceGui[29] = NewFile(sRaceResourceStrings + 0x683); /* /RaceGUI/SpeedCounterBoard1P.brres */
                    self->raceGui[31] = NewFile(sRaceResourceStrings + 0x6A6); /* /RaceGUI/SpeedCounterLamp.brres */
                    self->raceGui[32] = NewFile(sRaceResourceStrings + 0x6C6); /* /RaceGUI/SpeedCounterMeter1P.brres */
                    self->raceGui[33] = NewFile(sRaceResourceStrings + 0x6E9); /* /RaceGUI/SpeedCounterBoardFlash1P.brres */
                    self->raceGui[34] = NewFile(sRaceResourceStrings + 0x711); /* /RaceGUI/SpeedCounterTurboFlash1P.brres */
                    self->raceGui[35] = NewFile(sRaceResourceStrings + 0x739); /* /RaceGUI/SpeedCounterBoardFlashB1P.brres */
                    self->raceGui[36] = NewFile(sRaceResourceStrings + 0x762); /* /RaceGUI/SpeedCounterSpeedGauge1P.brres */
                    self->raceGui[37] = NewFile(sRaceResourceStrings + 0x78A); /* /RaceGUI/SpeedCounterAnim1P.brres */
                    self->raceGui[38] = NewFile(sRaceResourceStrings + 0x7AC); /* /RaceGUI/SpeedCounterPos1P.brres */
                } else {
                    self->raceGui[29] = NewFile(sRaceResourceStrings + 0x7CD); /* /RaceGUI/SpeedCounterBoard2P.brres */
                    self->raceGui[32] = NewFile(sRaceResourceStrings + 0x7F0); /* /RaceGUI/SpeedCounterMeter2P.brres */
                    self->raceGui[33] = NewFile(sRaceResourceStrings + 0x813); /* /RaceGUI/SpeedCounterBoardFlash2P.brres */
                    self->raceGui[34] = NewFile(sRaceResourceStrings + 0x83B); /* /RaceGUI/SpeedCounterTurboFlash2P.brres */
                    self->raceGui[35] = NewFile(sRaceResourceStrings + 0x863); /* /RaceGUI/SpeedCounterBoardFlashB2P.brres */
                    self->raceGui[36] = NewFile(sRaceResourceStrings + 0x88C); /* /RaceGUI/SpeedCounterSpeedGauge2P.brres */
                    self->raceGui[37] = NewFile(sRaceResourceStrings + 0x8B4); /* /RaceGUI/SpeedCounterAnim2P.brres */
                    if (self->viewCount < 3) {
                        self->raceGui[38] = NewFile(sRaceResourceStrings + 0x8D6); /* /RaceGUI/SpeedCounterPos2P.brres */
                    } else {
                        self->raceGui[38] = NewFile(sRaceResourceStrings + 0x8F7); /* /RaceGUI/SpeedCounterPos4P.brres */
                    }
                }
                if (self->viewCount >= 2) {
                    self->raceGui[39] = NewFile(sRaceResourceStrings + 0x918); /* /RaceGUI/MonsterStatusSlash.brres */
                }
                /* Values of the monster. */
                self->raceGui[40] = NewFile(sRaceResourceStrings + 0x93A); /* /RaceGUI/MonsterStatusHP.brres */
                self->raceGui[41] = NewFile(sRaceResourceStrings + 0x959); /* /RaceGUI/MonsterStatusAnim.brres */
                self->raceGui[42] = NewFile(sRaceResourceStrings + 0x97A); /* /RaceGUI/MonsterStatusPos.brres */
                /* List of racers; with three or four views there is a short one. */
                if (self->viewCount < 3) {
                    self->raceGui[43] = NewFile(sRaceResourceStrings + 0x99A); /* /RaceGUI/RankStatus.brres */
                    self->raceGui[44] = NewFile(sRaceResourceStrings + 0x9B4); /* /RaceGUI/RankStatusMonster.brres */
                    self->raceGui[45] = NewFile(sRaceResourceStrings + 0x9D5); /* /RaceGUI/RankSetPlace.brres */
                    self->raceGui[46] = NewFile(sRaceResourceStrings + 0x9F1); /* /RaceGUI/RankHand.brres */
                    self->raceGui[47] = NewFile(sRaceResourceStrings + 0xA09); /* /RaceGUI/RankFinish.brres */
                    self->raceGui[48] = NewFile(sRaceResourceStrings + 0xA23); /* /RaceGUI/RankEff.brres */
                    self->raceGui[49] = NewFile(sRaceResourceStrings + 0xA3A); /* /RaceGUI/RankEffHit.brres */
                    self->raceGui[50] = NewFile(sRaceResourceStrings + 0xA54); /* /RaceGUI/RankEffCrash.brres */
                    self->raceGui[54] = NewFile(sRaceResourceStrings + 0xA70); /* /RaceGUI/RankAnim1P.brres */
                    self->raceGui[55] = NewFile(sRaceResourceStrings + 0xA8A); /* /RaceGUI/RankEffAnim.brres */
                    if (self->viewCount < 2) {
                        self->raceGui[56] = NewFile(sRaceResourceStrings + 0xAA5); /* /RaceGUI/RankPos1P.brres */
                        self->raceGui[57] = NewFile(sRaceResourceStrings + 0xABE); /* /RaceGUI/RankEffPos1P.brres */
                    } else {
                        self->raceGui[56] = NewFile(sRaceResourceStrings + 0xADA); /* /RaceGUI/RankPos2P.brres */
                        self->raceGui[57] = NewFile(sRaceResourceStrings + 0xAF3); /* /RaceGUI/RankEffPos2P.brres */
                    }
                } else {
                    self->raceGui[51] = NewFile(sRaceResourceStrings + 0xB0F); /* /RaceGUI/RankWindow4P.brres */
                    self->raceGui[52] = NewFile(sRaceResourceStrings + 0xB2B); /* /RaceGUI/RankRank4P.brres */
                    self->raceGui[53] = NewFile(sRaceResourceStrings + 0xB45); /* /RaceGUI/RankMap4P.brres */
                    self->raceGui[54] = NewFile(sRaceResourceStrings + 0xB5E); /* /RaceGUI/RankAnim4P.brres */
                    self->raceGui[56] = NewFile(sRaceResourceStrings + 0xB78); /* /RaceGUI/RankPos4P.brres */
                }
                /* Large messages such as lap and goal. */
                self->raceGui[59] = NewFile(sRaceResourceStrings + 0xB91); /* /RaceGUI/AttentionLapModel.brres */
                if (self->viewCount < 2) {
                    self->raceGui[58] = NewFile(sRaceResourceStrings + 0xBB2); /* /RaceGUI/AttentionModel1P.brres */
                    self->raceGui[60] = NewFile(sRaceResourceStrings + 0xBD2); /* /RaceGUI/AttentionAnim1P.brres */
                    self->raceGui[61] = NewFile(sRaceResourceStrings + 0xBF1); /* /RaceGUI/AttentionPos1P.brres */
                    self->raceGui[62] = NewFile(sRaceResourceStrings + 0xC0F); /* /RaceGUI/AttentionLapPos1P.brres */
                } else {
                    self->raceGui[60] = NewFile(sRaceResourceStrings + 0xC30); /* /RaceGUI/AttentionAnim2P.brres */
                    if (self->viewCount < 3) {
                        self->raceGui[58] = NewFile(sRaceResourceStrings + 0xC4F); /* /RaceGUI/AttentionModel2P.brres */
                        self->raceGui[61] = NewFile(sRaceResourceStrings + 0xC6F); /* /RaceGUI/AttentionPos2P.brres */
                        self->raceGui[62] = NewFile(sRaceResourceStrings + 0xC8D); /* /RaceGUI/AttentionLapPos2P.brres */
                    } else {
                        self->raceGui[58] = NewFile(sRaceResourceStrings + 0xCAE); /* /RaceGUI/AttentionModel4P.brres */
                        self->raceGui[61] = NewFile(sRaceResourceStrings + 0xCCE); /* /RaceGUI/AttentionPos4P.brres */
                        self->raceGui[62] = NewFile(sRaceResourceStrings + 0xCEC); /* /RaceGUI/AttentionLapPos4P.brres */
                    }
                }
                /* Deck, map and small messages. */
                self->raceGui[63] = NewFile(sRaceResourceStrings + 0xD0D); /* /RaceGUI/DeckCard.brres */
                self->raceGui[64] = NewFile(sRaceResourceStrings + 0xD25); /* /RaceGUI/DeckFlash.brres */
                self->raceGui[65] = NewFile(sRaceResourceStrings + 0xD3E); /* /RaceGUI/DeckRestriction.brres */
                if (self->viewCount < 2) {
                    self->raceGui[66] = NewFile(sRaceResourceStrings + 0xD5D); /* /RaceGUI/DeckAnim1P.brres */
                    self->raceGui[67] = NewFile(sRaceResourceStrings + 0xD77); /* /RaceGUI/DeckPos1P.brres */
                } else {
                    self->raceGui[66] = NewFile(sRaceResourceStrings + 0xD90); /* /RaceGUI/DeckAnim2P.brres */
                    if (self->viewCount < 3) {
                        self->raceGui[67] = NewFile(sRaceResourceStrings + 0xDAA); /* /RaceGUI/DeckPos2P.brres */
                    } else {
                        self->raceGui[67] = NewFile(sRaceResourceStrings + 0xDC3); /* /RaceGUI/DeckPos4P.brres */
                    }
                }
                self->raceGui[68] = NewFile(sRaceResourceStrings + 0xDDC); /* /RaceGUI/MapModel.brres */
                if (self->viewCount < 2) {
                    self->raceGui[69] = NewFile(sRaceResourceStrings + 0xDF4); /* /RaceGUI/MapPos1P.brres */
                } else if (self->viewCount < 3) {
                    self->raceGui[69] = NewFile(sRaceResourceStrings + 0xE0C); /* /RaceGUI/MapPos2P.brres */
                } else {
                    self->raceGui[69] = NewFile(sRaceResourceStrings + 0xE24); /* /RaceGUI/MapPos4P.brres */
                }
                self->raceGui[70] = NewFile(sRaceResourceStrings + 0xE3C); /* /RaceGUI/MessageCard.brres */
                if (self->viewCount < 2) {
                    self->raceGui[71] = NewFile(sRaceResourceStrings + 0xE57); /* /RaceGUI/MessagePos1P.brres */
                } else if (self->viewCount < 3) {
                    self->raceGui[71] = NewFile(sRaceResourceStrings + 0xE73); /* /RaceGUI/MessagePos2P.brres */
                } else {
                    self->raceGui[71] = NewFile(sRaceResourceStrings + 0xE8F); /* /RaceGUI/MessagePos4P.brres */
                }
                if (self->viewCount < 2) {
                    self->raceGui[72] = NewFile(sRaceResourceStrings + 0xEAB); /* /RaceGUI/DWheelModel1P.brres */
                } else {
                    self->raceGui[72] = NewFile(sRaceResourceStrings + 0xEC8); /* /RaceGUI/DWheelModel2P.brres */
                }
                self->raceGui[73] = NewFile(sRaceResourceStrings + 0xEE5); /* /RaceGUI/DWheelAnim.brres */
                self->raceGui[74] = NewFile(sRaceResourceStrings + 0xEFF); /* /RaceGUI/CourseIntroductionPos.brres */
                if (self->mode == 0) {
                    self->raceGui[75] = NewFile(sRaceResourceStrings + 0xF24); /* /RaceGUI/BikeIntroductionPlayer.brres */
                    self->raceGui[76] = NewFile(sRaceResourceStrings + 0xF4A); /* /RaceGUI/BikeIntroductionCom.brres */
                    self->raceGui[77] = NewFile(sRaceResourceStrings + 0xF6D); /* /RaceGUI/BikeIntroductionStoryPos.brres */
                } else {
                    self->raceGui[77] = NewFile(sRaceResourceStrings + 0xF95); /* /RaceGUI/BikeIntroductionVSPos.brres */
                }
                /* Time display of the time attack. */
                if (self->gameMode == 3) {
                    self->raceGui[78] = NewFile(sRaceResourceStrings + 0xFBA); /* /RaceGUI/TestLightingAnim.brres */
                    self->raceGui[79] = NewFile(sRaceResourceStrings + 0xFDA); /* /RaceGUI/TestLightingPos.brres */
                }
                /* Screens after the race. */
                self->raceGui[80] = NewFile(sRaceResourceStrings + 0xFF9); /* /RaceGUI/ResultRankModel.brres */
                self->raceGui[81] = NewFile(sRaceResourceStrings + 0x1018); /* /RaceGUI/ResultRankPos.brres */
                if ((u32)self->mode <= 1) {
                    self->raceGui[82] = NewFile(sRaceResourceStrings + 0x1035); /* /RaceGUI/ResultMenuStoryPos.brres */
                } else {
                    self->raceGui[82] = NewFile(sRaceResourceStrings + 0x1057); /* /RaceGUI/ResultMenuVSPos.brres */
                }
                self->raceGui[83] = NewFile(sRaceResourceStrings + 0x1076); /* /RaceGUI/ResultMenuReplayPos.brres */
                if (self->gameMode != 2 && self->gameMode != 3 && self->gameMode != 4 && (self->mode != 2 || self->viewCount < 2)) {
                    self->raceGui[84] = NewFile(sRaceResourceStrings + 0x1099); /* /RaceGUI/BPGetBack.brres */
                    self->raceGui[85] = NewFile(sRaceResourceStrings + 0x10B2); /* /RaceGUI/BPGetPos.brres */
                }
                /* Pause menu; the tutorial has more buttons and its own window. */
                self->raceGui[86] = NewFile(sRaceResourceStrings + 0x10CA); /* /RaceGUI/PauseBack.brres */
                self->raceGui[91] = NewFile(sRaceResourceStrings + 0x10E3); /* /RaceGUI/PausePos.brres */
                if (self->gameMode == 2) {
                    self->raceGui[87] = NewFile(sRaceResourceStrings + 0x10FB); /* /RaceGUI/PauseBtn1A.brres */
                    self->raceGui[88] = NewFile(sRaceResourceStrings + 0x1115); /* /RaceGUI/PauseBtn1B.brres */
                    self->raceGui[89] = NewFile(sRaceResourceStrings + 0x112F); /* /RaceGUI/PauseBtn1A_c.brres */
                    self->raceGui[90] = NewFile(sRaceResourceStrings + 0x114B); /* /RaceGUI/PauseBtn1B_c.brres */
                    self->raceGui[92] = NewFile(sRaceResourceStrings + 0x1167); /* /RaceGUI/PauseTutorialQPos.brres */
                }
                if (self->gameMode == 2) {
                    self->raceGui[93] = NewFile(sRaceResourceStrings + 0x1188); /* /RaceGUI/TutorialPos.brres */
                }
                if (self->gameMode != 2) {
                    self->raceGui[94] = NewFile(sRaceResourceStrings + 0x11A3); /* /RaceGUI/ReplayPos.brres */
                }
                if (self->viewCount < 3) {
                    if (self->viewCount < 2) {
                        self->raceGui[95] = NewFile(sRaceResourceStrings + 0x11BC); /* /RaceGUI/CutInMCModel1P.brres */
                        self->raceGui[96] = NewFile(sRaceResourceStrings + 0x11DA); /* /RaceGUI/CutInChrModel1P.brres */
                        self->raceGui[97] = NewFile(sRaceResourceStrings + 0x11F9); /* /RaceGUI/CutInAnim1P.brres */
                    } else {
                        self->raceGui[95] = NewFile(sRaceResourceStrings + 0x1214); /* /RaceGUI/CutInMCModel2P.brres */
                        self->raceGui[96] = NewFile(sRaceResourceStrings + 0x1232); /* /RaceGUI/CutInChrModel2P.brres */
                        self->raceGui[97] = NewFile(sRaceResourceStrings + 0x1251); /* /RaceGUI/CutInAnim2P.brres */
                    }
                    /* Pictures of the racers (cut-ins). */
                    self->raceGui[98] = NewFile(sRaceResourceStrings + 0x126C); /* /RaceGUI/CutInTex.brres */
                    self->raceGui[99] = NewFile(sRaceResourceStrings + 0x1284); /* /RaceGUI/CutInPos.brres */
                }
        }
        /* Bike shadow, draw points, action points and goal line. */
        if (self->loadCommon) {
                self->bikeShadow = NewFile(sRaceResourceStrings + 0x129C); /* /Bike/Shadow.brres */
                self->drawPointModel = NewFile(sRaceResourceStrings + 0x12AF); /* /RaceData/o00_Dpoint.brres */
                self->actionPointModel = NewFile(sRaceResourceStrings + 0x12CA); /* /RaceData/o01_Apoint.brres */
                self->goalLine = NewFile(sRaceResourceStrings + 0x12E5); /* /RaceData/o02_Gline.brres */
        }

        /* Card rules and priorities, only when computer racers take part. */
        if (self->aiCardProfile[0] >= 0) {
            NEW_FILE(self->aiCardReq, sRaceResourceStrings + 0x12FF)
            NEW_FILE(self->aiCardNG[0], sRaceResourceStrings + 0x1319)
            NEW_FILE(self->aiCardNG[1], sRaceResourceStrings + 0x1339)
            NEW_FILE(self->aiCardNG[2], sRaceResourceStrings + 0x1357)
            for (s32 i = 0; i < 7; i++) {
                if (self->aiCardProfile[i] >= 0) {
                    void *file = operator_new(0x10C, 1);
                    if (file != NULL) {
                        file = File_ctorPriority(file, sAiCardPriorityPaths[self->aiCardProfile[i]], 1, 1);
                    }
                    self->aiCardPriority[i] = file;
                }
            }
            NEW_FILE(self->aiDifficult, sRaceResourceStrings + 0x1374)
        }

        {
            s16 effectCount = EffectList_GetEffectCount(self->effectList);
            /* Every effect is made of three files. */
            s32 fileCount = effectCount * 3;
            self->effectFiles = (void **)operator_new_array(fileCount * 4, 1);
            self->effectFileCount = fileCount;
            for (s32 i = 0; i < effectCount; i++) {
                const char *filePath = EffectList_GetPathA(self->effectList, i);
                for (s32 j = 0; j < 3; j++) {
                    char effectPath[0x80];
                    s32 slot = j + i * 3;
                    sprintf(effectPath, sRaceResourceStrings + 0x1388, filePath, sEffectFileExts[j]);
                    NEW_FILE(self->effectFiles[slot], effectPath)
                }
            }
        }
        /* Models that belong to effects. */
        self->modelEffectCount = EffectList_GetModelCount(self->effectList);
        self->modelEffects = (void **)operator_new_array(self->modelEffectCount * 4, 1);
        for (s32 i = 0; i < self->modelEffectCount; i++) {
            const char *modelPath = EffectList_GetPathB(self->effectList, i);
            NEW_FILE(self->modelEffects[i], modelPath)
        }
        {
            void *info = operator_new(0x10, 1);
            if (info != NULL) {
                info = MonsterInfo_ctor(info);
            }
            self->monsterInfo = info;
        }
        if (self->useDebugFiles) {
            MonsterInfo_Load(self->monsterInfo, sRaceResourceStrings + 0x138D);
        } else {
            MonsterInfo_Load(self->monsterInfo, sRaceResourceStrings + 0x13A9);
        }
        /* Camera files: solidVersion needs the character intro, all others the common start camera. */
        if (self->solidVersion) {
            NEW_FILE(self->introBase, sRaceResourceStrings + 0x13BF)
            NEW_FILE(self->chrStartCam, sRaceResourceStrings + 0x13D8)
        } else {
            NEW_FILE(self->startCam, sRaceResourceStrings + 0x13F6)
        }
        NEW_FILE(self->summonCam, sRaceResourceStrings + 0x1410)
        NEW_FILE(self->lensFlare, sRaceResourceStrings + 0x142B)
        /* Game mode 2 = tutorial: load its lessons as well. */
        if (self->gameMode == 2) {
            void *data = operator_new(0xC, 1);
            if (data != NULL) {
                data = TutorialData_ctor(data);
            }
            self->tutorialData = data;
            TutorialData_LoadRequest(self->tutorialData);
        }
        if (!SoundManager_IsGroupLoaded(gSoundManager)) {
            SoundManager_LoadGroup(gSoundManager, 0);
        }
        self->state = 4;
    }
}
}
#pragma cplusplus reset
