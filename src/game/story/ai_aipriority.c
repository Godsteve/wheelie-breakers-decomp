/* game/story/ai_aipriority.c  0x800AF0BC-0x800AF554. File name and borders are suggestions; see docs/regions/story.md. */
#include "wb/story.h"

void AIPriority_SetContext(AIPriority *self, void *racer, void *duel, void **targets, s32 targetCount, s32 rank, s32 segment, f32 coursePos, f32 distanceAhead, f32 distanceBehind, f32 framesSinceCard);
void AIPriority_SetOwner(AIPriority *self, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
s32 AIPriority_TestTrue(void);
void *AIPriority_ctor(void *arg0, s32 arg1, s32 arg2, s32 arg3);
s32 AIPriority_dtor(AIPriority *self, s32 arg1);
void __dl__FPv(s32 arg0);
M2C_UNK memset(void *, M2C_UNK, M2C_UNK);

/* 800AF0BC size 0x8 proven: returns 1, test table 8026B688 */
s32 AIPriority_TestTrue(void) {
    return 1;
}

/* 800AF0C4 size 0x48 likely: clears 0x60 bytes of fields | live: ran only where expected */
void *AIPriority_ctor(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    M2C_FIELD(arg0, s32 *, 0) = arg1;
    M2C_FIELD(arg0, s32 *, 4) = arg2;
    M2C_FIELD(arg0, s32 *, 8) = arg3;
    memset(arg0 + 0xC, 0, 0x54);
    return arg0;
}

/* 800AF10C size 0x40 proven: only frees itself */
s32 AIPriority_dtor(AIPriority *self, s32 arg1) {
    if ((self != NULL) && (arg1 > 0)) {
        __dl__FPv((s32) self);
    }
    return (s32) self;
}

/* 800AF14C size 0x14 proven: stores +C +10 +14 +18 */
void AIPriority_SetOwner(AIPriority *self, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    self->owner[0] = (void *) arg1;
    self->owner[1] = (void *) arg2;
    self->owner[2] = (void *) arg3;
    self->owner[3] = (void *) arg4;
}

/* 800AF160 size 0x100 tested: fills the condition context | live: fields cleared: they get the racer, targets, count 8 and rank again; off: stay 0 */
/* Stores the situation that the condition tests look at: the racer who decides, its duel data, the riders in
 * race order, its own place, the place on the course, the distances to the riders ahead and behind, and the
 * time since the last card. */
void AIPriority_SetContext(AIPriority *self, void *racer, void *duel, void **targets, s32 targetCount, s32 rank, s32 segment, f32 coursePos, f32 distanceAhead, f32 distanceBehind, f32 framesSinceCard) {
    s32 i;

    self->unk1C = (s32)racer;
    self->unk20 = (s32)duel;
    self->targetCount = targetCount;
    self->unk48 = rank;
    self->unk4C = segment;
    self->unk50[0] = coursePos;
    self->unk50[1] = distanceAhead;
    self->unk50[2] = distanceBehind;
    self->unk50[3] = framesSinceCard;
    for (i = 0; i < targetCount; i++) {
        self->targets[i] = targets[i];
    }
}

/* 800AF260 size 0x2F4 tested: collects targets that pass the condition | live: off: no condition test runs at all (0 of 242) */
typedef struct AITestCondition {
    u8 group;      /* 0x0 which racers are looked at */
    u8 number;     /* 0x1 distance or count in the group; 8 or more: all */
    u8 test;       /* 0x2 index in sAIConditionTests */
    u8 kind;       /* 0x3 */
    u16 comparator; /* 0x4 */
    u16 value;     /* 0x6 */
    u16 unk8;
} AITestCondition;

typedef struct AITargets {
    void *racers[8]; /* 0x00 */
    s32 count;       /* 0x20 */
    s32 needed;      /* 0x24 how many must pass; negative: only the racer itself may pass */
} AITargets;

/* collects the racers a condition looks at; targets[] is in race order, unk48 is the own place */
s32 AIPriority_SelectTargets(AIPriority *self, AITargets *out, const AITestCondition *condition) {
    s32 i;
    s32 count;
    s32 place;

    switch (condition->group) {
    case 0:
        place = self->unk48 - condition->number;
        if (place < 0) {
            break;
        }
        out->racers[0] = self->targets[place];
        out->count = 1;
        out->needed = 1;
        return 1;
    case 1:
        place = self->unk48 + condition->number;
        if (place >= self->targetCount) {
            break;
        }
        out->racers[0] = self->targets[place];
        out->count = 1;
        out->needed = 1;
        return 1;
    case 2:
        if (self->unk48 <= 0 && self->unk48 - condition->number < 0 && condition->number < 8) {
            break;
        }
        for (i = 0; i < self->unk48; i++) {
            out->racers[i] = self->targets[i];
        }
        out->count = i;
        out->needed = condition->number;
        if (out->needed >= 8) {
            out->needed = i;
        }
        return 1;
    case 3:
        if (self->unk48 >= self->targetCount - 1 && self->unk48 + condition->number >= self->targetCount && condition->number < 8) {
            break;
        }
        for (i = 0; i < self->targetCount - 1 - self->unk48; i++) {
            out->racers[i] = self->targets[self->unk48 + i + 1];
        }
        out->count = i;
        out->needed = condition->number;
        if (out->needed >= 8) {
            out->needed = i;
        }
        return 1;
    case 4:
        if (condition->number >= self->targetCount && condition->number < 8) {
            break;
        }
        count = 0;
        for (i = 0; i < self->targetCount; i++) {
            if (i != self->unk48) {
                out->racers[count] = self->targets[i];
                count++;
            }
        }
        out->count = count;
        out->needed = condition->number;
        if (out->needed >= 8) {
            out->needed = count;
        }
        return 1;
    case 5:
        if (condition->number > self->targetCount && condition->number < 8) {
            break;
        }
        for (i = 0; i < self->targetCount; i++) {
            out->racers[i] = self->targets[i];
        }
        out->count = self->targetCount;
        out->needed = condition->number;
        if (out->needed >= 8) {
            out->needed = self->targetCount;
        }
        return 1;
    case 6:
        out->racers[0] = self->targets[0];
        out->count = 1;
        out->needed = 1;
        return 1;
    case 7:
        count = 0;
        for (i = 0; i < self->targetCount; i++) {
            if (i != self->unk48) {
                out->racers[count] = self->targets[i];
                count++;
            }
        }
        out->count = count;
        out->needed = -1;
        return 1;
    }
    return 0;
}
