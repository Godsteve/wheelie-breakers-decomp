void *operator_new(u32 size, s32 heap);
void *operator_new_array(u32 size, s32 heap);
void *MonsterAction_ctor(void *self);
void MonsterAction_SetFiles(void *self, RaceResource *res);

/* Sets up the monster object once: reserves model memory big enough for the largest monster and creates the two
 * action players. */
void RaceMonster_Init(RaceMonster *self, RaceResource *res) {
    s32 detail;
    void *action;

    self->res = res;
    /* Two buffers for each detail level. */
    for (detail = 0; detail < 2; detail++) {
        self->modelBufferSize[detail] = res->maxMonsterSize[detail] + 0x10;
        self->modelBuffer[detail][0] = operator_new_array(self->modelBufferSize[detail], 1);
        self->modelBuffer[detail][1] = operator_new_array(self->modelBufferSize[detail], 1);
    }
    /* 0x78 is the size of a MonsterAction. */
    action = operator_new(0x78, 1);
    if (action != NULL) {
        action = MonsterAction_ctor(action);
    }
    self->actionA = action;
    MonsterAction_SetFiles(self->actionA, res);
    action = operator_new(0x78, 1);
    if (action != NULL) {
        action = MonsterAction_ctor(action);
    }
    self->actionB = action;
    MonsterAction_SetFiles(self->actionB, res);
    self->monsterInfo = res->monsterInfo;
}
