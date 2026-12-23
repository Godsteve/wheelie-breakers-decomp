/* game/menu/tune_dekki_tune_menu_view__800D5598.c: CDekkiTuneMenuView_Init. Belongs to game/menu/tune_dekki_tune_menu_view.c, kept apart because its declarations differ from its neighbours'. */
/* 800D5598 size 0x178 tested: cursor 0, 10 texts, scale | live: off: buttons and texts missing */
#include "wb/menu.h"

typedef struct Anm {
    u8 unk0[0x20];
    s32 length;                 /* 0x20 */
} Anm;
typedef struct MenuView {
    u8 unk0[0x28];
    Anm *anims[30];             /* 0x028 */
    u8 unkA0[0x4C];
    s32 buttonState[5];         /* 0x0EC */
    s32 cursor;                 /* 0x100 */
    s32 isVisible;              /* 0x104 */
    u8 unk108[0x140];
    const char *texts[10];      /* 0x248 the last five are the help lines */
    Vec3f textScale;            /* 0x270 */
} MenuView;
typedef struct Graphics {
    u8 unk0[0x18];
    u8 isWide;                  /* 0x18 */
} Graphics;
extern Graphics *g_graphics;
extern void *gTextData;
extern void *gMenuData;
extern const s32 lbl_80257A68[10];  /* text file */
extern s32 lbl_8026F628[10];        /* text group */
extern s32 lbl_8026F650[10];        /* text number */
const char *TextData_GetText(void *self, s32 file, s32 group, s32 index);
void MenuData_SetHelpText(void *self, const char *text);
void Anm_SetFrame(Anm *self, f32 frame);
void CDekkiTuneMenuView_SetButtonState(MenuView *self, s32 button, s32 state);

/* Puts the deck tuning menu in its start state: first button chosen, all other animations at their end, the ten
 * texts fetched and the help line set. */
void CDekkiTuneMenuView_Init(MenuView *self) {
    s32 i;
    s32 k;
    void *textData;

    for (i = 0; i < 5; i++) {
        /* 1 = not chosen */
        self->buttonState[i] = 1;
    }
    self->cursor = 0;
    CDekkiTuneMenuView_SetButtonState(self, 0, 0);
    for (i = 0; i < 30; i++) {
        /* jump to the end; the first button is started again below */
        Anm_SetFrame(self->anims[i], self->anims[i]->length);
    }
    textData = gTextData;
    if (textData != NULL) {
        /* five button texts, then five help texts */
        for (k = 0; k < 10; k++) {
            self->texts[k] = TextData_GetText(textData, lbl_80257A68[k], lbl_8026F628[k], lbl_8026F650[k]);
        }
    }
    /* the buttons are squeezed on a wide screen */
    if (g_graphics->isWide) {
        self->textScale.x = 0.75f;
        self->textScale.y = self->textScale.z = 1.0f;
    } else {
        self->textScale.x = self->textScale.y = self->textScale.z = 1.0f;
    }
    MenuData_SetHelpText(gMenuData, self->texts[self->cursor + 5]);
    CDekkiTuneMenuView_SetButtonState(self, 0, 0);
    self->isVisible = 1;
}
