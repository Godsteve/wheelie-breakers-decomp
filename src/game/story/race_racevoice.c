/* game/story/race_racevoice.c  0x800A3908-0x800A3A90. File name and borders are suggestions; see docs/regions/story.md. */
#include "wb/story.h"

void RaceVoice_Reset(RaceVoice *self);
void RaceVoice_SetRider(RaceVoice *self, s32 arg1, s16 arg2, s8 arg3);
RaceVoice *RaceVoice_ctor(RaceVoice *self);
s32 RaceVoice_dtor(RaceVoice *self, s32 arg1);
void __dl__FPv(s32 arg0);

/* 800A3908 size 0x38 likely: 8 rider ids to -1; 0x1FC object, race manager +48 | live: ran only where expected */
RaceVoice *RaceVoice_ctor(RaceVoice *self) {
    self->riderChara[0] = -1;
    self->riderChara[1] = -1;
    self->riderChara[2] = -1;
    self->riderChara[3] = -1;
    self->riderChara[4] = -1;
    self->riderChara[5] = -1;
    self->riderChara[6] = -1;
    self->riderChara[7] = -1;
    self->unk1E4 = 1;
    self->disabled = 0;
    return self;
}

/* 800A3940 size 0x40 proven: only frees itself */
s32 RaceVoice_dtor(RaceVoice *self, s32 arg1) {
    if ((self != NULL) && (arg1 > 0)) {
        __dl__FPv((s32) self);
    }
    return (s32) self;
}

/* 800A3980 size 0x14 proven: character id [i] and pad-speaker byte +10[i] */
void RaceVoice_SetRider(RaceVoice *self, s32 arg1, s16 arg2, s8 arg3) {
    self->riderChara[arg1] = arg2;
    self->frontSpeaker[arg1] = (u8) arg3;
}

/* 800A3994 size 0xFC tested: clears all 8 slots and announcer fields | live: race restarted with marked fields: they become 0; off: they stay */
/* Clears all voice requests, queued lines and handles of the 8 riders and of the announcer. */
void RaceVoice_Reset(RaceVoice *self) {
    s32 rider;
    s32 i;

    for (rider = 0; rider < 8; rider++) {
        self->request[rider] = 0;
        self->handle[rider] = NULL;
        self->requestTicket[rider] = 0;
        self->playTicket[rider] = 0;
        for (i = 0; i < 4; i++) {
            self->nextId[rider][i] = 0;
            self->nextFront[rider][i] = 0;
            self->unk138[rider][i] = 0;
        }
    }
    for (i = 0; i < 5; i++) {
        self->naviIds[i] = 0;
    }
    self->naviHandle = NULL;
    self->preparedHandle = NULL;
    self->prepared = 0;
    self->naviRequest = 0;
    self->naviArg0 = 0;
    /* Every request gets a ticket number, starting at 1. */
    self->nextTicket = 1;
    self->frontHandle = NULL;
    self->unk1E9[0] = 1;
    self->unk1E6[0] = 0;
    self->unk1E6[1] = 0;
    self->blockRequests = 0;
    self->random1F4 = 0;
    self->random1F8 = 0;
}
