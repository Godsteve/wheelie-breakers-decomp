/* game/menu/save_wii_remote_save__800E0784.c: CWiiRemoteSave_UpdateConnected. Belongs to game/menu/save_wii_remote_save.c, kept apart because its declarations differ from its neighbours'. */
/* 800E0784 size 0x3A8 proven: builds list of connected remotes */
#include "wb/menu.h"

#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
typedef struct RemoteSlot {
    /* 0x0 */ u8 remote;
    /* 0x1 */ u8 connected;
} RemoteSlot;

typedef struct RemoteSave {
    /* 0x00 */ u8 unk0[0x45];
    /* 0x45 */ u8 slotCount;
    /* 0x46 */ u8 unk46[0x16];
    /* 0x5C */ RemoteSlot slots[4]; /* the connected remotes in the order they came */
} RemoteSave;

extern void *g_padManager;
s32 Pad_IsConnected(void *self, s32 pad);
void *memset(void *dst, s32 value, u32 size);

static inline void AddRemote(RemoteSave *self, s32 remote) {
    RemoteSlot *slot = &self->slots[self->slotCount];

    slot->remote = remote;
    slot->connected = 1;
    self->slotCount++;
}

static inline void AddRemotes(RemoteSave *self, s32 *isConnected) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (isConnected[i]) {
            AddRemote(self, i);
        }
    }
}

static inline void CountSlots(RemoteSave *self) {
    s32 i;

    self->slotCount = 0;
    for (i = 0; i < 4; i++) {
        if (self->slots[i].connected) {
            self->slotCount++;
        }
    }
}

/* Updates the list of connected Wii Remotes. Remotes that were taken away are removed and the others move up;
 * new ones are added at the end. */
void CWiiRemoteSave_UpdateConnected(RemoteSave *self) {
    s32 isConnected[4];
    void *pads = g_padManager;
    s32 count;
    s32 i, j;

    memset(isConnected, 0, sizeof(isConnected));
    count = 0;
    for (i = 0; i < 4; i++) {
        /* ask all four channels */
        isConnected[i] = Pad_IsConnected(pads, i);
        if (isConnected[i]) {
            count++;
        }
    }
    /* list was empty: fill it from the start */
    if (self->slotCount == 0 && count != 0) {
        self->slotCount = 0;
        memset(self->slots, 0, sizeof(self->slots));
        AddRemotes(self, isConnected);
    /* nothing is connected any more */
    } else if (count == 0) {
        self->slotCount = 0;
        memset(self->slots, 0, sizeof(self->slots));
    } else {
        for (i = 0; i < 4; i++) {
            RemoteSlot *slot = self->slots;

            for (j = 0; j < self->slotCount; slot++, j++) {
                /* Remote i is gone: delete its entry and close the gap */
                if (!isConnected[i]) {
                    if (slot->connected == 1 && slot->remote == i) {
                        if (j + 1 == self->slotCount) {
                            memset(slot, 0, sizeof(RemoteSlot));
                        } else {
                            for (; j < self->slotCount - 1; j++) {
                                self->slots[j].remote = self->slots[j + 1].remote;
                                self->slots[j].connected = self->slots[j + 1].connected;
                            }
                            memset(&self->slots[self->slotCount - 1], 0, sizeof(RemoteSlot));
                        }
                        break;
                    }
                /* already in the list, so it is not added again */
                } else if (slot->connected == 1 && slot->remote == i) {
                    isConnected[i] = 0;
                    break;
                }
            }
        }
        /* add the Remotes that are left over */
        CountSlots(self);
        AddRemotes(self, isConnected);
    }
}
