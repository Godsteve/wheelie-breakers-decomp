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
