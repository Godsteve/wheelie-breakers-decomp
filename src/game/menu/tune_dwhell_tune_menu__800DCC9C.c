/* game/menu/tune_dwhell_tune_menu__800DCC9C.c: CDwhellTuneMenuView_Init. Belongs to game/menu/tune_dwhell_tune_menu.c, kept apart because its declarations differ from its neighbours'. */
/* 800DCC9C size 0x150 likely: resets anims, 4 texts, scale | live: ran only where expected */
#include "wb/menu.h"

#pragma use_lmw_stmw off
typedef struct GraphicsSystem {
    /* 0x00 */ u8 unk0[0x18];
    /* 0x18 */ u8 widescreen;
} GraphicsSystem;

extern GraphicsSystem *g_graphics;
typedef struct Anm {
    /* 0x00 */ u8 unk0[0x20];
    /* 0x20 */ s32 length;
} Anm;

void Anm_Restart(Anm *self);
void *Anm_GetObj(Anm *self);
void Anm_SetFrame(Anm *self, f32 frame);
void Anm_dtor(Anm *self, s32 flag);
void Model_SetAnim(void *model, void *anmObj);
void Model_dtor(void *self, s32 flag);
typedef struct DwhellTuneMenuView {
    /* 0x00 */ void *buttonModels[3];
    /* 0x0C */ void *iconModels[3];
    /* 0x18 */ Anm *anims[4];
    /* 0x28 */ void *res;
    /* 0x2C */ u8 unk2C[0x2C];
    /* 0x58 */ s32 isIdle[2];
    /* 0x60 */ s32 cursor;
    /* 0x64 */ s32 visible;
    /* 0x68 */ u8 unk68[0x80];
    /* 0xE8 */ const char *texts[4];
    /* 0xF8 */ s32 unkF8;
    /* 0xFC */ Vec3f scale;
} DwhellTuneMenuView; /* size 0x108 */

extern void *gTextData;
extern s32 lbl_80257EC0[4]; /* file */
extern s32 lbl_8026F850[4]; /* group */
extern s32 lbl_8026F860[4]; /* index */
const char *TextData_GetText(void *self, s32 file, s32 group, s32 index);

/* Puts the view of the Duel Runner tuning menu in its start state: first button chosen, all animations at their
 * end, the four texts fetched and the scale for wide screens set. */
void CDwhellTuneMenuView_Init(DwhellTuneMenuView *self) {
    void *textData;
    s32 i5;
    s32 i;

    for (i = 0; i < 2; i++) {
        self->isIdle[i] = 1;
    }
    self->cursor = 0;
    /* the button at the cursor is the chosen one */
    self->isIdle[self->cursor] = 0;
    Anm_Restart(self->anims[0]);
    Model_SetAnim(self->buttonModels[0], Anm_GetObj(self->anims[0]));
    for (i5 = 0; i5 < 4; i5++) {
        /* jump to the end, so nothing moves at the start */
        Anm_SetFrame(self->anims[i5], self->anims[i5]->length);
    }
    textData = gTextData;
    if (textData != NULL) {
        /* tables with the text numbers */
        s32 *file = lbl_80257EC0;
        s32 *group = lbl_8026F850;
        s32 *index = lbl_8026F860;

        for (i = 0; i < 4; i++) {
            self->texts[i] = TextData_GetText(textData, file[i], group[i], index[i]);
        }
    }
    if (g_graphics->widescreen) {
        self->scale.x = 0.75f;
        self->scale.y = self->scale.z = 1.0f;
    } else {
        self->scale.x = self->scale.y = self->scale.z = 1.0f;
    }
    self->visible = 1;
}
