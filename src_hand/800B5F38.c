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
