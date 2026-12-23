/* game/story/race_racevoice__800A3A90.c: RaceVoice_Update. Belongs to game/story/race_racevoice.c, kept apart because its declarations differ from its neighbours'. */
/* 800A3A90 size 0x2A8 proven: runs UpdatePlaying, dispatches request kinds 0-15h, then UpdateNavi */
#include "wb/story.h"

typedef struct VoiceRaceManager {
    u8 unk0[0x418];
    u8 voicesOn; /* 0x418 */
} VoiceRaceManager;

void *RaceManager_GetRacer(void *manager, s32 racer);
s32 Racer_GetFieldMonster(void *racer);
void RaceVoice_UpdatePlaying(RaceVoice *self);
void RaceVoice_UpdateNavi(RaceVoice *self);
void RaceVoice_RequestNavi(RaceVoice *self, s16 kind, s16 naviNo, s16 variant);
void RaceVoice_PlaySimple(RaceVoice *self, s32 rider, s32 kind, s32 ticket, s32 front);
void RaceVoice_PlayKind4(RaceVoice *self, s32 rider, s32 ticket, s32 front);
void RaceVoice_PlayKind5(RaceVoice *self, s32 rider, s32 ticket, s32 front);
void RaceVoice_PlayKind6(RaceVoice *self, s32 rider, s32 ticket, s32 front);
void RaceVoice_PlayKind8(RaceVoice *self, s32 rider, s32 ticket, s32 front);
void RaceVoice_PlayKind9(RaceVoice *self, s32 rider, s32 ticket, s32 front);
void RaceVoice_PlayKind19(RaceVoice *self, s32 rider, s32 ticket, s32 front);
void RaceVoice_PlayKind10(RaceVoice *self, s32 rider, s32 ticket, s32 front);
void RaceVoice_PlayKind20(RaceVoice *self, s32 rider, s32 ticket, s32 kind, s32 front);

/* starts the queued line of every rider that is silent; riders without a voice use the announcer */
void RaceVoice_Update(RaceVoice *self) {
    s32 i;

    RaceVoice_UpdatePlaying(self);
    for (i = 0; i < 8; i++) {
        if (self->request[i] == 0 || self->handle[i] != NULL) {
            continue;
        }
        if (((VoiceRaceManager *)self->raceManager)->voicesOn != 0) {
            /* Character 0 has no voice: the announcer speaks for him on some events. Requests: 2 destiny draw, 4 summon, 5 synchro summon, 12 own life 0, 13 monster destroyed, 14 rival's life 0. */
            if (self->riderChara[i] == 0) {
                if (self->request[i] == 2) {
                    RaceVoice_RequestNavi(self, 9, 0, -1);
                } else if (self->request[i] == 4) {
                    RaceVoice_RequestNavi(self, 10, Racer_GetFieldMonster(RaceManager_GetRacer(self->raceManager, i)), -1);
                } else if (self->request[i] == 5) {
                    RaceVoice_RequestNavi(self, 11, Racer_GetFieldMonster(RaceManager_GetRacer(self->raceManager, i)), -1);
                } else if (self->request[i] == 12) {
                    RaceVoice_RequestNavi(self, 8, 0, -1);
                } else if (self->request[i] == 13) {
                    RaceVoice_RequestNavi(self, 13, 0, -1);
                } else if (self->request[i] == 14) {
                    RaceVoice_RequestNavi(self, 12, 0, -1);
                }
            } else {
                /* Forget lines that were waiting, then choose the new one by the kind of request. */
                self->nextId[i][0] = 0;
                self->nextId[i][1] = 0;
                self->nextId[i][2] = 0;
                self->nextId[i][3] = 0;
                switch (self->request[i]) {
                case 1:
                case 2:
                case 3:
                case 7:
                case 12:
                case 13:
                case 16:
                case 17:
                case 18:
                    RaceVoice_PlaySimple(self, i, self->request[i], self->requestTicket[i], self->requestFront[i]);
                    break;
                case 4:
                    RaceVoice_PlayKind4(self, i, self->requestTicket[i], self->requestFront[i]);
                    break;
                case 5:
                    RaceVoice_PlayKind5(self, i, self->requestTicket[i], self->requestFront[i]);
                    break;
                case 6:
                    RaceVoice_PlayKind6(self, i, self->requestTicket[i], self->requestFront[i]);
                    break;
                case 8:
                    RaceVoice_PlayKind8(self, i, self->requestTicket[i], self->requestFront[i]);
                    break;
                case 9:
                    RaceVoice_PlayKind9(self, i, self->requestTicket[i], self->requestFront[i]);
                    break;
                case 19:
                    RaceVoice_PlayKind19(self, i, self->requestTicket[i], self->requestFront[i]);
                    break;
                case 20:
                case 21:
                    RaceVoice_PlayKind20(self, i, self->requestTicket[i], self->request[i], self->requestFront[i]);
                    break;
                case 10:
                case 11:
                    RaceVoice_PlayKind10(self, i, self->requestTicket[i], self->requestFront[i]);
                    break;
                }
            }
        }
        self->request[i] = 0;
        self->requestTicket[i] = 0;
    }
    RaceVoice_UpdateNavi(self);
}
