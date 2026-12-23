/* game/race1/race_race_resource_part3.c  0x8004A3B0-0x8004A74C. File name and borders are suggestions; see docs/regions/race1.md. */
#include "wb/race1.h"

s32 File_GetData(void *arg0);
s32 File_GetSize(void *arg0);
s32 RaceResource_GetAICardNG(RaceResource *self, s32 arg1);
void *RaceResource_GetAICardPriority(RaceResource *self, s32 profile);
s32 RaceResource_GetAICardReq(RaceResource *self);
s32 RaceResource_GetAIDifficult(RaceResource *self);
s32 RaceResource_GetAIDifficultSize(RaceResource *self);
s32 RaceResource_GetAPoint(RaceResource *self);
void *RaceResource_GetBikeModel(RaceResource *self, s32 entry, s32 detail);
s32 RaceResource_GetBikeShadow(RaceResource *self);
void *RaceResource_GetBikeTexture(RaceResource *self, s32 entry, s32 detail);
s32 RaceResource_GetChrStartCam(RaceResource *self);
s32 RaceResource_GetDPoint(RaceResource *self);
s32 RaceResource_GetGoalLine(RaceResource *self);
s32 RaceResource_GetIntroBase(RaceResource *self);
s32 RaceResource_GetLensFlare(RaceResource *self);
void *RaceResource_GetMonsterModel(RaceResource *self, s32 entry, s32 detail);
s32 RaceResource_GetMonsterModelSize(RaceResource *self, s32 card, s32 detail);
void *RaceResource_GetMonsterTexture(RaceResource *self, s32 entry, s32 detail);
s32 RaceResource_GetRaceGuiFile(RaceResource *self, s32 arg1);
s32 RaceResource_GetRaceGuiFileSize(RaceResource *self, s32 arg1);
s32 RaceResource_GetRaceGuiTexture(RaceResource *self);
void *RaceResource_GetRiderModel(RaceResource *self, s32 entry, s32 detail);
void *RaceResource_GetRiderTexture(RaceResource *self, s32 entry, s32 detail);
s32 RaceResource_GetStageAIPath(RaceResource *self);
s32 RaceResource_GetStageArea(RaceResource *self, s32 *arg1);
s32 RaceResource_GetStageCam(RaceResource *self);
s32 RaceResource_GetStageHit(RaceResource *self);
s32 RaceResource_GetStageInfo(RaceResource *self, s32 *arg1);
s32 RaceResource_GetStageModel(RaceResource *self);
s32 RaceResource_GetStageOutlinePath(RaceResource *self, s32 arg1);
s32 RaceResource_GetStagePath(RaceResource *self);
s32 RaceResource_GetStagePos(RaceResource *self);
s32 RaceResource_GetStageSky(RaceResource *self);
s32 RaceResource_GetStartCam(RaceResource *self);
s32 RaceResource_GetSummonCam(RaceResource *self);
s32 RaceResource_IsLoaded(s32 *arg0);

/* 8004A3B0 size 0x14 proven: returns state == 5 */
s32 RaceResource_IsLoaded(s32 *arg0) {
    return (*arg0 - 5) == 0;
}

/* 8004A3C4 size 0x18 proven: bike model file slot +4 */
#define File_GetData ((void * (*)(void *file))File_GetData)
/* Returns the bike model of a racer. detail is 0 or 1. */
void *RaceResource_GetBikeModel(RaceResource *self, s32 entry, s32 detail) {
    return File_GetData(self->bikeModel[detail][entry]);
}
#undef File_GetData

/* 8004A3DC size 0x18 proven: bike texture file slot +0x5A0 */
/* Returns the texture resource for the bike of a racer. detail is 0 or 1. */
void *RaceResource_GetBikeTexture(RaceResource *self, s32 entry, s32 detail) {
    return self->bikeTexture[detail][entry];
}

/* 8004A3F4 size 0x18 proven: rider model file slot +0x84 */
#define File_GetData ((void * (*)(void *file))File_GetData)
/* Returns the rider model of a racer. detail is 0 or 1. */
void *RaceResource_GetRiderModel(RaceResource *self, s32 entry, s32 detail) {
    return File_GetData(self->riderModel[detail][entry]);
}
#undef File_GetData

/* 8004A40C size 0x18 proven: rider texture file slot +0x5E0 */
/* Returns the texture resource for the rider of a racer. detail is 0 or 1. */
void *RaceResource_GetRiderTexture(RaceResource *self, s32 entry, s32 detail) {
    return self->riderTexture[detail][entry];
}

