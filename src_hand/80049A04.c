typedef struct GameDataTask { u8 unk0[0x7B30]; void *nowLoadingTask; } GameDataTask;
extern void *gFileDeleteTask;
extern GameDataTask *gGameData;
extern const char sRaceResourceStrings[][27];
void *operator_new(u32 size, s32 heap);
void *EffectList_ctor(void *self);
void EffectList_Load(void *self, const char *path);

/* Starts loading the race files and shows the loading screen. The first step is the list of effects. */
void RaceResource_StartLoad(RaceResource *self) {
    void *effectList;

    if (self->state != 0) {
        return;
    }
    /* Files of the last scene are still being deleted: wait in state 1. */
    if (CFileDeleteTask_IsBusy(gFileDeleteTask)) {
        self->state = 1;
        CNowLoadingTask_Show(gGameData->nowLoadingTask);
        return;
    }
    effectList = operator_new(0x14, 1);
    if (effectList != NULL) {
        effectList = EffectList_ctor(effectList);
    }
    self->effectList = effectList;
    /* Two different lists: one for debugging and the normal one. */
    if (self->unk724[3]) {
        EffectList_Load(self->effectList, sRaceResourceStrings[0]);
    } else {
        EffectList_Load(self->effectList, sRaceResourceStrings[1]);
    }
    /* State 2 = loading. */
    self->state = 2;
    CNowLoadingTask_Show(gGameData->nowLoadingTask);
}
