/* game/menu/matchup_match_up_entry__80111174.c: CMatchUpEntry_Exec. Belongs to game/menu/matchup_match_up_entry.c, kept apart because its declarations differ from its neighbours'. */
/* 80111174 size 0x13C proven: dispatch over phase: entry, load, choose */
#include "wb/menu.h"

extern u8 *gGameData;
extern void *gPadErrTask;
extern void *g_padManager;
void CPadErrTask_SetWatch(void *task, s32 pad, s32 watch);
void Pad_SetEnabled(void *pads, s32 pad, s32 enabled);
s32 CMatchUpEntry_ExecEntry(void *self);
s32 CMatchUpEntry_ExecRemoteLoad(void *self);
s32 CMatchUpEntry_ExecDataSelect(void *self);
void CMatchUpEntry_SetPhase(void *self, s32 phase);

typedef struct CMatchUpEntry {
    u8 phase;               /* 2 join, 3 read Remotes, 4 choose data, 5 done */
    u8 unk1[0x247];
    void *messagePlayer;    /* 0x248 */
    u8 unk24C[0x108];
    u8 isCancelled;         /* 0x354 */
    u8 isDecided;
} CMatchUpEntry;

/* Runs one frame of the match-up entry screen. Phases: 2 join, 3 read data from the Wii Remotes, 4 choose data,
 * 5 finished. Returns 1 while the screen stays open and 0 when it is finished; isDecided tells whether the
 * players went on or back. */
s32 CMatchUpEntry_Exec(CMatchUpEntry *self) {
    s32 pad;

    self->messagePlayer = NULL;
    /* going back: only the main controller stays switched on */
    if (self->isCancelled == 1) {
        if (self->isDecided == 0) {
            for (pad = 0; pad < 4; pad++) {
                CPadErrTask_SetWatch(gPadErrTask, pad, 0);
                Pad_SetEnabled(g_padManager, pad, 0);
            }
            CPadErrTask_SetWatch(gPadErrTask, *(s32 *)(gGameData + 0x7B38), 1);
            Pad_SetEnabled(g_padManager, *(s32 *)(gGameData + 0x7B38), 1);
        }
        return 0;
    }
    /* each phase returns nonzero when all players are done */
    switch (self->phase) {
    case 2:
        if (CMatchUpEntry_ExecEntry(self)) {
            CMatchUpEntry_SetPhase(self, 3);
        }
        break;
    case 3:
        if (CMatchUpEntry_ExecRemoteLoad(self)) {
            CMatchUpEntry_SetPhase(self, 4);
        }
        break;
    case 4:
        if (CMatchUpEntry_ExecDataSelect(self)) {
            CMatchUpEntry_SetPhase(self, 5);
        }
        break;
    case 5:
        self->isDecided = 1;
        return 0;
    }
    return 1;
}
