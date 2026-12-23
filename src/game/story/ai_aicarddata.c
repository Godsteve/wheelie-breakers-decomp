/* game/story/ai_aicarddata.c  0x800AEBFC-0x800AF0BC. File name and borders are suggestions; see docs/regions/story.md. */
#include "wb/story.h"

AIForbiddenEntry *AICardData_FindForbidden(AICardData *self, s32 card);
s32 AICardData_GetCondition(AICardData *self, s32 arg1);
s32 AICardData_GetPriority(AICardData *self, s32 arg1);
AICardData *AICardData_ctor(AICardData *self);
void *AICardData_dtor(AICardData *self, s32 flag);
s32 AIPriority_dtor(AIPriority *self, s32 arg1);
void __dl__FPv(s32 arg0);
void operator_delete_array(s32 arg0);

/* 800AEBFC size 0x124 tested: clears the table pointers | live: fresh memory: unused table slots are 0 */
AICardData *AICardData_ctor(AICardData *self) {
    self->arqData = NULL;
    self->conditions = NULL;
    self->angData[0] = NULL;
    self->forbidden[0] = NULL;
    self->angData[1] = NULL;
    self->forbidden[1] = NULL;
    self->angData[2] = NULL;
    self->forbidden[2] = NULL;
    self->priorities[0] = NULL;
    self->aprData[0] = NULL;
    self->aprTables[0] = NULL;
    self->priorities[1] = NULL;
    self->aprData[1] = NULL;
    self->aprTables[1] = NULL;
    self->priorities[2] = NULL;
    self->aprData[2] = NULL;
    self->aprTables[2] = NULL;
    self->priorities[3] = NULL;
    self->aprData[3] = NULL;
    self->aprTables[3] = NULL;
    self->priorities[4] = NULL;
    self->aprData[4] = NULL;
    self->aprTables[4] = NULL;
    self->priorities[5] = NULL;
    self->aprData[5] = NULL;
    self->aprTables[5] = NULL;
    self->priorities[6] = NULL;
    self->aprData[6] = NULL;
    self->aprTables[6] = NULL;
    self->priorities[7] = NULL;
    self->aprData[7] = NULL;
    self->aprTables[7] = NULL;
    self->priorities[8] = NULL;
    self->aprData[8] = NULL;
    self->aprTables[8] = NULL;
    self->priorities[9] = NULL;
    self->aprData[9] = NULL;
    self->aprTables[9] = NULL;
    self->priorities[0xA] = NULL;
    self->aprData[0xA] = NULL;
    self->aprTables[0xA] = NULL;
    self->priorities[0xB] = NULL;
    self->aprData[0xB] = NULL;
    self->aprTables[0xB] = NULL;
    self->priorities[0xC] = NULL;
    self->aprData[0xC] = NULL;
    self->aprTables[0xC] = NULL;
    self->priorities[0xD] = NULL;
    self->aprData[0xD] = NULL;
    self->aprTables[0xD] = NULL;
    self->priorities[0xE] = NULL;
    self->aprData[0xE] = NULL;
    self->aprTables[0xE] = NULL;
    self->priorities[0xF] = NULL;
    self->aprData[0xF] = NULL;
    self->aprTables[0xF] = NULL;
    self->priorities[0x10] = NULL;
    self->aprData[0x10] = NULL;
    self->aprTables[0x10] = NULL;
    self->priorities[0x11] = NULL;
    self->aprData[0x11] = NULL;
    self->aprTables[0x11] = NULL;
    self->priorities[0x12] = NULL;
    self->aprData[0x12] = NULL;
    self->aprTables[0x12] = NULL;
    self->priorities[0x13] = NULL;
    self->aprData[0x13] = NULL;
    self->aprTables[0x13] = NULL;
    self->priorities[0x14] = NULL;
    self->aprData[0x14] = NULL;
    self->aprTables[0x14] = NULL;
    return self;
}

/* 800AED20 size 0xC0 tested: frees the loaded tables | live: leaving the race: all table pointers 0 */
/* Destructor of the AI card data. Frees everything the object owns; the memory of the object itself is freed
 * only when the flag is above 0. */
void *AICardData_dtor(AICardData *self, s32 flag) {
    AICardData *forbiddenSlot;
    AICardData *prioritySlot;
    AIForbiddenEntry *forbiddenTable;
    AIPriorityEntry *scoreTable;
    s32 i;
    s32 j;
    void *priority;

    if (self != NULL) {
        /* The three tables of forbidden cards. */
        forbiddenSlot = self;
        i = 0;
        do {
            forbiddenTable = forbiddenSlot->forbidden[0];
            if (forbiddenTable != NULL) {
                operator_delete_array((s32) forbiddenTable);
                forbiddenSlot->forbidden[0] = NULL;
            }
            i += 1;
            forbiddenSlot = (AICardData *)((s8 *)forbiddenSlot + 4);
        } while (i < 3);
        /* The 21 priority objects and the score tables they use. */
        prioritySlot = self;
        j = 0;
        do {
            priority = prioritySlot->priorities[0];
            if (priority != NULL) {
                AIPriority_dtor((AIPriority *) priority, 1);
                prioritySlot->priorities[0] = NULL;
            }
            scoreTable = prioritySlot->aprTables[0];
            if (scoreTable != NULL) {
                operator_delete_array((s32) scoreTable);
                prioritySlot->aprTables[0] = NULL;
            }
            j += 1;
            prioritySlot = (AICardData *)((s8 *)prioritySlot + 4);
        } while (j < 0x15);
        if (flag > 0) {
            __dl__FPv((s32) self);
        }
    }
    return self;
}

