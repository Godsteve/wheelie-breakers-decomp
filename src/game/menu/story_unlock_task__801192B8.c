/* game/menu/story_unlock_task__801192B8.c: CUnLockView_NextMessage. Belongs to game/menu/story_unlock_task.c, kept apart because its declarations differ from its neighbours'. */
/* 801192B8 size 0x68 proven: A: next text, 0 when all are shown */
#include "wb/menu.h"

extern void *gGameData;
void *GameData_GetUnlockMessage(void *gameData, s32 group, s32 index);

typedef struct CUnLockView {
    u8 unk0[0x54];
    void *message;
    u8 unk58[4];
    s32 group;
    s32 messageCount;
    s32 messageIndex;
} CUnLockView;

/* Goes to the next unlock message when A (0x800) was pressed. Returns -1 after the last message, else 0. */
s32 CUnLockView_NextMessage(CUnLockView *self, s32 button) {
    switch (button) {
    case 0x800:
        self->messageIndex++;
        if (self->messageIndex >= self->messageCount) {
            return -1;
        }
        self->message = GameData_GetUnlockMessage(gGameData, self->group, self->messageIndex);
        break;
    }
    return 0;
}
