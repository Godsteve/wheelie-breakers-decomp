/* game/race2/race_monster_action_part3.c  0x80099ED4-0x8009A1B8. File name and borders are suggestions; see docs/regions/race2.md. */
#include "wb/race2.h"

void Effect_AddToDraw(s32 arg0);
void MonsterAction_DrawEffects(MonsterAction *self);
s32 MonsterAction_GetAlpha(MonsterAction *self);
s32 MonsterAction_HasFlag2(MonsterAction *self);
s32 MonsterAction_IsEnd(MonsterAction *self);
s32 MonsterAction_IsHitFrame(MonsterAction *self);
s32 MonsterAction_IsPastMotionStartFrame(MonsterAction *self);

/* 80099ED4 size 0x48 proven: Model_Draw */
/* MonsterActionRecord with the visual part filled in */
typedef struct ActionRecord {
    u8 unk0[0x4];
    s16 lastFrame; /* 0x4 */
    s16 hitFrame[10]; /* 0x6 */
    s16 cancelFrame; /* 0x1A */
    u8 unk1C[0x84];
    s16 effectIndex[2]; /* 0xA0 -1 none */
    s16 effectStart[2]; /* 0xA4 */
    u8 unkA8[0x48];
    s16 modelIndex; /* 0xF0 -1 none */
    s16 unkF2; /* 0xF2 */
    s16 modelStart; /* 0xF4 */
    u8 unkF6[0x12];
    s16 fadeInStart; /* 0x108 -1 none */
    s16 fadeInFrames; /* 0x10A */
    s16 fadeOutStart; /* 0x10C -1 none */
    s16 fadeOutFrames; /* 0x10E */
    u32 flags; /* 0x110 */
} ActionRecord; /* size 0x114 */
void Model_DrawMtx(void *model, void *layer, void *mtx, void *scaleVec);

/* Draws the model of the action, but only between its start frame and the last frame of the action. */
void MonsterAction_DrawModel(MonsterAction *self, void *layer) {
    if (self->record != NULL && self->frame <= self->record->lastFrame && self->model != NULL && self->frame > ((ActionRecord *) self->record)->modelStart) {
        Model_DrawMtx(self->model, layer, self->mtx, 0);
    }
}

/* 80099F1C size 0x70 proven: draws both effects */
/* Adds the two effects of the action to the drawing list, if they are there and switched on. */
void MonsterAction_DrawEffects(MonsterAction *self) {
    MonsterAction *effectSlot;
    s32 effectNo;
    void *curEffect;

    effectNo = 0;
    effectSlot = self;
    do {
        curEffect = effectSlot->effect[0];
        if ((curEffect != NULL) && ((s32) self->unk5C[effectNo] != 0)) {
            Effect_AddToDraw((s32) curEffect);
        }
        effectNo += 1;
        effectSlot = (MonsterAction *)((s8 *)effectSlot + 4);
    } while (effectNo < 2);
}

/* 80099F8C size 0x24 tested: frame +48 past length | live: returns 1: attack ends at once */
/* Returns 1 when the action is over. */
s32 MonsterAction_IsEnd(MonsterAction *self) {
    return self->frame > self->record->lastFrame;
}

/* 80099FB0 size 0x20 tested: live test: Code: the only use is in RaceMonster_Update, where it sets the rate of the body and card motions to 1.0. Nothing is cancelled. The record field cancelFrame (+1A) should follow as motionStar */
/* Returns 1 from the frame on that is given as cancelFrame in the action record. */
s32 MonsterAction_IsPastMotionStartFrame(MonsterAction *self) {
    return self->frame >= self->record->cancelFrame;
}

/* 80099FD0 size 0xB4 tested: frame inside hit windows | live: returns 0: no shots */
/* Returns 1 when the current frame is one of the up to 10 frames in which the attack hits. */
s32 MonsterAction_IsHitFrame(MonsterAction *self) {
    s32 i;

    for (i = 0; i < 10; i++) {
        if (self->frame == self->record->hitFrame[i]) {
            return 1;
        }
    }
    return 0;
}

/* 8009A084 size 0x10C proven: alpha from fade in/out frames */
/* Returns how visible the monster is in this frame of the action (0 to 255). The record can hold a fade in and
 * a fade out; a negative start frame switches a fade off. */
s32 MonsterAction_GetAlpha(MonsterAction *self) {
    MonsterActionRecord *record = self->record;
    s32 alpha = 0xFF;

    if (record->fadeInStart >= 0 && (s16) self->frame >= record->fadeInStart) {
        /* Fade in: from 0 up to 255. */
        s16 frame = self->frame - record->fadeInStart;
        if (frame < record->fadeInFrames) {
            alpha = 255.0f * frame / record->fadeInFrames;
        }
    }
    if (record->fadeOutStart >= 0 && (s16) self->frame >= record->fadeOutStart) {
        /* Fade out: from 255 down to 0, and it stays at 0. */
        s16 frame = self->frame - record->fadeOutStart;
        if (frame < record->fadeOutFrames) {
            alpha = 255.0f * (1.0f - (f32) frame / record->fadeOutFrames);
        } else {
            alpha = 0;
        }
    }
    return alpha;
}

/* 8009A190 size 0x28 likely: flag bit test in record | live: ran only where expected */
s32 MonsterAction_HasFlag2(MonsterAction *self) {
    MonsterActionRecord *temp_r3;

    temp_r3 = self->record;
    if ((temp_r3 != NULL) && (temp_r3->flags & 2)) {
        return 1;
    }
    return 0;
}
