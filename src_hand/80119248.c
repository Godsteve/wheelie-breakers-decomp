extern void *gGameData;
extern char lbl_8025E140[];
void *GameData_GetUnlockMessage(void *gameData, s32 group, s32 index);

typedef struct CUnLockView {
    u8 unk0[0x30];
    s32 visible;
    u8 unk34[0x20];
    void *message;
    u8 unk58[4];
    s32 group;
    s32 messageCount;
    s32 messageIndex;
} CUnLockView;

/* Shows the first unlock message of the group and counts the messages. */
void CUnLockView_Reset(CUnLockView *self) {
    /* replaced again below */
    self->message = lbl_8025E140 + 0x10;
    self->messageCount = GameData_GetUnlockCount(gGameData, self->group);
    self->messageIndex = 0;
    self->message = GameData_GetUnlockMessage(gGameData, self->group, 0);
    self->visible = 1;
}