/* 800AEDE0 size 0x1FC tested: loads the arq/ang/apr card files and sets the tables | live: after it the pointers to the three kinds of card tables are set */
/* the three files of card tables: a 16-bit count at 0x2, then the packed entries */
typedef struct AICardFile {
    u16 unk0;
    u16 count; /* 0x2 */
    u16 data[1]; /* 0x4 */
} AICardFile;

#pragma cplusplus on
extern "C" {
AICardFile *RaceResource_GetAICardReq(void *resource);
AICardFile *RaceResource_GetAICardNG(void *resource, s32 index);
AICardFile *RaceResource_GetAICardPriority(void *resource, s32 index);
void *operator_new(u32 size, s32 heap);
void *operator_new_array(u32 size, s32 heap);
void *AIPriority_ctor(void *self, AICardData *cardData, AIPriorityEntry *entries, s32 count);

/* Turns the loaded AI card files into tables: the list of conditions, three tables of cards that must not be
 * played under a condition, and up to 21 tables with scores for cards. All files consist of 16-bit numbers. */
void AICardData_Load(AICardData *self, void *resource) {
    u16 *data;
    s32 kind;
    s32 count;
    s32 slot;
    AICardFile *file = RaceResource_GetAICardReq(resource);

    if (file == NULL) {
        return;
    }
    self->arqData = file;
    /* The condition list is used as it is. */
    self->conditions = (AICondition *)file->data;
    /* Forbidden cards. Each record is a card id, a number of conditions and the condition numbers. */
    for (kind = 0; kind < 3; kind++) {
        AICardFile *file = RaceResource_GetAICardNG(resource, kind);
        self->angData[kind] = file;
        data = file->data;
        count = file->count;
        self->forbidden[kind] = (AIForbiddenEntry *)operator_new_array(count * sizeof(AIForbiddenEntry), 1);
        for (s32 j = 0; j < count; j++) {
            /* The records have different lengths, so data moves on step by step. */
            self->forbidden[kind][j].card = data[0];
            self->forbidden[kind][j].count = data[1];
            data += 2;
            s32 n = self->forbidden[kind][j].count;
            if (n > 0) {
                self->forbidden[kind][j].conditions = data;
                data += n;
            } else {
                self->forbidden[kind][j].conditions = NULL;
            }
        }
    }
    /* Priority tables; a slot can be missing. */
    for (slot = 0; slot < 21; slot++) {
        AICardFile *file = RaceResource_GetAICardPriority(resource, slot);
        if (file != NULL) {
            self->aprData[slot] = file;
            data = file->data;
            count = file->count;
            self->aprTables[slot] = (AIPriorityEntry *)operator_new_array(count * sizeof(AIPriorityEntry), 1);
            for (s32 j = 0; j < count; j++) {
                /* Card id, base score, score for discarding, number of conditions. */
                self->aprTables[slot][j].card = data[0];
                self->aprTables[slot][j].baseScore = data[1];
                self->aprTables[slot][j].discardScore = data[2];
                self->aprTables[slot][j].count = data[3];
                data += 4;
                s32 n = self->aprTables[slot][j].count;
                if (n > 0) {
                    /* Then all condition numbers, followed by one score for each of them. */
                    self->aprTables[slot][j].conditions = data;
                    data += n;
                    self->aprTables[slot][j].scores = data;
                    data += n;
                } else {
                    self->aprTables[slot][j].conditions = NULL;
                    self->aprTables[slot][j].scores = NULL;
                }
            }
            /* The object that works with this table. */
            void *priority = operator_new(0x60, 1);
            if (priority != NULL) {
                priority = AIPriority_ctor(priority, self, self->aprTables[slot], count);
            }
            self->priorities[slot] = priority;
        }
    }
}
}
#pragma cplusplus reset

/* 800AEFDC size 0x24 tested: table 0[chara], chara < 15h | live: race restarted with it off: computer riders never try a card */
s32 AICardData_GetPriority(AICardData *self, s32 arg1) {
    if ((arg1 >= 0) && (arg1 < 0x15)) {
        return (s32) self->priorities[arg1];
    }
    return 0;
}

/* 800AF000 size 0x38 proven: +58 + n*10 */
s32 AICardData_GetCondition(AICardData *self, s32 arg1) {
    void *temp_r5;

    temp_r5 = self->arqData;
    if ((temp_r5 != NULL) && (arg1 >= 0) && (arg1 < (s32) M2C_FIELD(temp_r5, u16 *, 2))) {
        return (s32) &self->conditions[arg1];
    }
    return 0;
}

/* 800AF038 size 0x84 tested: searches the ang tables for a card | live: all conditions made true: every card is forbidden; off: cards are played again */
/* Looks for a card in the three tables of forbidden cards. Returns its first entry, or NULL when it is in none
 * of them or nothing is loaded. */
AIForbiddenEntry *AICardData_FindForbidden(AICardData *self, s32 card) {
    s32 table;
    s32 i;

    if (self->arqData != NULL && card >= 0) {
        for (table = 0; table < 3; table++) {
            /* The number of entries is the halfword at +2 of the file. */
            for (i = 0; i < M2C_FIELD(self->angData[table], u16 *, 2); i++) {
                if (card == self->forbidden[table][i].card) {
                    return &self->forbidden[table][i];
                }
            }
        }
    }
    return NULL;
}
