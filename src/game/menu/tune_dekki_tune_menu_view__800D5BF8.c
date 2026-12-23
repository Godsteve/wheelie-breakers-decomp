/* game/menu/tune_dekki_tune_menu_view__800D5BF8.c: CDekkiTuneMenuView_IsButtonAnimEnd. Belongs to game/menu/tune_dekki_tune_menu_view.c, kept apart because its declarations differ from its neighbours'. */
/* 800D5BF8 size 0xB0 tested: live test: Code: it only returns Anm_IsEnd of the current button's animation and changes nothing. | was CDekkiTuneMenuView_StepAnim */
#include "wb/menu.h"

s32 Anm_IsEnd(void *arg0);
typedef struct TuneMenuView {
    /* 0x000 */ u8 unk0[0x28];
    /* 0x028 */ void *anims[5 * 6];
    /* 0x0A0 */ u8 unkA0[0x4C];
    /* 0x0EC */ s32 animStep[5];
    /* 0x100 */ s32 cursor;
} TuneMenuView;

/* Returns 1 when the animation of the button at the cursor has ended. animStep is the state of the button (0 to
 * 2) and chooses the animation. */
s32 CDekkiTuneMenuView_IsButtonAnimEnd(TuneMenuView *self) {
    s32 finished = 0;

    switch (self->animStep[self->cursor]) {
    case 0:
        finished = Anm_IsEnd(self->anims[self->cursor * 6]);
        break;
    case 1:
        finished = Anm_IsEnd(self->anims[self->cursor * 6 + 1]);
        break;
    case 2:
        finished = Anm_IsEnd(self->anims[self->cursor * 6 + 2]);
        break;
    }
    return finished;
}
