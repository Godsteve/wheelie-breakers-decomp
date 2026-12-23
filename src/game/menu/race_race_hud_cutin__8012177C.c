/* game/menu/race_race_hud_cutin__8012177C.c: RaceCutinHud_Update. Belongs to game/menu/race_race_hud_cutin.c, kept apart because its declarations differ from its neighbours'. */
/* 8012177C size 0x1E8 proven: steps mc and chr anims by state */
#include "wb/menu.h"

#pragma dont_inline off
#pragma inline_depth(8)
#pragma always_inline on
#pragma cplusplus on
extern "C" {
void Anm_Restart(void *anm);
void *Anm_GetObj(void *anm);
s32 Anm_IsEnd(void *anm);
void Model_SetAnim(void *model, void *obj);
void Model_RemoveAnimByKind(void *model, s32 option);

typedef struct RaceCutinHud {
    u8 unk0[0x10];
    void *mcModel;                /* 0x10 */
    u8 unk14[0x10];
    void *characterModels[2];     /* 0x24 */
    void *mcAnims[4];             /* 0x2C in model and texture, then out */
    void *characterAnims[10];     /* 0x3C five for each side, the fifth is not used here */
    u8 unk64[4];
    s32 loaded;                   /* 0x68 */
    s32 mcState;                  /* 0x6C 0 hidden, 1 coming, 2 leaving, 3 speaking */
    s32 characterState[2];        /* 0x70 */
} RaceCutinHud;

static inline s32 IsMcEnd(RaceCutinHud *self) {
    s32 isEnd = 1;

    if (self->mcModel != NULL) {
        switch (self->mcState) {
        case 1:
            isEnd = Anm_IsEnd(self->mcAnims[0]);
            break;
        case 2:
            isEnd = Anm_IsEnd(self->mcAnims[2]);
            break;
        }
    }
    return isEnd;
}

static inline s32 IsCharacterEnd(RaceCutinHud *self, s32 side) {
    s32 isEnd = 1;

    if (self->characterModels[side] != NULL) {
        switch (self->characterState[side]) {
        case 1:
        case 3:
            isEnd = Anm_IsEnd(self->characterAnims[side * 5]);
            break;
        case 2:
            isEnd = Anm_IsEnd(self->characterAnims[side * 5 + 2]);
            break;
        }
    }
    return isEnd;
}

static inline void HideCharacter(RaceCutinHud *self, s32 side) {
    if (side >= 0 && side < 2 && self->characterModels[side] != NULL) {
        self->characterState[side] = 2;
        Model_RemoveAnimByKind(self->characterModels[side], 0);
        {
            s32 index = side * 5 + 2;
            Anm_Restart(self->characterAnims[index]);
            Model_SetAnim(self->characterModels[side], Anm_GetObj(self->characterAnims[index]));
        }
        {
            s32 index = side * 5 + 3;
            Anm_Restart(self->characterAnims[index]);
            Model_SetAnim(self->characterModels[side], Anm_GetObj(self->characterAnims[index]));
        }
    }
}

/* Watches the cut-in animations: when the way out has ended, the picture is hidden. State 3 is a picture that
 * comes in and is hidden right after it. */
void RaceCutinHud_Update(RaceCutinHud *self) {
    /* the announcer has left */
    if (self->mcState == 2 && IsMcEnd(self)) {
        self->mcState = 0;
    }
    for (s32 i = 0; i < 2; i++) {
        /* come in, then start hiding by itself */
        if (self->characterState[i] == 3) {
            if (IsCharacterEnd(self, i)) {
                HideCharacter(self, i);
            }
        /* on the way out */
        } else if (self->characterState[i] == 2) {
            if (IsCharacterEnd(self, i)) {
                self->characterState[i] = 0;
            }
        }
    }
}
}
#pragma cplusplus reset
