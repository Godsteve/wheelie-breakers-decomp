/* game/race1/race_race_resource_part5.c  0x8004D7B4-0x8004D914. File name and borders are suggestions; see docs/regions/race1.md. */
#include "wb/race1.h"

s32 FileManager_AddArchive(void *arg0, s32 arg1);
s32 File_GetData(void *arg0);
s32 File_GetStatus(void *arg0);
void RaceResource_LoadIndividualFiles(RaceResource *self);
void RaceResource_UpdateArchiveLoad(RaceResource *self);
extern void *g_fileManager;

/* 8004D7B4 size 0x160 proven: waits for the archives and mounts them */
void RaceResource_UpdateArchiveLoad(RaceResource *self) {
    s32 var_r31;
    void *temp_r0;
    void *temp_r3;
    void *temp_r3_2;
    void *temp_r3_3;
    void *temp_r3_4;
    void *temp_r3_5;
    void *temp_r3_6;
    void *temp_r3_7;
    void *temp_r3_8;
    void *temp_r3_9;

    var_r31 = 0;
    temp_r0 = self->monsterArchive;
    if ((temp_r0 != NULL) && (File_GetStatus(temp_r0) != 0)) {
        var_r31 = 1;
    }
    temp_r3 = self->raceGuiArchive;
    if ((temp_r3 != NULL) && (File_GetStatus(temp_r3) != 0)) {
        var_r31 = 1;
    }
    temp_r3_2 = self->effectArchive;
    if ((temp_r3_2 != NULL) && (File_GetStatus(temp_r3_2) != 0)) {
        var_r31 = 1;
    }
    temp_r3_3 = self->raceCommonArchive;
    if ((temp_r3_3 != NULL) && (File_GetStatus(temp_r3_3) != 0)) {
        var_r31 = 1;
    }
    temp_r3_4 = self->stageCommonArchive;
    if ((temp_r3_4 != NULL) && (File_GetStatus(temp_r3_4) != 0)) {
        var_r31 = 1;
    }
    if (var_r31 == 0) {
        temp_r3_5 = self->monsterArchive;
        if (temp_r3_5 != NULL) {
            FileManager_AddArchive(g_fileManager, File_GetData(temp_r3_5));
        }
        temp_r3_6 = self->raceGuiArchive;
        if (temp_r3_6 != NULL) {
            FileManager_AddArchive(g_fileManager, File_GetData(temp_r3_6));
        }
        temp_r3_7 = self->effectArchive;
        if (temp_r3_7 != NULL) {
            FileManager_AddArchive(g_fileManager, File_GetData(temp_r3_7));
        }
        temp_r3_8 = self->raceCommonArchive;
        if (temp_r3_8 != NULL) {
            FileManager_AddArchive(g_fileManager, File_GetData(temp_r3_8));
        }
        temp_r3_9 = self->stageCommonArchive;
        if (temp_r3_9 != NULL) {
            FileManager_AddArchive(g_fileManager, File_GetData(temp_r3_9));
        }
        RaceResource_LoadIndividualFiles(self);
    }
}
