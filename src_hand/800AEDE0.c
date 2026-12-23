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
