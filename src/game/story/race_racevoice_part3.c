/* game/story/race_racevoice_part3.c  0x800A5AA0-0x800A6530. File name and borders are suggestions; see docs/regions/story.md. */
#include "wb/story.h"


/* 800A5AA0 size 0xA90 tested: picks announcer ids by kind 1-10h with random choice, plays up to 5 in a row | live: request of the announcer written in memory: off: stays queued; on: STR_VOICE_MC_ line plays */
/* the tables of the original file, in the order they have there: the code shares one base address */
/* column of sRaceVoiceIds by request kind */
static s32 sKindColumn[22] = {
    -1, 12, 14, 13, 15, 19, 31, 32, 33, 36, 60, 59,
    44, 40, 39, 0, 41, 42, 43, 0, 0, 0,
};
/* monsters with an own line, by character */
static s16 sMonsters[16][5] = {
    {-1, -1, -1, -1, -1},
    {0, 1, 2, 3, 4},
    {5, 6, 7, 8, -1},
    {9, 10, 11, 12, 13},
    {14, 15, -1, -1, -1},
    {16, 17, -1, -1, -1},
    {18, 19, -1, -1, -1},
    {20, 21, -1, -1, -1},
    {22, 23, 24, -1, -1},
    {25, 26, -1, -1, -1},
    {27, 28, -1, -1, -1},
    {29, 30, -1, -1, -1},
    {31, -1, -1, -1, -1},
    {9, 10, 11, 12, 13},
    {9, 10, 11, 12, 13},
    {22, 23, 24, -1, -1},
};
static s16 sMonstersKind6[16][5] = {
    {-1, -1, -1, 0, 0},
    {1, 0, 4, 0, 0},
    {7, 5, -1, 0, 0},
    {9, 12, -1, 0, 0},
    {-1, 14, -1, 0, 0},
    {17, 16, -1, 0, 0},
    {-1, -1, -1, 0, 0},
    {-1, 20, 21, 0, 0},
    {23, -1, -1, 0, 0},
    {25, -1, -1, 0, 0},
    {27, 28, -1, 0, 0},
    {30, 29, -1, 0, 0},
    {-1, -1, -1, 0, 0},
    {9, 12, -1, 0, 0},
    {9, 12, -1, 0, 0},
    {23, -1, -1, 0, 0},
};
static s16 sNaviMonsters[5] = {
    0, 14, 5, -1, 31,
};
static s16 sNaviNumbers[12] = {
    1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12,
};
static s32 sNaviIds[16] = {
    39, 75, 76, 77, 78, 79, 80, 81, 82, 83, 84, 85,
    86, 39, 40, 41,
};

extern const f32 lbl_803B2FA8;
extern void *gSoundManager;
s32 rand(void);
void SoundManager_Play(void *manager, s32 soundId, void **handle, s32 speaker, s32 fadeFrames, f32 volume, f32 pitch);
void SoundManager_Stop(void *manager, void **handle, s32 fadeFrames);
void RaceManager_SetCutinHudVisible(void *manager, s32 visible);

