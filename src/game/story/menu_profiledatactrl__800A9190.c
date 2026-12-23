/* game/story/menu_profiledatactrl__800A9190.c: ProfileDataCtrl_Input. Belongs to game/story/menu_profiledatactrl.c, kept apart because its declarations differ from its neighbours'. */
/* 800A9190 size 0x208 tested: reads pad trigger/repeat, moves the cursor, plays 4FB/4FC/4F9; class name invented | live: off returning 1: keys ignored */
#include "wb/story.h"

typedef struct GameDataPad {
    u8 unk0[0x7B38];
    s32 padChannel; /* 0x7B38: controller that runs the menus */
} GameDataPad;
extern GameDataPad *gGameData;
extern void *g_padManager;

typedef struct ProfileDataCtrl {
    u8 unk0[0x4];
    void *view; /* 0x004 */
    u8 unk8[0x8];
    s32 cursor; /* 0x010 */
    u8 unk14[0x4];
    s32 result; /* 0x018: 0 loaded, 1 empty slot, 2 cancelled, 3 deleted */
    u8 unk1C[0x10];
    u8 deciding; /* 0x02C */
    u8 unk2D[0x3];
    s32 decision; /* 0x030: what ProfileDataView_Decide returned */
} ProfileDataCtrl;

#pragma cplusplus on
extern "C" {
s32 Pad_IsRepeat(void *self, s32 channel, u32 buttons);
s32 Pad_IsTrig(void *self, s32 channel, u32 buttons);
s32 ProfileDataView_IsDecideFinished(void *self);
s32 ProfileDataView_MoveCursor(void *self, s32 button);
s32 ProfileDataView_Decide(void *self);
s32 ProfileDataView_Cancel(void *self);

/* Returns 0 when the screen is to close. */
s32 ProfileDataCtrl_Input(ProfileDataCtrl *self) {
    s32 channel = gGameData->padChannel;
    void *pad = g_padManager;
    s32 isOpen = 1;

    if (self->deciding) {
        if (ProfileDataView_IsDecideFinished(self->view)) {
            if (self->decision >= 1) {
                isOpen = 0;
            }
            self->deciding = 0;
            self->decision = 0;
        }
        return isOpen;
    }
    if (Pad_IsRepeat(pad, channel, 8)) {
        self->cursor = ProfileDataView_MoveCursor(self->view, 8);
    } else if (Pad_IsRepeat(pad, channel, 4)) {
        self->cursor = ProfileDataView_MoveCursor(self->view, 4);
    } else if (Pad_IsRepeat(pad, channel, 1)) {
        self->cursor = ProfileDataView_MoveCursor(self->view, 1);
    } else if (Pad_IsRepeat(pad, channel, 2)) {
        self->cursor = ProfileDataView_MoveCursor(self->view, 2);
    } else if (Pad_IsTrig(pad, channel, 0x800)) {
        self->decision = ProfileDataView_Decide(self->view);
        self->deciding = 1;
        if (self->decision == 1) {
            self->result = 0;
        } else if (self->decision == 2) {
            self->result = 1;
        } else if (self->decision == 3) {
            self->result = 3;
        }
    } else if (Pad_IsTrig(pad, channel, 0x400)) {
        isOpen = ProfileDataView_Cancel(self->view);
        if (isOpen == 0) {
            self->result = 2;
        }
    } else if (Pad_IsTrig(pad, channel, 0x4000)) {
        self->cursor = ProfileDataView_MoveCursor(self->view, 0x4000);
    }
    return isOpen;
}
}
#pragma cplusplus reset
