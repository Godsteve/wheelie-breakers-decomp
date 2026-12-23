/* game/menu/tune_test_riding__800DF200.c: CTestRidingView_PlayArrow. Belongs to game/menu/tune_test_riding.c, kept apart because its declarations differ from its neighbours'. */
/* 800DF200 size 0x58 tested: arrow anim a1 | live: arg 0 with key left flashes the left arrow red, arg 1 with right the right one */
#include "wb/menu.h"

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
typedef struct TestRidingView {
    /* 0x00 */ u8 unk0[0x18];
    /* 0x18 */ void *arrowModel;
    /* 0x1C */ Vec3f *arrowPos;
    /* 0x20 */ Anm **arrowAnims;
} TestRidingView;

/* Plays the animation of the arrow after a cursor move: direction 0 = left, 1 = right. */
void CTestRidingView_PlayArrow(TestRidingView *self, u8 direction) {
    Anm_Restart(self->arrowAnims[direction]);
    Model_SetAnim(self->arrowModel, Anm_GetObj(self->arrowAnims[direction]));
}
