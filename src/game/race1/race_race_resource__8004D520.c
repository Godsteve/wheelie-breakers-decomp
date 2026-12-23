/* game/race1/race_race_resource__8004D520.c: RaceResource_LoadArchives. Belongs to game/race1/race_race_resource.c, kept apart because its declarations differ from its neighbours'. */
/* 8004D520 size 0x294 proven: opens MonsterH512_LZ, RaceGUI*_LZ, Effect_LZ, RaceCommon.arc, StageCom.arc */
#include "wb/race1.h"

extern char sMonsterArchivePaths[3][64];
extern char sRaceGuiArchivePaths[6][64];
extern char sRaceFilePaths[][32];
extern char sRaceResourceStrings[];
void *operator_new(u32 size, s32 heap);
void *File_ctorEx(void *self, const char *path, u8 async, u8 decompress, s8 priority);
void *File_ctorPriority(void *self, const char *path, u8 async, s8 priority);
s32 sprintf(char *out, const char *format, ...);

typedef struct RaceResourceView {
    s32 state;            /* 0x0 */
    u8 unk4[0x500];
    void *monsterArchive; /* 0x504 */
    void *raceGuiArchive;
    void *effectArchive;
    void *raceCommonArchive;
    void *stageCommonArchive;
    u8 unk518[0x210];
    u8 lightStage;        /* 0x728 */
    u8 solidVersion;      /* 0x729 */
    u8 unk72A[6];
    s32 mode;             /* 0x730 */
    s32 stageNo;
    s32 racerCount;
    s32 viewCount;        /* 0x73C */
} RaceResourceView;

/* Asks for the big archives that hold many race files at once: monsters, display, effects, common files and
 * course. Which version is loaded depends on the kind of race and the number of split screens. */
void RaceResource_LoadArchives(RaceResourceView *self) {
    char path[0x78];
    void *file;
    s32 kind;

    /* Monsters: 0 = detailed with 512 textures, 1 = detailed with 256 textures, 2 = simple with 128 textures. */
    if (self->viewCount == 1) {
        /* One view: story and races with up to four racers use the finest set. */
        if (self->mode == 0) {
            kind = 0;
        } else if (self->racerCount <= 4) {
            kind = 0;
        } else {
            kind = 1;
        }
    } else {
        kind = self->viewCount == 2 ? 1 : 2;
    }
    file = operator_new(0x10C, 1);
    if (file != NULL) {
        file = File_ctorEx(file, sMonsterArchivePaths[kind], 1, 1, 1);
    }
    self->monsterArchive = file;
    /* Display: 0 story, 1 Grand Prix and other modes, 2 to 4 versus for one, two, or three and four players, 5 mode 4. */
    if (self->mode == 0) {
        kind = 0;
    } else if (self->mode == 1) {
        kind = 1;
    } else if (self->mode == 2) {
        if (self->viewCount == 1) {
            kind = 2;
        } else if (self->viewCount == 2) {
            kind = 3;
        } else {
            kind = 4;
        }
    } else {
        kind = self->mode == 4 ? 5 : 1;
    }
    file = operator_new(0x10C, 1);
    if (file != NULL) {
        file = File_ctorEx(file, sRaceGuiArchivePaths[kind], 1, 1, 1);
    }
    self->raceGuiArchive = file;
    file = operator_new(0x10C, 1);
    if (file != NULL) {
        file = File_ctorEx(file, sRaceResourceStrings + 0x1445, 1, 1, 1);
    }
    self->effectArchive = file;
    /* Common files; the version with "Solid" in its name also has the character intro. */
    if (self->solidVersion) {
        file = operator_new(0x10C, 1);
        if (file != NULL) {
            file = File_ctorPriority(file, sRaceResourceStrings + 0x145C, 1, 1);
        }
        self->raceCommonArchive = file;
    } else {
        file = operator_new(0x10C, 1);
        if (file != NULL) {
            file = File_ctorPriority(file, sRaceResourceStrings + 0x147A, 1, 1);
        }
        self->raceCommonArchive = file;
    }
    /* Course: the L version is the simpler one. */
    if (self->lightStage) {
        sprintf(path, sRaceResourceStrings + 0x1493, sRaceFilePaths[self->stageNo]);
    } else {
        sprintf(path, sRaceResourceStrings + 0x14A3, sRaceFilePaths[self->stageNo]);
    }
    file = operator_new(0x10C, 1);
    if (file != NULL) {
        file = File_ctorPriority(file, path, 1, 1);
    }
    self->stageCommonArchive = file;
    /* State 3: the archives are being loaded. */
    self->state = 3;
}
