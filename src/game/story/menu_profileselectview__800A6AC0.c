/* game/story/menu_profileselectview__800A6AC0.c: ProfileSelectView_Start. Belongs to game/story/menu_profileselectview.c, kept apart because its declarations differ from its neighbours'. */
/* 800A6AC0 size 0x154 tested: binds texts by message id and starts the open anims; class name invented | live: Start off: models are loaded but buttons and texts are missing; Load ran before it */
#include "wb/story.h"

extern void *gTextData;
typedef struct GameDataProfile {
    u8 unk0[0x3544];
    s32 activeProfile; /* 0x3544 */
} GameDataProfile;
extern GameDataProfile *gGameData;
extern void *gMenuData;
void *TextData_GetText(void *self, s32 file, s32 group, s32 index);
void MenuData_SetHelpText(void *self, void *text);

typedef struct AnmObj {
    u8 unk0[0x20];
    s32 lastFrame; /* 0x20 */
} AnmObj;

void Anm_SetFrame(void *anm, f32 frame);
void Anm_Stop(void *anm);
void Anm_Restart(void *anm);
void *Anm_GetObj(void *anm);
void Model_SetAnim(void *model, void *anmObj);

typedef struct ProfileSelectView {
    void *models[8];
    AnmObj *anims[21];  /* 0x020: 2 per profile */
    s32 buttonState[3]; /* 0x074 */
    s32 cursor;         /* 0x080 */
    s32 ready;          /* 0x084 */
    u8 unk88[0xC0];
    void *texts[6];     /* 0x148: 3-5 are the help lines */
} ProfileSelectView;

extern s32 lbl_8026A168[6]; /* text files */
extern s32 lbl_802A6998[6]; /* text groups */
extern s32 lbl_8026A180[6]; /* text indices */
#pragma cplusplus on
extern "C" {
/* Puts the profile choice page into its start state: the last chosen button is selected, and the texts are
 * fetched. */
void ProfileSelectView_Start(ProfileSelectView *self) {
    void *textData;
    self->buttonState[0] = 1;
    self->buttonState[1] = 1;
    self->buttonState[2] = 1;
    s32 cursor = gGameData->activeProfile;
    self->cursor = cursor;
    self->buttonState[cursor] = 0;
    /* Animation 0 of a button = selected, 1 = not selected. */
    Anm_Restart(self->anims[cursor * 2]);
    Model_SetAnim(self->models[cursor], Anm_GetObj(self->anims[cursor * 2]));
    for (s32 i = 0; i < 6; i++) {
        /* All animations stand at their end, so nothing moves at the start. */
        Anm_SetFrame(self->anims[i], self->anims[i]->lastFrame);
    }
    textData = gTextData;
    if (textData != NULL) {
        for (s32 i = 0; i < 6; i++) {
            /* Texts 0 to 2 are the buttons, 3 to 5 the help lines. */
            self->texts[i] = TextData_GetText(textData, lbl_8026A168[i], lbl_802A6998[i], lbl_8026A180[i]);
        }
    }
    MenuData_SetHelpText(gMenuData, self->texts[self->cursor + 3]);
    self->ready = 1;
}
}
#pragma cplusplus reset