/* 8004A424 size 0x8 proven: StageModel_LZ.bin slot */
s32 RaceResource_GetStageModel(RaceResource *self) {
    return File_GetData(self->stageModel);
}

/* 8004A42C size 0x18 proven: stage sky file slot */
s32 RaceResource_GetStageSky(RaceResource *self) {
    void *temp_r3;

    temp_r3 = self->stageSky;
    if (temp_r3 != NULL) {
        return File_GetData(temp_r3);
    }
    return 0;
}

/* 8004A444 size 0x18 proven: stage position file slot */
s32 RaceResource_GetStagePos(RaceResource *self) {
    void *temp_r3;

    temp_r3 = self->stagePos;
    if (temp_r3 != NULL) {
        return File_GetData(temp_r3);
    }
    return 0;
}

/* 8004A45C size 0x64 proven: StageArea.txt slot and size */
s32 RaceResource_GetStageArea(RaceResource *self, s32 *arg1) {
    void *temp_r0;

    temp_r0 = self->stageArea;
    if (temp_r0 != NULL) {
        if (arg1 != NULL) {
            *arg1 = File_GetSize(temp_r0);
        }
        return File_GetData(self->stageArea);
    }
    return 0;
}

/* 8004A4C0 size 0x64 proven: stage info text slot and size */
s32 RaceResource_GetStageInfo(RaceResource *self, s32 *arg1) {
    if ((void *) self->stageArea != NULL) {
        if (arg1 != NULL) {
            *arg1 = File_GetSize(self->stageInfo);
        }
        return File_GetData(self->stageInfo);
    }
    return 0;
}

/* 8004A524 size 0x18 proven: stage camera file slot */
s32 RaceResource_GetStageCam(RaceResource *self) {
    void *temp_r3;

    temp_r3 = self->stageCam;
    if (temp_r3 != NULL) {
        return File_GetData(temp_r3);
    }
    return 0;
}

/* 8004A53C size 0x10 proven: race GUI file slot +0x11C[i] */
s32 RaceResource_GetRaceGuiFile(RaceResource *self, s32 arg1) {
    return File_GetData(self->raceGui[arg1]);
}

/* 8004A54C size 0x10 proven: size of the same slot */
s32 RaceResource_GetRaceGuiFileSize(RaceResource *self, s32 arg1) {
    return File_GetSize(self->raceGui[arg1]);
}

/* 8004A55C size 0x18 proven: monster model slot +0x2AC, per level of detail */
#define File_GetData ((void * (*)(void *file))File_GetData)
/* Returns a monster model. entry is the number of the monster in the resource list, detail is 0 or 1. */
void *RaceResource_GetMonsterModel(RaceResource *self, s32 entry, s32 detail) {
    return File_GetData(self->monsterModel[detail][entry]);
}
#undef File_GetData

/* 8004A574 size 0x18 proven: size of the same slot */
#define File_GetSize ((s32 (*)(void *file))File_GetSize)
/* Returns the size of a monster model file in bytes. */
s32 RaceResource_GetMonsterModelSize(RaceResource *self, s32 card, s32 detail) {
    return File_GetSize(self->monsterModel[detail][card]);
}
#undef File_GetSize

/* 8004A58C size 0x18 proven: monster texture slot +0x620 */
/* Returns the texture resource of a monster. detail is 0 or 1. */
void *RaceResource_GetMonsterTexture(RaceResource *self, s32 entry, s32 detail) {
    return self->monsterTexture[detail][entry];
}

/* 8004A5A4 size 0x8 proven: Shadow.brres slot */
s32 RaceResource_GetBikeShadow(RaceResource *self) {
    return File_GetData(self->bikeShadow);
}

/* 8004A5AC size 0x8 proven: o00_Dpoint slot */
s32 RaceResource_GetDPoint(RaceResource *self) {
    return File_GetData(self->drawPointModel);
}

/* 8004A5B4 size 0x8 proven: o01_Apoint slot */
s32 RaceResource_GetAPoint(RaceResource *self) {
    return File_GetData(self->actionPointModel);
}

/* 8004A5BC size 0x8 proven: RaceGUITex slot */
s32 RaceResource_GetRaceGuiTexture(RaceResource *self) {
    return (s32) self->raceGuiTexture;
}