/* chooses the lines of a requested announcement and starts the first one */
void RaceVoice_UpdateNavi(RaceVoice *self) {
    s32 start = 0;
    s32 queued;
    s32 random;
    s32 i;
    s32 soundId;

    if (self->naviRequest != 0) {
        if (self->naviHandle == NULL) {
            start = 1;
        } else if (self->naviRequest == 4 || self->naviRequest == 6) {
            start = 1;
        }
    }
    if (start) {
        self->naviIds[0] = 0;
        random = rand() % 100;
        queued = 0;
        switch (self->naviRequest) {
        case 1:
            if (self->naviArg0 == 1) {
                self->naviIds[0] = 0x1E;
            } else if (random < 50) {
                self->naviIds[0] = 0x1F;
            } else {
                self->naviIds[0] = 0x20;
            }
            break;
        case 2:
            if (self->random1F4 < 85) {
                if (self->naviArg0 < 3) {
                    if (self->random1F4 < 35) {
                        self->naviIds[0] = 0x21;
                    } else {
                        self->naviIds[0] = 0x23;
                    }
                } else {
                    if (self->random1F4 < 23) {
                        self->naviIds[0] = 0x21;
                    } else if (self->random1F4 < 46) {
                        self->naviIds[0] = 0x22;
                    } else {
                        self->naviIds[0] = 0x21;
                    }
                }
            }
            break;
        case 3:
            if (self->naviArg0 == 1) {
                if (random < 50) {
                    self->naviIds[0] = 0x24;
                } else {
                    self->naviIds[0] = 0x25;
                }
            } else {
                if (random < 50) {
                    self->naviIds[0] = 0x24;
                } else {
                    self->naviIds[0] = 0x26;
                }
            }
            break;
        case 4:
            if (self->naviArg0 == 0) {
                if (self->random1F8 < 34) {
                    self->naviIds[0] = 0x27;
                } else if (self->random1F8 < 67) {
                    self->naviIds[0] = 0x28;
                } else {
                    self->naviIds[0] = 0x29;
                }
            } else if (self->naviArg0 == 1) {
                if (self->random1F8 < 50) {
                    self->naviIds[0] = 0x2b;
                } else {
                    self->naviIds[0] = 0x2c;
                }
            } else if (self->naviArg0 == 2) {
                if (self->random1F8 < 50) {
                    self->naviIds[0] = 0x2a;
                } else if (self->random1F8 < 75) {
                    self->naviIds[0] = 0x2b;
                } else {
                    self->naviIds[0] = 0x2c;
                }
            } else if (self->naviArg0 == 3) {
                self->naviIds[0] = 0x2A;
            } else {
                if (self->random1F8 < 34) {
                    self->naviIds[0] = 0x2d;
                } else if (self->random1F8 < 67) {
                    self->naviIds[0] = 0x2e;
                } else {
                    self->naviIds[0] = 0x2f;
                }
            }
            if (self->naviHandle == NULL) {
                if (self->naviArg1 == 0) {
                    self->naviIds[1] = self->naviIds[0];
                    self->naviIds[0] = 0x6F;
                } else if (self->naviArg1 == 1) {
                    self->naviIds[1] = self->naviIds[0];
                    self->naviIds[0] = 0x70;
                }
                if (self->naviArg2 == 1) {
                    if (self->naviIds[1] != 0) {
                        self->naviIds[2] = 0x61;
                    } else {
                        self->naviIds[1] = 0x61;
                    }
                }
            } else {
                queued = 1;
                self->naviIds[1] = self->naviIds[0];
                if (self->naviArg2 == 1) {
                    if (self->naviIds[1] != 0) {
                        self->naviIds[2] = 0x61;
                    } else {
                        self->naviIds[1] = 0x61;
                    }
                }
            }
            break;
        case 5:
            if (self->naviArg0 == 0) {
                if (self->random1F8 < 34) {
                    self->naviIds[0] = 0x27;
                } else if (self->random1F8 < 67) {
                    self->naviIds[0] = 0x28;
                } else {
                    self->naviIds[0] = 0x29;
                }
            } else if (self->naviArg0 == 1) {
                self->naviIds[0] = 0x27;
            } else if (self->naviArg0 == 2) {
                self->naviIds[0] = 0x2A;
            } else if (self->naviArg0 == 3) {
                self->naviIds[0] = 0x2A;
            } else {
                if (self->random1F8 < 34) {
                    self->naviIds[0] = 0x2d;
                } else if (self->random1F8 < 67) {
                    self->naviIds[0] = 0x2e;
                } else {
                    self->naviIds[0] = 0x2f;
                }
            }
            if (self->naviHandle == NULL) {
                self->naviIds[1] = self->naviIds[0];
                self->naviIds[0] = 0x70;
                if (self->naviArg2 == 1) {
                    if (self->naviIds[1] != 0) {
                        self->naviIds[2] = 0x61;
                    } else {
                        self->naviIds[1] = 0x61;
                    }
                }
            } else {
                queued = 1;
                self->naviIds[1] = self->naviIds[0];
                if (self->naviArg2 == 1) {
                    if (self->naviIds[1] != 0) {
                        self->naviIds[2] = 0x61;
                    } else {
                        self->naviIds[1] = 0x61;
                    }
                }
            }
            break;
        case 6:
            if (self->naviHandle == NULL) {
                self->naviIds[1] = sNaviIds[self->naviArg0];
                if (self->naviArg1 == 0) {
                    self->naviIds[0] = 0x6F;
                } else if (self->naviArg1 == 1) {
                    self->naviIds[0] = 0x70;
                } else if (self->naviArg1 == 2) {
                    self->naviIds[0] = 0x71;
                } else {
                    self->naviIds[0] = self->naviIds[1];
                    self->naviIds[1] = 0;
                }
            } else {
                queued = 1;
                self->naviIds[1] = sNaviIds[self->naviArg0];
            }
            break;
        case 7:
            if (self->naviArg1 == 0) {
                self->naviIds[0] = 0x6F;
            } else if (self->naviArg1 == 1) {
                self->naviIds[0] = 0x70;
            }
            self->naviIds[1] = 0;
            break;
        case 8:
            if (random < 101) {
                if (random < 16) {
                    self->naviIds[0] = 0x30;
                } else if (random < 32) {
                    self->naviIds[0] = 0x31;
                } else {
                    self->naviIds[0] = 0x32;
                }
            }
            break;
        case 9:
            if (random < 34) {
                self->naviIds[0] = 0x33;
            } else if (random < 67) {
                self->naviIds[0] = 0x34;
            } else {
                self->naviIds[0] = 0x35;
            }
            break;
        case 10:
            if (self->naviArg0 == 0) {
                for (i = 0; i < 5; i++) {
                    if (self->naviArg0 == sNaviMonsters[i]) {
                        self->naviIds[0] = i + 0x36;
                    }
                }
            }
            if (self->naviIds[0] == 0 || random < 30) {
                self->naviIds[0] = 0x3E;
            }
            break;
        case 11:
            for (i = 0; i < 5; i++) {
                if (self->naviArg0 == sNaviMonsters[i]) {
                    self->naviIds[0] = i + 0x36;
                }
            }
            if (self->naviIds[0] == 0 || random < 50) {
                random = rand() % 100;
                if (random < 33) {
                    self->naviIds[0] = 0x3b;
                } else if (random < 66) {
                    self->naviIds[0] = 0x3c;
                } else {
                    self->naviIds[0] = 0x3d;
                }
            }
            break;
        case 12:
            if (self->naviArg0 == 1) {
                if (random < 35) {
                    self->naviIds[0] = 0x82;
                } else if (random < 50) {
                    if (self->unk1E4 != 0) {
                        self->naviIds[0] = 0x5E;
                    } else {
                        self->naviIds[0] = 0x82;
                    }
                } else if (random < 66) {
                    self->naviIds[0] = 0x57;
                } else if (random < 83) {
                    self->naviIds[0] = 0x58;
                } else {
                    self->naviIds[0] = 0x59;
                }
            } else {
                if (random < 33) {
                    self->naviIds[0] = 0x57;
                } else if (random < 66) {
                    self->naviIds[0] = 0x58;
                } else {
                    self->naviIds[0] = 0x59;
                }
            }
            break;
        case 13:
            if (random < 33) {
                self->naviIds[0] = 0x5a;
            } else if (random < 66) {
                self->naviIds[0] = 0x5b;
            } else {
                self->naviIds[0] = 0x5c;
            }
            break;
        case 14:
            for (i = 0; i < 12; i++) {
                if (self->naviArg0 == sNaviNumbers[i]) {
                    self->naviIds[0] = i + 0x4B;
                    break;
                }
            }
            break;
        case 15:
            self->naviIds[0] = 0x6F;
            if (self->naviArg0 == 1) {
                self->naviIds[1] = 0x75;
            }
            break;
        case 16:
            switch (self->naviArg0) {
            case 0:
                self->naviIds[0] = 0x5D;
                break;
            case 1:
                if (self->unk1E9[0] != 0) {
                    self->naviIds[0] = 0x5F;
                } else {
                    self->naviIds[0] = 0x82;
                }
                *(s8 *)&self->unk1E9[0] = !self->unk1E9[0];
                break;
            case 2:
                if (self->unk1E4 != 0) {
                    self->naviIds[0] = 0x5E;
                }
                break;
            case 3:
                self->naviIds[0] = 0x60;
                break;
            case 4:
                self->naviIds[0] = 0x61;
                break;
            }
            break;
        }
        if ((u32)self->naviIds[0] == 0x36 || (u32)self->naviIds[0] == 0x37 || (u32)self->naviIds[0] == 0x38 || (u32)self->naviIds[0] == 0x3A) {
            if (rand() % 100 < 10 && self->unk1E4 != 0) {
                self->naviIds[1] = 0x5E;
            }
        }
        soundId = self->naviIds[0];
        if (soundId != 0 && !queued) {
            if (self->unk1E4 == 0) {
                soundId += 102;
            }
            SoundManager_Play(gSoundManager, soundId, &self->naviHandle, 0, 0, lbl_803B2FA8, 1.0f);
            RaceManager_SetCutinHudVisible(self->raceManager, 1);
            if (self->frontHandle != NULL) {
                SoundManager_Stop(gSoundManager, &self->frontHandle, 5);
            }
            self->naviPlaying = self->naviRequest;
        }
        self->naviRequest = 0;
    }
}
