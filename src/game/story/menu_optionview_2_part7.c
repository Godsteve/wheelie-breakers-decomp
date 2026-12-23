/* game/story/menu_optionview_2_part7.c  0x800B5E10-0x800B60BC. File name and borders are suggestions; see docs/regions/story.md. */
#include "wb/story.h"

void DsLink_Setup(s32 *arg0);
void DsLink_StartThread(s32 arg0);
s32 DsLink_ctor(void);
s32 DsLink_dtor(s32 arg0, s32 arg1);
void OptionDsLinkView_Begin(void *arg0);
s32 operator_new(s32 arg0, s32 arg1);

/* 800B5E10 size 0xA0 tested: binds texts by message id and starts the open anims; texts "WCS 2009" Link-up, waiting for a Nintendo DS; class name invented | live: off: texts missing or nothing drawn */
extern void *gTextData;
void *TextData_GetText(void *self, s32 file, s32 group, s32 index);
extern s32 lbl_8026C070[];

typedef struct DsLinkTexts {
    u8 unk0[0x80];
    s32 messageState; /* 0x80 */
    u8 unk84[0xA0];
    void *texts[5];   /* 0x124 */
    u8 unk138[0xC];
    u8 active;        /* 0x144 */
    u8 unk145[7];
    s32 unk14C;       /* 0x14C */
    s32 unk150;       /* 0x150 */
    s32 unk154;       /* 0x154 */
    s32 unk158;       /* 0x158 */
} DsLinkTexts;

/* Brings the DS link page to its starting state: loads the five texts and clears the state of the connection. */
void OptionDsLinkView_Start(DsLinkTexts *self) {
    /* All constant tables of this file lie in one block; the three used here give file, group and index of each text. */
    s32 *tables = lbl_8026C070;
    void *textData = gTextData;

    if (textData != NULL) {
        s32 *textIndex = &tables[0x108 / 4];
        s32 *textGroup = &tables[0xF4 / 4];
        s32 *textFile = &tables[0xE0 / 4];
        s32 i;

        for (i = 0; i < 5; i++) {
            self->texts[i] = TextData_GetText(textData, textFile[i], textGroup[i], textIndex[i]);
        }
    }
    /* Message 0 asks the player to press A. */
    self->messageState = 0;
    self->active = 0;
    self->unk14C = 0;
    self->unk154 = 0;
    self->unk150 = 0;
    self->unk158 = 0;
}

/* 800B5EB0 size 0x88 tested: creates the 0x328 link object with 80106FC0 | live: off/on on the options screen */
void OptionDsLinkView_Begin(void *arg0) {
    s32 temp_r4;
    s32 var_r3;

    temp_r4 = M2C_FIELD(arg0, s32 *, 0x13C);
    M2C_FIELD(arg0, s32 *, 0x80) = 1;
    if (temp_r4 != 0) {
        DsLink_dtor(temp_r4, 1);
        M2C_FIELD(arg0, s32 *, 0x13C) = 0;
    }
    var_r3 = operator_new(0x328, 0);
    if (var_r3 != 0) {
        var_r3 = DsLink_ctor();
    }
    M2C_FIELD(arg0, s32 *, 0x13C) = var_r3;
    DsLink_Setup((s32 *) var_r3);
    DsLink_StartThread(M2C_FIELD(arg0, s32 *, 0x13C));
    M2C_FIELD(arg0, s32 *, 0x138) = 1;
    M2C_FIELD(arg0, s8 *, 0x145) = 0;
}

/* 800B5F38 size 0x184 tested: per-frame step called by the ctrl; texts "WCS 2009" Link-up, waiting for a Nintendo DS; class name invented | live: off/on on the options screen */
extern void *gGameData;
extern void *g_padManager;
s32 Pad_IsTrig(void *manager, s32 player, s32 button);
s32 DsLink_GetState(void *link);
void DsLink_RequestSend(void *link, void *data, s32 size);
void DsLink_RequestStop(void *link);

typedef struct OptionDsLinkView {
    u8 unk0[0x80];
    s32 messageState; /* 0x80 */
    u8 unk84[0xB4];
    s32 linkState;    /* 0x138: 1 waiting, 2 sending, 3 sent, 4 stopping */
    void *link;       /* 0x13C */
    u8 sendData[4];   /* 0x140 */
    u8 unk144;
    u8 result;        /* 0x145 */
} OptionDsLinkView;

/* Runs the DS link page for one frame. It waits for a DS, sends four bytes to it, waits for the player and
 * stops the connection. Returns 0 when the page is finished. */
s32 OptionDsLinkView_Update(OptionDsLinkView *self) {
    s32 player;
    void *pad;
    s32 running = 1;

    pad = g_padManager;
    /* The controller that runs the menus. */
    player = M2C_FIELD(gGameData, s32 *, 0x7B38);

    /* Cancelling is possible at any time before the data is sent. */
    if (self->linkState != 3 && Pad_IsTrig(pad, player, 0x400)) {
        DsLink_RequestStop(self->link);
        self->linkState = 4;
    }
    switch (self->linkState) {
    /* Waiting for a DS. Link state 2 means that one is connected, so the data can be sent. */
    case 1:
        if (DsLink_GetState(self->link) == 2) {
            DsLink_RequestSend(self->link, self->sendData, 4);
            self->linkState = 2;
        }
        if (Pad_IsTrig(pad, player, 0x400)) {
            DsLink_RequestStop(self->link);
            self->linkState = 4;
        }
        break;
    /* Sending. When link state 5 is over, the data has gone out; show the success message. */
    case 2:
        if (DsLink_GetState(self->link) != 5) {
            DsLink_RequestStop(self->link);
            self->linkState = 3;
            self->messageState = 2;
        }
        break;
    /* Sent: wait for the decide button and report result 1. */
    case 3:
        if (Pad_IsTrig(pad, player, 0x800)) {
            DsLink_RequestStop(self->link);
            self->result = 1;
            self->linkState = 4;
        }
        break;
    /* Stopping: the page closes when the link has reached state 8. */
    case 4:
        if (DsLink_GetState(self->link) == 8) {
            self->messageState = 0;
            running = 0;
        }
        break;
    }
    return running;
}
