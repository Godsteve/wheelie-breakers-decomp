/* game/race2/card_effect_list.c  0x80098F48-0x800991F4. File name and borders are suggestions; see docs/regions/race2.md. */
#include "wb/race2.h"

s16 EffectList_GetEffectCount(EffectList *self);
s32 EffectList_GetEntryC(EffectList *self, s32 arg1);
s16 EffectList_GetModelCount(EffectList *self);
s32 EffectList_GetPathA(EffectList *self, s32 arg1);
s32 EffectList_GetPathB(EffectList *self, s32 arg1);
s32 EffectList_IsBusy(s32 *arg0);
s32 EffectList_IsReady(EffectList *self);
void EffectList_Load(s32 *arg0, s32 arg1);
EffectList *EffectList_ctor(EffectList *self);
s32 *EffectList_dtor(s32 *arg0, s32 arg1);
s32 File_GetData(void *arg0);
s32 File_GetStatus(void *arg0);
s32 File_IsLoaded(void *arg0);
void *File_ctorPriority(void *arg0, s32 arg1, s32 arg2, s8 arg3);
void *File_dtor(void *arg0, s32 arg1);
void __dl__FPv(s32 arg0);
s32 operator_new(s32 arg0, s32 arg1);

/* 80098F48 size 0x18 proven: 0x14 object that RaceFiles opens on /Card/EffectList.dat */
EffectList *EffectList_ctor(EffectList *self) {
    self->file = NULL;
    self->data = NULL;
    self->effectRecords = NULL;
    self->modelRecords = NULL;
    return self;
}

/* 80098F60 size 0x6C proven: closes file */
s32 *EffectList_dtor(s32 *arg0, s32 arg1) {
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

/* 80098FCC size 0x68 proven: called with /Card/EffectList.dat or the Debug copy */
void EffectList_Load(s32 *arg0, s32 arg1) {
    s32 var_r3;

    if ((s32) *arg0 == 0) {
        var_r3 = operator_new(0x10C, 1);
        if (var_r3 != 0) {
            var_r3 = File_ctorPriority((void *) var_r3, arg1, 1, 1);
        }
        *arg0 = var_r3;
    }
}

/* 80099034 size 0x94 proven: sets table pointers from counts +6 and +8 */
/* Returns 1 when the effect list can be used. The first time the file is found loaded, the places of its tables
 * are worked out. */
s32 EffectList_IsReady(EffectList *self) {
    if (self->data != NULL) {
        return 1;
    }
    if (self->file != NULL && File_IsLoaded(self->file) != 0) {
        u8 *data = (u8 *) File_GetData(self->file);
        /* Behind the 0xC byte header lie the effect records, the model records and a third table. The first two have 0x90 bytes per record. */
        u8 *next = data + 0xC;

        self->data = data;
        self->effectRecords = next;
        next += M2C_FIELD(data, s16 *, 6) * 0x90;
        self->modelRecords = next;
        next += M2C_FIELD(data, s16 *, 8) * 0x90;
        self->recordsC = next;
        return 1;
    }
    return 0;
}

/* 800990C8 size 0x40 likely: file still loading | live: ran only where expected */
s32 EffectList_IsBusy(s32 *arg0) {
    s32 temp_r3;

    temp_r3 = *arg0;
    if ((temp_r3 != 0) && (File_GetStatus((void *) temp_r3) != 0)) {
        return 1;
    }
    return 0;
}

/* 80099108 size 0xC likely: count +6 (table A of 0x90 records) | live: ran only where expected */
s16 EffectList_GetEffectCount(EffectList *self) {
    return M2C_FIELD(self->data, s16 *, 6);
}

/* 80099114 size 0x7C proven: strcmp on record+2, returns s16 id or -1 */
typedef struct EffectListHeader {
    u8 unk0[6];
    s16 count; /* 0x6 */
} EffectListHeader;
typedef struct EffectListRecord {
    s16 id; /* 0x0 */
    char name[0x8E]; /* 0x2 */
} EffectListRecord; /* size 0x90 */
typedef struct EffectNameList {
    void *data; /* 0x0 */
    EffectListHeader *header; /* 0x4 */
    EffectListRecord *records; /* 0x8 */
} EffectNameList;
s32 strcmp(const char *a, const char *b);

/* Looks an effect up by its name. Returns its number, or -1 when it is not in the list. */
s32 EffectList_FindIdByName(EffectNameList *self, const char *name) {
    s32 count = self->header->count;
    EffectListRecord *records;
    s32 i;

    for (i = 0; i < count; i++) {
        records = self->records;
        if (strcmp(name, records[i].name) == 0) {
            return records[i].id;
        }
    }
    return -1;
}

/* 80099190 size 0x14 proven: record+10 of table A; RaceFiles adds .bph / opens it as effect file */
s32 EffectList_GetPathA(EffectList *self, s32 arg1) {
    return (s32) (self->effectRecords + (arg1 * 0x90) + 0x10);
}

/* 800991A4 size 0xC likely: count +8 (table B) | live: ran only where expected */
s16 EffectList_GetModelCount(EffectList *self) {
    return M2C_FIELD(self->data, s16 *, 8);
}

/* 800991B0 size 0x14 proven: record+10 of table B; RaceFiles opens it into its +53C list used as models */
s32 EffectList_GetPathB(EffectList *self, s32 arg1) {
    return (s32) (self->modelRecords + (arg1 * 0x90) + 0x10);
}

/* 800991C4 size 0x30 likely: 0x4C record of third table, read through 8004A844 | live: ran only where expected */
s32 EffectList_GetEntryC(EffectList *self, s32 arg1) {
    if ((arg1 >= 0) && (arg1 < (s16) M2C_FIELD(self->data, s16 *, 0xA))) {
        return (s32) (self->recordsC + (arg1 * 0x4C));
    }
    return 0;
}
