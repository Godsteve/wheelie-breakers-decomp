/* game/story/menu_menudialogyesno_part2.c  0x800AB100-0x800AB37C. File name and borders are suggestions; see docs/regions/story.md. */
#include "wb/story.h"

void MenuDialogYesNo_Update(void);

/* 800AB100 size 0x4 likely: per-frame step called by the ctrl; class name invented | live: ran only where expected */
void MenuDialogYesNo_Update(void) {

}

/* 800AB104 size 0x17C tested: draws the models, then texts, button guide; class name invented | live: off: dialog vanishes, page behind it visible */
extern void *g_sceneManager;
void *SceneManager_GetLayer(void *self, s32 layer);
void Mtx34_ctor(void *mtx);
void Mtx34_SetTrans(void *mtx, StoryVec3 *trans);
void Mtx34_Scale(void *mtx, StoryVec3 *scale);
void Model_DrawMtx(void *model, void *layer, void *mtx, void *drawScale);
void dtor_8001DA74(void *mtx, s32 flag);
extern void *gFontMgr;
void CButtonGuide_Draw(void *guide);
f32 FontMgr_AddText(void *self, s32 wrap, f32 x, f32 y, f32 z, f32 width, u32 color, s32 fontKind, const char *text);
f32 FontMgr_PrintAlignedZ(void *self, s32 wrap, f32 left, f32 y, f32 z, f32 right, f32 width, u32 color, s32 fontKind, const char *text);

typedef struct YesNoDialog {
    void *models[21];
    StoryVec3 modelPos[4]; /* 0x054 */
    u8 unk84[0x14];
    s32 ready;             /* 0x098 */
    StoryVec3 textPos[4];  /* 0x09C */
    StoryVec3 textSize[4]; /* 0x0CC */
    s32 fontSize[4];       /* 0x0FC */
    s32 textAlign[4];      /* 0x10C */
    void *texts[4];        /* 0x11C */
    void *buttonGuide;     /* 0x12C */
    f32 wideScale;         /* 0x130 */
} YesNoDialog;

/* Draws the yes/no dialog when visible is not 0: the models, the texts of the two buttons and the message, then
 * the button guide. */
void MenuDialogYesNo_Draw(YesNoDialog *self, void *layer, s32 visible) {
    f32 mtx[3][4];
    StoryVec3 scale;
    s32 i;

    if (visible != 0) {
        if (self->ready != 0) {
            for (i = 0; i < 4; i++) {
                Mtx34_ctor(mtx);
                /* Put the model in place and narrow it for a 16:9 picture. */
                Mtx34_SetTrans(mtx, &self->modelPos[i]);
                /* The message window (2) keeps its width on a 16:9 picture. */
                if (i != 2) {
                    scale.x = self->wideScale;
                    scale.y = 1.0f;
                    scale.z = 1.0f;
                    Mtx34_Scale(mtx, &scale);
                }
                /* Model 3 only marks a place; the button guide draws there. */
                if (i != 3) {
                    Model_DrawMtx(self->models[i], layer, mtx, NULL);
                }
                dtor_8001DA74(mtx, -1);
            }
        }
        for (i = 0; i < 4; i++) {
            if (self->texts[i] != NULL) {
                /* Alignment 0 starts at the left edge; 2 centres the text in its box. */
                if (self->textAlign[i] == 0) {
                    FontMgr_AddText(gFontMgr, 1, self->textPos[i].x, self->textPos[i].z, self->textPos[i].y,
                                    self->textSize[i].x, -1, self->fontSize[i], self->texts[i]);
                } else if (self->textAlign[i] == 2) {
                    f32 left = self->textPos[i].x - self->textSize[i].x / 2.0f;

                    FontMgr_PrintAlignedZ(gFontMgr, 1, left, self->textPos[i].z, self->textPos[i].y,
                                          left + self->textSize[i].x, self->textSize[i].x, -1, self->fontSize[i], self->texts[i]);
                }
            }
        }
        CButtonGuide_Draw(self->buttonGuide);
    }
}

/* 800AB280 size 0xFC tested: changes cursor field, refreshes help text; class name invented | live: off: left does nothing */
extern void *gSoundManager;
extern const f32 lbl_803B2FA8; /* default volume, 1.0 */
void SoundManager_Play(void *manager, s32 soundId, void *handle, s32 loop, s32 fadeFrames, f32 volume, f32 pitch);
typedef struct DialogButtons {
    u8 unk0[0x94];
    s32 cursor; /* 0x94 */
} DialogButtons;
void MenuDialogYesNo_SetButtonState(DialogButtons *self, s32 button, s32 state);

/* Moves the cursor of the yes/no dialog with left (1) or right (2), plays the cursor sound and returns the new
 * cursor, 0 or 1. It wraps around at both ends. */
s32 MenuDialogYesNo_MoveCursor(DialogButtons *self, s32 button) {
    /* The button under the old cursor becomes idle. */
    MenuDialogYesNo_SetButtonState(self, self->cursor, 1);
    switch (button) {
    case 1:
        SoundManager_Play(gSoundManager, 0x4FB, NULL, 0, 0, lbl_803B2FA8, 1.0f);
        self->cursor--;
        break;
    case 2:
        SoundManager_Play(gSoundManager, 0x4FB, NULL, 0, 0, lbl_803B2FA8, 1.0f);
        self->cursor++;
        break;
    }
    /* Wrap around. */
    if (self->cursor > 1) {
        self->cursor %= 2;
    } else if (self->cursor < 0) {
        self->cursor += 2;
    }
    /* The button under the new cursor becomes selected. */
    MenuDialogYesNo_SetButtonState(self, self->cursor, 0);
    return self->cursor;
}
