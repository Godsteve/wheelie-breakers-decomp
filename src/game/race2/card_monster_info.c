/* game/race2/card_monster_info.c  0x800991F4-0x800993FC. File name and borders are suggestions; see docs/regions/race2.md. */
#include "wb/race2.h"

s32 File_GetData(void *arg0);
s32 File_GetStatus(void *arg0);
s32 File_IsLoaded(void *arg0);
void *File_ctorPriority(void *arg0, s32 arg1, s32 arg2, s8 arg3);
void *File_dtor(void *arg0, s32 arg1);
s32 MonsterInfo_IsBusy(s32 *arg0);
s32 MonsterInfo_IsReady(MonsterInfo *self);
void MonsterInfo_Load(s32 *arg0, s32 arg1);
MonsterInfo *MonsterInfo_ctor(MonsterInfo *self);
s32 *MonsterInfo_dtor(s32 *arg0, s32 arg1);
void __dl__FPv(s32 arg0);
s32 operator_new(s32 arg0, s32 arg1);

/* 800991F4 size 0x14 proven: object that RaceFiles opens on /Card/MonsterInfo.dat */
MonsterInfo *MonsterInfo_ctor(MonsterInfo *self) {
    self->file = NULL;
    self->data = NULL;
    self->actionRecords = NULL;
    return self;
}

/* 80099208 size 0x6C proven: closes file */
s32 *MonsterInfo_dtor(s32 *arg0, s32 arg1) {
    s32 temp_r3;

    if (arg0 != NULL) {
        temp_r3 = *arg0;
        if (temp_r3 != 0) {
            File_dtor((void *) temp_r3, 1);
            *arg0 = 0;
        }
        if (arg1 > 0) {
            __dl__FPv((s32) arg0);
        }
    }
    return arg0;
}

/* 80099274 size 0x68 proven: called with /Card/MonsterInfo.dat or the Debug copy */
void MonsterInfo_Load(s32 *arg0, s32 arg1) {
    s32 var_r3;

    if ((s32) *arg0 == 0) {
        var_r3 = operator_new(0x10C, 1);
        if (var_r3 != 0) {
            var_r3 = File_ctorPriority((void *) var_r3, arg1, 1, 1);
        }
        *arg0 = var_r3;
    }
}

/* 800992DC size 0x84 proven: sets table pointers from count +6 */
/* Returns 1 when the monster action list can be used. The first time the file is found loaded, the places of
 * its tables are worked out. */
s32 MonsterInfo_IsReady(MonsterInfo *self) {
    if (self->data != NULL) {
        return 1;
    }
    if (self->file != NULL && File_IsLoaded(self->file) != 0) {
        u8 *data = (u8 *) File_GetData(self->file);
        /* Behind the 0xC byte header lie the action records (0x114 bytes each) and then the racer effect records. */
        u8 *next = data + 0xC;

        self->data = data;
        self->actionRecords = next;
        next += M2C_FIELD(data, s16 *, 6) * 0x114;
        self->racerEffectRecords = next;
        return 1;
    }
    return 0;
}

/* 80099360 size 0x40 likely: file still loading | live: ran only where expected */
s32 MonsterInfo_IsBusy(s32 *arg0) {
    s32 temp_r3;

    temp_r3 = *arg0;
    if ((temp_r3 != 0) && (File_GetStatus((void *) temp_r3) != 0)) {
        return 1;
    }
    return 0;
}

/* 800993A0 size 0x5C proven: finds 0x114 record by id and sub id; used by monster objects */
typedef struct MonsterInfoHeader {
    u8 unk0[6];
    s16 actionCount; /* 0x6 */
    s16 racerEffectCount; /* 0x8 */
} MonsterInfoHeader;
typedef struct MonsterActionEntry {
    s16 monster; /* 0x0 */
    s16 action; /* 0x2 */
    u8 unk4[0x110];
} MonsterActionEntry; /* size 0x114 */
typedef struct MonsterInfoData {
    void *data; /* 0x0 */
    MonsterInfoHeader *header; /* 0x4 */
    MonsterActionEntry *actions; /* 0x8 */
} MonsterInfoData;

/* Returns the record for one action of a monster, or NULL. monster is the card number; action 2 is the attack,
 * 3 the destruction and 4 idle. */
MonsterActionEntry *MonsterInfo_FindAction(MonsterInfoData *self, s16 monster, s32 action) {
    s32 i;

    for (i = 0; i < self->header->actionCount; i++) {
        if (monster == self->actions[i].monster && action == self->actions[i].action) {
            return &self->actions[i];
        }
    }
    return NULL;
}
