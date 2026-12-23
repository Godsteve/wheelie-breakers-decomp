/* game/menu/race_race_hud_cutin__80121B4C.c: RaceCutinHud_PlayCharacter. Belongs to game/menu/race_race_hud_cutin.c, kept apart because its declarations differ from its neighbours'. */
/* 80121B4C size 0x77C proven: view a1, character a2, kind a3 1..6 */
#include "wb/menu.h"

#pragma dont_inline off
#pragma inline_depth(8)
#pragma always_inline on
#pragma cplusplus on
extern "C" {
void Anm_Restart(void *anm);
void Anm_SetFrame(void *anm, f32 frame);
void *Anm_GetObj(void *anm);
void Model_SetAnim(void *model, void *obj);
void Model_RemoveAnimByKind(void *model, s32 option);

/* the pictures that slide in when a character speaks during a race */
typedef struct RaceCutinHud {
    void *mcFile;                   /* 0x00 own copy of the model file of the announcer */
    void *characterFile;            /* 0x04 the same for the characters */
    void *animResource;             /* 0x08 */
    void *textureResource;          /* 0x0C */
    void *mcModel;                  /* 0x10 */
    void *modelSets[2][2];          /* 0x14 two models for each side, they share the characters */
    void *characterModels[2];       /* 0x24 the one in use */
    void *mcAnims[4];               /* 0x2C */
    void *characterAnims[10];       /* 0x3C five for each side: in (2), out (2), picture */
    s32 isTwoPlayers;               /* 0x64 */
    s32 loaded;                     /* 0x68 */
    s32 mcState;                    /* 0x6C */
    s32 characterState[2];          /* 0x70 0 hidden, 1 coming, 2 leaving, 3 speaking */
    Vec3f mcPos;                    /* 0x78 */
    Vec3f characterPos;             /* 0x84 */
    Vec3f scale;                    /* 0x90 */
} RaceCutinHud;

typedef struct CharacterTable {
    s32 values[16];
} CharacterTable;

extern const CharacterTable lbl_80260A98; /* which of the two models has the character */
extern const CharacterTable lbl_80260AD8; /* number of his first picture */

static inline void StartCharacter(RaceCutinHud *self, s32 side, s32 state) {
    self->characterState[side] = state;
    for (s32 i = 0; i < 2; i++) {
        Model_RemoveAnimByKind(self->modelSets[side][i], 0);
        Model_RemoveAnimByKind(self->modelSets[side][i], 2);
        Model_RemoveAnimByKind(self->modelSets[side][i], 4);
    }
}

static inline void PlayCharacterAnim(RaceCutinHud *self, s32 side, s32 anim) {
    void **anm = &self->characterAnims[side * 5 + anim];

    Anm_Restart(*anm);
    Model_SetAnim(self->characterModels[side], Anm_GetObj(*anm));
}

static inline void SetPicture(RaceCutinHud *self, s32 side, s32 picture) {
    void **anm = &self->characterAnims[side * 5 + 4];

    Anm_SetFrame(*anm, (f32)picture);
    Model_SetAnim(self->characterModels[side], Anm_GetObj(*anm));
}

/* Shows or hides the cut-in of a character. side is 0 or 1. animation: 1 come in, 2 go out, 3 come in and leave
 * by itself; 4 to 6 are the same with the second picture of the character. Any other value switches the picture
 * off. */
void RaceCutinHud_PlayCharacter(RaceCutinHud *self, s32 side, s32 character, s32 animation) {
    if (side < 0 || side >= 2) {
        return;
    }
    if (self->modelSets[side][0] != NULL) {
        /* which of the two models and which picture belongs to the character */
        CharacterTable modelNumbers = lbl_80260A98;
        CharacterTable pictures = lbl_80260AD8;
        s32 picture = pictures.values[character];

        self->characterModels[side] = self->modelSets[side][modelNumbers.values[character]];
        switch (animation) {
        case 1:
            StartCharacter(self, side, 1);
            PlayCharacterAnim(self, side, 0);
            PlayCharacterAnim(self, side, 1);
            SetPicture(self, side, picture);
            break;
        case 2:
            StartCharacter(self, side, 2);
            PlayCharacterAnim(self, side, 2);
            PlayCharacterAnim(self, side, 3);
            SetPicture(self, side, picture);
            break;
        case 3:
            StartCharacter(self, side, 3);
            PlayCharacterAnim(self, side, 0);
            PlayCharacterAnim(self, side, 1);
            SetPicture(self, side, picture);
            break;
        case 4:
            StartCharacter(self, side, 1);
            PlayCharacterAnim(self, side, 0);
            PlayCharacterAnim(self, side, 1);
            /* second picture of the character */
            SetPicture(self, side, picture + 1);
            break;
        case 5:
            StartCharacter(self, side, 2);
            PlayCharacterAnim(self, side, 2);
            PlayCharacterAnim(self, side, 3);
            SetPicture(self, side, picture + 1);
            break;
        case 6:
            StartCharacter(self, side, 3);
            PlayCharacterAnim(self, side, 0);
            PlayCharacterAnim(self, side, 1);
            SetPicture(self, side, picture + 1);
            break;
        default:
            self->characterState[side] = 0;
            break;
        }
    } else {
        self->characterState[side] = 0;
    }
}
}
#pragma cplusplus reset
