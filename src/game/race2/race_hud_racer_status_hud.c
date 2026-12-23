/* game/race2/race_hud_racer_status_hud.c  0x8008C388-0x8008C7CC. File name and borders are suggestions; see docs/regions/race2.md. */
#include "wb/race2.h"

void RacerStatusHud2P_Create(void *arg0, void *arg1);
void RacerStatusHud2P_Draw(void *arg0);
void RacerStatusHud2P_Reset(void *self);
void RacerStatusHud2P_SetCardIcon(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
void RacerStatusHud2P_SetFace(void *self, s32 racer, s32 value);
void RacerStatusHud2P_SetFieldMonster(void *self, s32 racer, s32 value);
void RacerStatusHud2P_SetLife(void *self, s32 racer, s32 value);
void RacerStatusHud2P_SetRacer(void *self, s32 player, s32 racer, s32 icon);
void RacerStatusHud2P_SetResultLabel(void *self, s32 racer, s32 value);
void RacerStatusHud2P_SetStatusIcon(void *self, s32 row, s32 player, s32 icon);
void RacerStatusHud2P_SetUsedCard(void *self, s32 racer, s32 value);
void RacerStatusHud2P_Start(void *arg0);
void RacerStatusHud2P_Update(void *self);
s32 RacerStatusHud2P_ctor(void *arg0);
void *RacerStatusHud2P_dtor(void *arg0, s32 arg1);
void RacerStatusHud4P_Create(void *arg0, void *arg1);
void RacerStatusHud4P_Draw(void *arg0);
void RacerStatusHud4P_Reset(void *self);
void RacerStatusHud4P_SetRacer(void *arg0, s32 arg1, s32 arg2);
void RacerStatusHud4P_SetRank(void *arg0, s32 arg1, s32 arg2);
void RacerStatusHud4P_Start(void *arg0);
void RacerStatusHud4P_Update(void *self);
s32 RacerStatusHud4P_ctor(void *arg0);
void *RacerStatusHud4P_dtor(void *arg0, s32 arg1);
void RacerStatusHud_Draw(RacerStatusHud *self);
void RacerStatusHud_Load(RacerStatusHud *self, void *arg1);
void RacerStatusHud_Reset(RacerStatusHud *self);
void RacerStatusHud_SetFace(RacerStatusHud *self, s32 racer, s32 value);
void RacerStatusHud_SetFieldMonster(RacerStatusHud *self, s32 racer, s32 value);
void RacerStatusHud_SetHandCardIcon(s32 *arg0, s32 arg1, s32 arg2, s32 arg3);
void RacerStatusHud_SetHandCount(s32 *arg0, s32 arg1, s32 arg2);
void RacerStatusHud_SetLife(RacerStatusHud *self, s32 racer, s32 value);
void RacerStatusHud_SetMonsterStatusIcon(RacerStatusHud *self, s32 player, s32 icon);
void RacerStatusHud_SetRacer(RacerStatusHud *self, s32 player, s32 racer, s32 icon);
void RacerStatusHud_SetRacerStatusIcon(RacerStatusHud *self, s32 player, s32 icon);
void RacerStatusHud_SetRank(RacerStatusHud *self, s32 arg1, s32 arg2);
void RacerStatusHud_SetResultLabel(RacerStatusHud *self, s32 racer, s32 value);
void RacerStatusHud_SetSetCardCount(s32 *arg0, s32 arg1, s32 arg2);
void RacerStatusHud_SetSetCardIcon(s32 *arg0, s32 arg1, s32 arg2, s32 arg3);
void RacerStatusHud_SetUsedCard(RacerStatusHud *self, s32 racer, s32 value);
void RacerStatusHud_SetVisible(RacerStatusHud *self, s32 arg1, s32 arg2);
void RacerStatusHud_Start(RacerStatusHud *self);
void RacerStatusHud_Update(RacerStatusHud *self);
RacerStatusHud *RacerStatusHud_ctor(RacerStatusHud *self);
void *RacerStatusHud_dtor(RacerStatusHud *self, s32 arg1);
void __dl__FPv(s32 arg0);
s32 operator_new(s32 arg0, s32 arg1);

/* 8008C388 size 0x10 proven: clears two impl pointers */
RacerStatusHud *RacerStatusHud_ctor(RacerStatusHud *self) {
    self->impl2P = NULL;
    self->impl4P = NULL;
    return self;
}

/* 8008C398 size 0x88 proven: deletes either impl */
void *RacerStatusHud_dtor(RacerStatusHud *self, s32 arg1) {
    void *temp_r3;
    void *temp_r3_2;

    if (self != NULL) {
        temp_r3 = self->impl2P;
        if (temp_r3 != NULL) {
            RacerStatusHud2P_dtor(temp_r3, 1);
            self->impl2P = NULL;
        }
        temp_r3_2 = self->impl4P;
        if (temp_r3_2 != NULL) {
            RacerStatusHud4P_dtor(temp_r3_2, 1);
            self->impl4P = NULL;
        }
        if (arg1 > 0) {
            __dl__FPv((s32) self);
        }
    }
    return self;
}

/* 8008C420 size 0x8C proven: impl 1EBC for up to 2 players, impl E4 for 3+ */
void RacerStatusHud_Load(RacerStatusHud *self, void *arg1) {
    s32 var_r3;
    s32 var_r3_2;

    if ((s32) M2C_FIELD(arg1, s32 *, 0x73C) <= 2) {
        var_r3 = operator_new(0x1EBC, 1);
        if (var_r3 != 0) {
            var_r3 = RacerStatusHud2P_ctor((void *) var_r3);
        }
        self->impl2P = (void *) var_r3;
        RacerStatusHud2P_Create((void *) var_r3, arg1);
        return;
    }
    var_r3_2 = operator_new(0xE4, 1);
    if (var_r3_2 != 0) {
        var_r3_2 = RacerStatusHud4P_ctor((void *) var_r3_2);
    }
    self->impl4P = (void *) var_r3_2;
    RacerStatusHud4P_Create((void *) var_r3_2, arg1);
}

/* 8008C4AC size 0x4C likely: forwards to impl | live: ran only where expected */
/* Resets the rider list of the race display. Only one of the two versions exists: impl2P for up to 2 players,
 * impl4P for more. */
void RacerStatusHud_Reset(RacerStatusHud *self) {
    if (self->impl2P != NULL) {
        RacerStatusHud2P_Reset(self->impl2P);
    }
    if (self->impl4P != NULL) {
        RacerStatusHud4P_Reset(self->impl4P);
    }
}

/* 8008C4F8 size 0x4C likely: forwards to impl | live: ran only where expected */
void RacerStatusHud_Start(RacerStatusHud *self) {
    void *temp_r0;
    void *temp_r3;

    temp_r0 = self->impl2P;
    if (temp_r0 != NULL) {
        RacerStatusHud2P_Start(temp_r0);
    }
    temp_r3 = self->impl4P;
    if (temp_r3 != NULL) {
        RacerStatusHud4P_Start(temp_r3);
    }
}

/* 8008C544 size 0x4C proven: forwards to impl */
/* Updates the rider list of the race display, whichever version is in use. */
void RacerStatusHud_Update(RacerStatusHud *self) {
    if (self->impl2P != NULL) {
        RacerStatusHud2P_Update(self->impl2P);
    }
    if (self->impl4P != NULL) {
        RacerStatusHud4P_Update(self->impl4P);
    }
}

/* 8008C590 size 0x4C proven: forwards to impl */
void RacerStatusHud_Draw(RacerStatusHud *self) {
    void *temp_r0;
    void *temp_r3;

    temp_r0 = self->impl2P;
    if (temp_r0 != NULL) {
        RacerStatusHud2P_Draw(temp_r0);
    }
    temp_r3 = self->impl4P;
    if (temp_r3 != NULL) {
        RacerStatusHud4P_Draw(temp_r3);
    }
}

/* 8008C5DC size 0x2C tested: live test: Repeated live: value 0 hides the whole racer list, 1 brings it back. | was RacerStatusHud_SetUnk118C */
void RacerStatusHud_SetVisible(RacerStatusHud *self, s32 arg1, s32 arg2) {
    void *temp_r3;
    void *temp_r6;

    temp_r6 = self->impl2P;
    if (temp_r6 != NULL) {
        M2C_FIELD(temp_r6, s32 *, 0x118C) = arg2;
    }
    temp_r3 = self->impl4P;
    if (temp_r3 != NULL) {
        M2C_FIELD((temp_r3 + (arg1 * 4)), s32 *, 0x48) = arg2;
    }
}

/* 8008C608 size 0x6C likely: racer, char, player | live: ran only where expected */
/* Sets which racer a row of the rider list shows. The version for more than 2 players has no icon. */
void RacerStatusHud_SetRacer(RacerStatusHud *self, s32 player, s32 racer, s32 icon) {
    if (self->impl2P != NULL) {
        RacerStatusHud2P_SetRacer(self->impl2P, player, racer, icon);
    }
    if (self->impl4P != NULL) {
        RacerStatusHud4P_SetRacer(self->impl4P, player, racer);
    }
}

/* 8008C674 size 0x2C tested: called with racer rank | live: off and written values: order of the rows in the racer list changes */
void RacerStatusHud_SetRank(RacerStatusHud *self, s32 arg1, s32 arg2) {
    void *temp_r3;
    void *temp_r6;

    temp_r6 = self->impl2P;
    if (temp_r6 != NULL) {
        M2C_FIELD((temp_r6 + (arg1 * 4)), s32 *, 0x11B0) = arg2;
    }
    temp_r3 = self->impl4P;
    if (temp_r3 != NULL) {
        RacerStatusHud4P_SetRank(temp_r3, arg1, arg2);
    }
}

/* 8008C6A0 size 0x14 tested: live test: The caller passes Racer_GetFieldMonster. Live: -1 removes the round monster badge, and 3 and 60 show it. The badge looked the same for both, so the evidence that 'that monster's picture' ap */
/* Shows the field monster of a racer in the list. Only the version for up to 2 players has this. value is the
 * card. */
void RacerStatusHud_SetFieldMonster(RacerStatusHud *self, s32 racer, s32 value) {
    if (self->impl2P != NULL) {
        RacerStatusHud2P_SetFieldMonster(self->impl2P, racer, value);
    }
}

/* 8008C6B4 size 0x1C tested: called with racer set-card count | live: off and written values: number of set cards in the racer list changes */
void RacerStatusHud_SetSetCardCount(s32 *arg0, s32 arg1, s32 arg2) {
    s32 temp_r3;

    temp_r3 = *arg0;
    if (temp_r3 != 0) {
        M2C_FIELD((temp_r3 + (arg1 * 4)), s32 *, 0x1250) = arg2;
    }
}

/* 8008C6D0 size 0x1C tested: called with racer hand count | live: off and written values: number of hand cards in the racer list changes */
void RacerStatusHud_SetHandCount(s32 *arg0, s32 arg1, s32 arg2) {
    s32 temp_r3;

    temp_r3 = *arg0;
    if (temp_r3 != 0) {
        M2C_FIELD((temp_r3 + (arg1 * 4)), s32 *, 0x1270) = arg2;
    }
}

/* 8008C6EC size 0x14 tested: face frame change on damage | live: written values change the face picture of the row */
/* Sets the face picture of a racer in the list. Only the version for up to 2 players has this. */
void RacerStatusHud_SetFace(RacerStatusHud *self, s32 racer, s32 value) {
    if (self->impl2P != NULL) {
        RacerStatusHud2P_SetFace(self->impl2P, racer, value);
    }
}

/* 8008C700 size 0x14 tested: 4-digit life of the racer | live: off and written values: LP number of the row changes */
/* Sets the life points of a racer in the list. Only the version for up to 2 players has this. */
void RacerStatusHud_SetLife(RacerStatusHud *self, s32 racer, s32 value) {
    if (self->impl2P != NULL) {
        RacerStatusHud2P_SetLife(self->impl2P, racer, value);
    }
}

/* 8008C714 size 0x14 tested: live test: The old name says nothing. The evidence has the values reversed: live, 0 shows RETIRE, 1 and 2 show Finish, and -1 shows nothing. 'FinishPlate' would suggest only one of them. It forwards t */
/* Shows the finish label of a racer in the list: -1 nothing, 0 RETIRE, 1 and 2 Finish. Only the version for up
 * to 2 players has this. */
void RacerStatusHud_SetResultLabel(RacerStatusHud *self, s32 racer, s32 value) {
    if (self->impl2P != NULL) {
        RacerStatusHud2P_SetResultLabel(self->impl2P, racer, value);
    }
}

/* 8008C728 size 0x20 tested: live test: Live, this layer (0) shows Status up (9), Status down (10), Summon (12), Attack (16) and Trap (20), plus ring bursts (1 to 3) and the card picture (24 to 26). None is a lasting status icon. */
/* Shows a status icon for the racer. Only the version for up to 2 players has this. */
void RacerStatusHud_SetRacerStatusIcon(RacerStatusHud *self, s32 player, s32 icon) {
    if (self->impl2P != NULL) {
        RacerStatusHud2P_SetStatusIcon(self->impl2P, 0, player, icon);
    }
}

/* 8008C748 size 0x20 tested: live test: BETTER NAME, not the proposed ShowIconFlash. I called the A and B functions with the same numbers: A draws on the racer's bar, B on the monster emblem at its left edge. B is not only a flas */
/* Shows a status icon for the racer's monster. Only the version for up to 2 players has this. */
void RacerStatusHud_SetMonsterStatusIcon(RacerStatusHud *self, s32 player, s32 icon) {
    if (self->impl2P != NULL) {
        RacerStatusHud2P_SetStatusIcon(self->impl2P, 1, player, icon);
    }
}

/* 8008C768 size 0x28 tested: per set-slot icon | live: icon in the set card row changes */
void RacerStatusHud_SetSetCardIcon(s32 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 temp_r3;

    temp_r3 = *arg0;
    if (temp_r3 != 0) {
        RacerStatusHud2P_SetCardIcon(temp_r3, 0, arg1, arg2, arg3);
    }
}

/* 8008C790 size 0x28 tested: per hand-slot icon | live: icon in the hand card row changes */
void RacerStatusHud_SetHandCardIcon(s32 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 temp_r3;

    temp_r3 = *arg0;
    if (temp_r3 != 0) {
        RacerStatusHud2P_SetCardIcon(temp_r3, 1, arg1, arg2, arg3);
    }
}

/* 8008C7B8 size 0x14 tested: live test: Repeated live: different numbers followed by status 25 show different small card pictures beside the racer. RaceManager_FlushHudStatus passes the card number. Its 2P counterpart 80105710 (R */
/* Shows the card a racer has just used. Only the version for up to 2 players has this. value is the card. */
void RacerStatusHud_SetUsedCard(RacerStatusHud *self, s32 racer, s32 value) {
    if (self->impl2P != NULL) {
        RacerStatusHud2P_SetUsedCard(self->impl2P, racer, value);
    }
}