/* 8004A5C4 size 0x1C proven: w99_Base slot */
s32 RaceResource_GetIntroBase(RaceResource *self) {
    void *temp_r3;

    temp_r3 = self->introBase;
    if (temp_r3 == NULL) {
        return 0;
    }
    return File_GetData(temp_r3);
}

/* 8004A5E0 size 0x1C proven: character start camera slot */
s32 RaceResource_GetChrStartCam(RaceResource *self) {
    void *temp_r3;

    temp_r3 = self->chrStartCam;
    if (temp_r3 == NULL) {
        return 0;
    }
    return File_GetData(temp_r3);
}

/* 8004A5FC size 0x1C proven: start camera slot */
s32 RaceResource_GetStartCam(RaceResource *self) {
    void *temp_r3;

    temp_r3 = self->startCam;
    if (temp_r3 == NULL) {
        return 0;
    }
    return File_GetData(temp_r3);
}

/* 8004A618 size 0x1C proven: o02_Gline slot */
s32 RaceResource_GetGoalLine(RaceResource *self) {
    void *temp_r3;

    temp_r3 = self->goalLine;
    if (temp_r3 == NULL) {
        return 0;
    }
    return File_GetData(temp_r3);
}

/* 8004A634 size 0x1C proven: summon camera slot */
s32 RaceResource_GetSummonCam(RaceResource *self) {
    void *temp_r3;

    temp_r3 = self->summonCam;
    if (temp_r3 == NULL) {
        return 0;
    }
    return File_GetData(temp_r3);
}

/* 8004A650 size 0x1C proven: lens flare slot */
s32 RaceResource_GetLensFlare(RaceResource *self) {
    void *temp_r3;

    temp_r3 = self->lensFlare;
    if (temp_r3 == NULL) {
        return 0;
    }
    return File_GetData(temp_r3);
}

/* 8004A66C size 0x18 proven: AI card request file slot */
s32 RaceResource_GetAICardReq(RaceResource *self) {
    void *temp_r3;

    temp_r3 = self->aiCardReq;
    if (temp_r3 != NULL) {
        return File_GetData(temp_r3);
    }
    return 0;
}

/* 8004A684 size 0x20 proven: AI card NG list slot (monster, magic, trap) */
s32 RaceResource_GetAICardNG(RaceResource *self, s32 arg1) {
    void *temp_r3;

    temp_r3 = self->aiCardNG[arg1];
    if (temp_r3 != NULL) {
        return File_GetData(temp_r3);
    }
    return 0;
}

/* 8004A6A4 size 0x40 proven: .apr file slot chosen by deck profile */
#define File_GetData ((void * (*)(void *file))File_GetData)
/* Returns the priority table of a card profile for computer racers, or NULL if this profile was not loaded. */
void *RaceResource_GetAICardPriority(RaceResource *self, s32 profile) {
    s32 i;

    for (i = 0; i < 7; i++) {
        if (profile == self->aiCardProfile[i]) {
            return File_GetData(self->aiCardPriority[i]);
        }
    }
    return NULL;
}
#undef File_GetData

/* 8004A6E4 size 0x18 proven: AI difficulty file slot */
s32 RaceResource_GetAIDifficult(RaceResource *self) {
    void *temp_r3;

    temp_r3 = self->aiDifficult;
    if (temp_r3 != NULL) {
        return File_GetData(temp_r3);
    }
    return 0;
}

/* 8004A6FC size 0x18 proven: size of the same slot */
s32 RaceResource_GetAIDifficultSize(RaceResource *self) {
    void *temp_r3;

    temp_r3 = self->aiDifficult;
    if (temp_r3 != NULL) {
        return File_GetSize(temp_r3);
    }
    return 0;
}

/* 8004A714 size 0x8 proven: stage HIT file slot */
s32 RaceResource_GetStageHit(RaceResource *self) {
    return File_GetData(self->stageHit);
}

/* 8004A71C size 0x18 proven: stage .pth slot */
s32 RaceResource_GetStagePath(RaceResource *self) {
    void *temp_r3;

    temp_r3 = self->stagePath;
    if (temp_r3 != NULL) {
        return File_GetData(temp_r3);
    }
    return 0;
}

/* 8004A734 size 0x8 proven: stage AI .pth slot */
s32 RaceResource_GetStageAIPath(RaceResource *self) {
    return File_GetData(self->stageAiPath);
}

/* 8004A73C size 0x10 proven: stage left and right outline .pth slot */
s32 RaceResource_GetStageOutlinePath(RaceResource *self, s32 arg1) {
    return File_GetData(self->stageOutline[arg1]);
}
